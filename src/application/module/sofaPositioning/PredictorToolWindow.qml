import QtQuick 2.0
import QtQuick.Controls 1.4
import QtQuick.Layouts 1.2

import Piper 1.0
import piper.predictors 1.0

ModuleToolWindow {
    id: root

    title: "Predictors"

    property FrameToolWindow frameToolWindow: null // used to control the pelvis orientation
    property DofController pelvicOrientationController: null // the pelvis DofController

    function init() {
        stiffness.setValue(moduleParameter.PhysPosiInter_spineDefaultStiffness);
    }

    function addPelvicOrientationController() {
        pelvicOrientationController = frameToolWindow.addController("W_Origin", "Pelvic_frame", [0,0,0,1,1,1]);
        if (null === pelvicOrientationController) {
            context.logWarning("Pelvic orientation controller could not be added, turning off alignment on gravity. Are Pelvic_frame required landmarks defined ?");
            alignOnGravity.checked = false;
            return;
        }

        sofaScene.sofaPythonInteractor.call("frameControllerInteractor", "setCompliance", "W_Origin_to_Pelvic_frame_rx_ry_rz", 1e-10);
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
                Label {
                    Layout.alignment: Qt.AlignRight
                    text:"Stiffness:"
                }
                StiffnessInput {
                    id: stiffness
                    onValueChanged: {
                        sofaScene.sofaPythonInteractor.call("spinePredictorQmlInteractor", "setCompliance", compliance);
                    }
                }
                Button {
                    Layout.columnSpan: 2
                    Layout.alignment: Qt.AlignRight
                    text: "Update"
                    tooltip: "Update the target spine posture"
                    enabled: sourcePosture.currentIndex !== targetPosture.currentIndex
                    onClicked: {
                        var inputCSFilePath = context.tempDirectoryPath("PhysPosiInter")+"/input_CS.dat";
                        var inputGravityFilePath = context.tempDirectoryPath("PhysPosiInter")+"/input_gravity.dat";
                        if (sofaScene.sofaPythonInteractor.call("spinePredictorQmlInteractor", "generateCSFile", inputCSFilePath)
                            && sofaScene.sofaPythonInteractor.call("spinePredictorQmlInteractor", "generateGravityFile", inputGravityFilePath) ) {
                            // context.octaveProcessPtr(),
                            spinePredictor.startCompute(inputCSFilePath, inputGravityFilePath, sourcePosture.currentIndex, targetPosture.currentIndex, postureValue.value, context.tempDirectoryPath("PhysPosiInter")+"/", false);
                        }
                    }
                    Connections {
                        target: spinePredictor
                        onComputeFinished: {
//                            var pelvisRotVec = sofaScene.sofaPythonInteractor.call("spinePredictorQmlInteractor", "getPelvisOrientation", context.tempDirectoryPath("PhysPosiInter")+"/CS.dat");
                            sofaScene.sofaPythonInteractor.call("spinePredictorQmlInteractor", "setPolyline",
                                                                context.tempDirectoryPath("PhysPosiInter")+"/CS.dat",
                                                                context.tempDirectoryPath("PhysPosiInter")+"/splinePoints.dat");
                            if (null !== pelvicOrientationController) {
                                var pelvisRotVec =
                                        sofaScene.sofaPythonInteractor.call("spinePredictorQmlInteractor", "getPelvisOrientation",
                                                                            sourcePosture.currentIndex, targetPosture.currentIndex,
                                                                            postureValue.value);
                                for (var i=0; i<3; ++i)
                                    pelvicOrientationController.setValue(i+3, pelvisRotVec[i]);
                                context.logInfo("Pelvic orientation target updated");
                            }
                        }
                    }
                }
            }
        }
    }
}
