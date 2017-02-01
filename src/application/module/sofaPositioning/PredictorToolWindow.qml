import QtQuick 2.0
import QtQuick.Controls 1.4
import QtQuick.Layouts 1.2

import Piper 1.0
import piper.predictors 1.0
import piper.proxy 1.0

import "dof.js" as DofConstant

ModuleToolWindow {
    id: root

    title: "Predictors"

    property FrameToolWindow frameToolWindow: null // used to control the pelvis orientation
    property DofController pelvicOrientationController: null // the pelvis DofController

    function init() {
        stiffness.setValue(moduleParameter.PhysPosi_spineTargetDefaultStiffness);
    }

    function addPelvicOrientationController() {
        pelvicOrientationController = frameToolWindow.addController("W_Origin", "Pelvic_frame", [0,0,0,1,1,1]);
        if (null === pelvicOrientationController) {
            context.logWarning("Pelvic orientation controller could not be added, turning off alignment on gravity. Are Pelvic_frame required landmarks defined ?");
            alignOnGravity.checked = false;
            return;
        }
        context.logInfo("Pelvic orientation controller added");
        if (!project.isGravityDefined())
            context.logWarning("No gravity defined in the model, gravity taken as world Z vector");
    }

    function removePelvicOrientationController() {
        // TODO remove spine shape controller only once here
        if (null !== pelvicOrientationController) {
            pelvicOrientationController.remove();
            pelvicOrientationController = null;
            context.logInfo("Pelvic orientation controller removed");
        }
    }

    Component.onCompleted: {
        adjustWindowSizeToContent();
        setCurrentWindowSizeFixed();
    }

    ColumnLayout {
        width: parent.width
        height: parent.height

        GroupBox {
            title: "Spine"
            checkable: true
            checked: false

            SpinePredictor {
                id: spinePredictor
            }

            onCheckedChanged: {
                if (null === frameToolWindow) return;
                if (checked) {
                    // TODO add spine shape controller only once here
                    if (alignOnGravity.checked)
                        addPelvicOrientationController();
                }
                else {
                    sofaScene.sofaPythonInteractor.call("spinePredictorQmlInteractor", "removeController");
                    removePelvicOrientationController();
                }
            }

            GridLayout {
                columns: 2
                Label {
                    Layout.alignment: Qt.AlignRight
                    text:"Source posture:"
                }
                ComboBox {
                    id: sourcePosture
                    model: spinePredictor.postureNames()
                    currentIndex: 5

                }
                Label {
                    Layout.alignment: Qt.AlignRight
                    text:"Target posture:"
                }
                ComboBox {
                    id: targetPosture
                    model: spinePredictor.postureNames()
                    currentIndex: 4
                }
                Label {
                    Layout.alignment: Qt.AlignRight
                    text:"Posture value:"
                }
                RowLayout {
                    Slider {
                        id: postureValue
                        minimumValue: 0
                        maximumValue: 1
                        stepSize: 0.1
                        value: 0.5
                    }
                    Label {
                        text: postureValue.value.toFixed(1)
                    }
                }

                Label {
                    Layout.alignment: Qt.AlignRight
                    text:"Align on gravity:"
                }
                RowLayout {
                    MetadataQmlProxy {
                        id: metadata
                    }
                    Component {
                        id: gravityVector
                        TextField {
                            property var defaultGravity : [0,0,1]
                            implicitWidth: 30
                            readOnly: false
                            validator: DoubleValidator {bottom: -1e6; top: 1e6; notation:DoubleValidator.StandardNotation}
                            textColor: acceptableInput ? "black" : "red"
                            text: (3 === metadata.gravity.length) ? metadata.gravity[index] : defaultGravity[index]
                            onTextChanged: {
                                if (acceptableInput) {
                                    var g = (3 === metadata.gravity.length) ? metadata.gravity : defaultGravity;
                                    g[index] = parseFloat(text);
                                    metadata.gravity = g;
                                }
                            }
                        }
                    }
                    Switch {
                        id: alignOnGravity
                        checked: true
                        onCheckedChanged: {
                            if (checked)
                                addPelvicOrientationController();
                            else
                                removePelvicOrientationController();
                        }
                    }
                    Item {
                        Layout.fillWidth: true
                    }
                    RowLayout {
                        spacing : 2
                        Label {
                            text: "g="
                        }
                        Loader {
                            property int index: 0
                            sourceComponent: gravityVector
                        }
                        Loader {
                            property int index: 1
                            sourceComponent: gravityVector
                        }
                        Loader {
                            property int index: 2
                            sourceComponent: gravityVector
                        }
                    }
                }
                Label {
                    Layout.alignment: Qt.AlignRight
                    text:"Stiffness:"
                }
                RowLayout {
                    StiffnessInput {
                        id: stiffness
                        onValueChanged: {
                            sofaScene.sofaPythonInteractor.call("spinePredictorQmlInteractor", "setCompliance", 1./value);
                        }
                    }
                    Item {
                        Layout.fillWidth: true
                    }
                    RowLayout {
                        id: distanceItem
                        function updateDistance() {
                            var distance = sofaScene.sofaPythonInteractor.call("spinePredictorQmlInteractor", "getSpineDistanceToTarget");
                            cumDistanceItem.text = distance[0].toFixed(DofConstant.dofNbDecimals[context.modelLengthUnit]-1)
                            maxDistanceItem.text = distance[1].toFixed(DofConstant.dofNbDecimals[context.modelLengthUnit]-1)
                        }
                        Connections {
                            target: sofaScene
                            onStepEnd : distanceItem.updateDistance()
                            onReseted : distanceItem.updateDistance()
                        }

                        Label {
                            text: "error ("+context.modelLengthUnit+"):"
                        }
                        TextField {
                            id: cumDistanceItem
                            implicitWidth: 60
                            readOnly: true
                            text: "0"
                            ToolTip {
                                text: "Vertebrae cumulated distance to the target spline"
                            }
                        }
                        TextField {
                            id: maxDistanceItem
                            implicitWidth: 60
                            readOnly: true
                            text: "0"
                            ToolTip {
                                text: "Vertebrae maximum distance to the target spline"
                            }
                        }
                    }
                }
                Button {
                    Layout.columnSpan: 2
                    Layout.alignment: Qt.AlignRight
                    text: "Update"
                    tooltip: "Update the target spine posture"
                    enabled: sourcePosture.currentIndex !== targetPosture.currentIndex
                    onClicked: {
                        console.log("DEBUG spine update 01");
                        var inputCSFilePath = context.tempDirectoryPath("PhysPosiInter")+"/input_CS.dat";
                        console.log("DEBUG spine update 02");
                        var inputGravityFilePath = context.tempDirectoryPath("PhysPosiInter")+"/input_gravity.dat";
                        console.log("DEBUG spine update 03");
                        if (sofaScene.sofaPythonInteractor.call("spinePredictorQmlInteractor", "generateCSFile", inputCSFilePath)
                            && sofaScene.sofaPythonInteractor.call("spinePredictorQmlInteractor", "generateGravityFile", inputGravityFilePath) ) {
                            // context.octaveProcessPtr(),
                            console.log("DEBUG spine update 04");
                            spinePredictor.startCompute(inputCSFilePath, inputGravityFilePath, sourcePosture.currentIndex, targetPosture.currentIndex, postureValue.value, context.tempDirectoryPath("PhysPosiInter")+"/", false);
                            console.log("DEBUG spine update 05");
                        }
                        console.log("DEBUG spine update 06");
                    }
                    Connections {
                        target: spinePredictor
                        onComputeFinished: {
                            console.log("DEBUG spine onComputeFinished 07");
//                            var pelvisRotVec = sofaScene.sofaPythonInteractor.call("spinePredictorQmlInteractor", "getPelvisOrientation", context.tempDirectoryPath("PhysPosiInter")+"/CS.dat");
                            sofaScene.sofaPythonInteractor.call("spinePredictorQmlInteractor", "setPolyline",
                                                                context.tempDirectoryPath("PhysPosiInter")+"/CS.dat",
                                                                context.tempDirectoryPath("PhysPosiInter")+"/splinePoints.dat");
                            console.log("DEBUG spine onComputeFinished 08");
                            distanceItem.updateDistance();
                            console.log("DEBUG spine onComputeFinished 09");
                            if (null !== pelvicOrientationController) {
                                console.log("DEBUG spine onComputeFinished 10");
                                var pelvisRotVec =
                                        sofaScene.sofaPythonInteractor.call("spinePredictorQmlInteractor", "getPelvisOrientation",
                                                                            sourcePosture.currentIndex, targetPosture.currentIndex,
                                                                            postureValue.value);
                                console.log("DEBUG spine onComputeFinished 11");
                                for (var i=0; i<3; ++i)
                                    pelvicOrientationController.setValue(i+3, pelvisRotVec[i]);
                                console.log("DEBUG spine onComputeFinished 12");
                                context.logInfo("Pelvic orientation target updated");
                            }
                        }
                    }
                }
            }
        }
    }
}
