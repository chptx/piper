import QtQuick 2.0
import QtQuick.Layouts 1.0
import QtQuick.Controls 1.2

import SofaBasics 1.0
import SofaScene 1.0

import Piper 1.0

ModuleToolWindow {
    title: "Control"

    property var timeStepValues: [1.,0.1,0.01,0.003,0.001]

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

    Component.onCompleted: {
        adjustWindowSizeToContent();
        setCurrentWindowSizeFixed();
    }

    GridLayout {
        columns: 3
        // simu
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
        // time step
        Label {
            Layout.alignment: Qt.AlignRight
            text: "Time step"
        }
        SpinBox {
            id: dtSpinBox
            decimals: 4
            minimumValue: 0.0001
            maximumValue: 1
            stepSize: 0.1
            value: 0.1
            suffix: "s"
            onValueChanged: {
                if(sofaScene) sofaScene.dt = value;
            }
        }
        ComboBox {
            implicitWidth: 80
            Layout.fillWidth: true
            model: timeStepValues
            currentIndex: 2
            onCurrentIndexChanged: {
                dtSpinBox.value = timeStepValues[currentIndex];
                dtSpinBox.stepSize = Math.min(model[currentIndex], 0.1);
            }
        }
        // auto stop
        Label {
            Layout.alignment: Qt.AlignRight
            text: "Auto stop"
        }
        Switch {
            id: positioningAutoStop
            checked: false
            enabled: !sofaScene.animate
            onCheckedChanged: {
                sofaScene.sofaPythonInteractor.call("simulationControlInteractor", "setAutoStop", checked);
            }
        }
        Label { } // Just an Item { } does not fill the grid cell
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
        }
        // bone collision
        Label {
            Layout.alignment: Qt.AlignRight
            text: "Bone collision"
        }
//        Switch {
//            id: boneCollisionSwitch
//            //                tooltip: "Enable/Disable bone collision"
//            Component.onCompleted: {
//                if ("Positioning" === currentModuleName)
//                    checked = moduleParameter.PhysPosiInter_boneCollisionEnabled;
//                else
//                    checked = moduleParameter.PhysPosiDefo_boneCollisionEnabled;
//                enabled = checked;
//            }

//            onCheckedChanged: {
//                if (sofaScene.ready)
//                    sofaScene.sofaPythonInteractor.call("simulationControlInteractor", "setBoneCollision", checked);
//            }
//        }
        SpinBox {
            id: boneCollisionNbVertex
            minimumValue: 1
            maximumValue: 10000
            decimals: 0
            stepSize: 1
            onValueChanged: {
                if (sofaScene.ready)
                    sofaScene.sofaPythonInteractor.call("simulationControlInteractor", "setBoneCollisionNbVertex", value);
            }            
        }
        Button {
            id: boneCollisionCheck
            checkable: true
            text: "Check"
            tooltip: "Enable/disable collision check"
            function callCheck() {
                sofaScene.sofaPythonInteractor.call("simulationControlInteractor", "checkBoneCollision");
                context.importantMessageReceived();
            }
            onCheckedChanged: {
                if (checked) {
                    callCheck();
                    sofaScene.stepEnd.connect(callCheck);
                }
                else
                    sofaScene.stepEnd.disconnect(callCheck);
            }
        }

        Component.onCompleted: {
            boneCollisionNbVertex.value = moduleParameter.PhysPosi_boneCollisionNbVertex;
            if (physPositioningInteractiveAction.text === currentModuleName) {
                boneCollisionNbVertex.enabled = moduleParameter.PhysPosiInter_boneCollisionEnabled;
                boneCollisionCheck.enabled = moduleParameter.PhysPosiInter_boneCollisionEnabled;
            }
            else {
                boneCollisionNbVertex.enabled = moduleParameter.PhysPosiDefo_boneCollisionEnabled;
                boneCollisionCheck.enabled = moduleParameter.PhysPosiDefo_boneCollisionEnabled;
            }
        }
    }
}
