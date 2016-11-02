import QtQuick 2.0
import QtQuick.Controls 1.4
import QtQuick.Layouts 1.2

import Piper 1.0
import piper.predictors 1.0

ModuleToolWindow {
    id: root

    title: "Predictors"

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
                Button {
                    text: "Update"
                    tooltip: "Update the target spine posture"
                    enabled: sourcePosture.currentIndex !== targetPosture.currentIndex
                    onClicked: {
                        var inputCSFilePath = context.tempDirectoryPath("PhysPosiInter")+"/input_CS.dat";
                        var inputGravityFilePath = context.tempDirectoryPath("PhysPosiInter")+"/input_gravity.dat";
                        if (sofaScene.sofaPythonInteractor.call("spinePredictorQmlInteractor", "generateCSFile", inputCSFilePath) &&
                            sofaScene.sofaPythonInteractor.call("spinePredictorQmlInteractor", "generateGravityFile", inputGravityFilePath) ) {
                            spinePredictor.compute(context.octaveProcessPtr(), inputCSFilePath, inputGravityFilePath, sourcePosture.currentIndex, targetPosture.currentIndex, postureValue.value, context.tempDirectoryPath("PhysPosiInter")+"/", false);
                            sofaScene.sofaPythonInteractor.call("spinePredictorQmlInteractor", "setPolyline", context.tempDirectoryPath("PhysPosiInter")+"/splinePoints.dat");
                        }
                    }
                }

            }
        }
    }
}
