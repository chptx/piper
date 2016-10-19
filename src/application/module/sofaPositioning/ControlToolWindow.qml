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
            CheckBox {
                id: positioningAutoStop
                checked: false
                enabled: !sofaScene.animate
                text: "auto stop"
                onCheckedChanged: {
                    sofaScene.sofaPythonInteractor.call("simulationControlInteractor", "setAutoStop", checked);
                }
            }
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
            Button {
                id: boneCollisionButton
                text: "Bone collision"
                tooltip: "Enable/Disable bone collision"
                checkable: true
                Component.onCompleted: {
                    checked = moduleParameter.PhysPosi_boneCollision;
                    enabled = moduleParameter.PhysPosi_boneCollision;
                }

                onCheckedChanged: {
                    if (sofaScene.ready)
                        sofaScene.sofaPythonInteractor.call("simulationControlInteractor", "setBoneCollision", checked);
                }
            }
            Button {
                enabled: boneCollisionButton.checked
                text: "Check collision"
                onClicked: sofaScene.sofaPythonInteractor.call("simulationControlInteractor", "checkBoneCollision");
            }
        }
    }
}
