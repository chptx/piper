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
                    pelvicOrientationController = frameToolWindow.addController("W_Origin", "Pelvic_frame", [0,0,0,1,1,1]);
                    sofaScene.sofaPythonInteractor.call("frameControllerInteractor", "setCompliance", "W_Origin_to_Pelvic_frame_rx_ry_rz", 1e-10);
                    context.logInfo("Pelvic orientation controller added automatically");
                    if (!project.isGravityDefined())
                        context.logWarning("No gravity defined in the model, posture alignment on gravity is not available");
                }
                else if (null !== pelvicOrientationController) {
                    pelvicOrientationController.remove();
                    pelvicOrientationController = null;
                    context.logInfo("Pelvic orientation controller removed");
                    sofaScene.sofaPythonInteractor.call("spinePredictorQmlInteractor", "removeController");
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

                }
                Label {
                    Layout.alignment: Qt.AlignRight
                    text:"Target posture:"
                }
                ComboBox {
                    id: targetPosture
                    model: spinePredictor.postureNames()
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
                    enabled: project.isGravityDefined()
                    text:"Align on gravity:"
                }
                Switch {
                    id: alignOnGravity
//                    enabled: project.isGravityDefined()
//                    checked: project.isGravityDefined()
                    enabled: false
                    checked: false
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
                            spinePredictor.startCompute(inputCSFilePath, inputGravityFilePath, sourcePosture.currentIndex, targetPosture.currentIndex, postureValue.value, context.tempDirectoryPath("PhysPosiInter")+"/", alignOnGravity.checked);
                        }
                    }
                    Connections {
                        target: spinePredictor
                        onComputeFinished: {
//                            var pelvisRotVec = sofaScene.sofaPythonInteractor.call("spinePredictorQmlInteractor", "getPelvisOrientation", context.tempDirectoryPath("PhysPosiInter")+"/CS.dat");
                            var pelvisRotVec =
                                    sofaScene.sofaPythonInteractor.call("spinePredictorQmlInteractor", "getPelvisOrientation",
                                                                        sourcePosture.currentIndex, targetPosture.currentIndex,
                                                                        postureValue.value,
                                                                        alignOnGravity.checked);
                            sofaScene.sofaPythonInteractor.call("spinePredictorQmlInteractor", "setPolyline",
                                                                context.tempDirectoryPath("PhysPosiInter")+"/CS.dat",
                                                                context.tempDirectoryPath("PhysPosiInter")+"/splinePoints.dat");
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
