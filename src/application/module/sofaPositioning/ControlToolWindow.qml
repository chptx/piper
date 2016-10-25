import QtQuick 2.0
import QtQuick.Layouts 1.0
import QtQuick.Controls 1.2

import SofaBasics 1.0
import SofaScene 1.0

import Piper 1.0

ModuleToolWindow {
    title: "Control"

    property Action sofaSceneAnimateAction : Action {
        text: "Positioning"
        tooltip: "Start/Stop the positioning process (F4)"
        checkable: true
        onToggled: {
            if(sofaScene) {
                sofaScene.animate = checked;
                fpsDisplay.enabled = checked;
            }
        }
    }

    Connections {
        target: sofaScene
        onAnimateChanged: {
            sofaSceneAnimateAction.checked = sofaScene.animate;
        }
    }


    Component.onCompleted: setCurrentWindowSizeFixed()

    ColumnLayout {
        RowLayout {
            width: parent.width
            Button {
                action: sofaSceneAnimateAction
            }
            FPSItem {
                id: fpsDisplay
                Layout.fillWidth: true
                Layout.alignment: Qt.AlignRight
                enabled: false
                horizontalAlignment: Text.AlignHRight
                verticalAlignment: Text.AlignVCenter
            }
            Button {
                id: resetButton
                text: "Reset"
                tooltip: "Reset the positioning"
                Layout.alignment: Qt.AlignRight
                onClicked: {
                    if(sofaScene)
                        sofaScene.reset();
                }
            }
        }
        RowLayout {
            SpinBox {
                id: dtSpinBox
                decimals: 3
                minimumValue: 0.001
                maximumValue: 1
                stepSize: 0.001
                suffix: "s"
                value: 0.01
                onValueChanged: {
                    if(sofaScene) sofaScene.dt = value;
                }
            }
            Label { text: "Time step" }
            Button {
                text: "Default"
                onClicked: dtSpinBox.value = 0.01
            }
        }

        RowLayout {
            Switch {
                id: positioningAutoStop
                checked: false
                enabled: !sofaScene.animate
                onCheckedChanged: {
                    sofaScene.sofaPythonInteractor.call("simulationControlInteractor", "setAutoStop", checked);
                }
            }
            Label { text: "Auto stop" }
            Connections {
                target: sofaScene
                onAnimateChanged: {
                    if (positioningAutoStop.checked && sofaScene.animate)
                        context.logStart("Positioning");
                    if (positioningAutoStop.checked && !sofaScene.animate)
                        context.logDone(" - iterations: "
                                        + sofaScene.sofaPythonInteractor.call("simulationControlInteractor", "getNbIteration")
                                        + " - max dof velocity: "
                                        + sofaScene.sofaPythonInteractor.call("simulationControlInteractor", "getMaxCartesianVelocity")
                                        + "m/s"
                                        );
                }
    //            onStepEnd: {
    //                if (positioningAutoStop.checked && sofaScene.dataValue("@/odesolver.lastVelocity") < 1e-6) // TODO: threshold as a user parameter ?
    //                    sofaScene.animate = false;
    //            }
            }
        }
        RowLayout {
            Switch {
                checked: false
                onCheckedChanged: {
                    if (sofaScene.ready)
                        sofaScene.sofaPythonInteractor.call("simulationControlInteractor", "setSolverStabilization", checked);
                }
            }
            Label { text: "Stabilization" }
        }
        RowLayout {
            Switch {
                id: boneCollisionSwitch
//                tooltip: "Enable/Disable bone collision"
                Component.onCompleted: {
                    if ("Positioning" === currentModuleName)
                        checked = moduleParameter.PhysPosiInter_boneCollision;
                    else
                        checked = moduleParameter.PhysPosiDefo_boneCollision;
                    enabled = checked;
                }

                onCheckedChanged: {
                    if (sofaScene.ready)
                        sofaScene.sofaPythonInteractor.call("simulationControlInteractor", "setBoneCollision", checked);
                }
            }
            Label { text: "Bone collision" }
            Button {
                enabled: boneCollisionSwitch.checked
                text: "Check"
                tooltip: "Check collision"
                onClicked: sofaScene.sofaPythonInteractor.call("simulationControlInteractor", "checkBoneCollision");
            }
        }
    }
}
