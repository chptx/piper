import QtQuick 2.0
import QtQuick.Layouts 1.0
import QtQuick.Controls 1.2
import QtQml 2.2

import SofaBasics 1.0
import SofaScene 1.0

import Piper 1.0

ModuleToolWindow {
    title: "Control"
    property Action sofaSceneAnimateAction : Action {
        text: "Scaling"
        tooltip: "Start/Stop the scaling process (F4)"
        checkable: true
        onToggled: {
            if(sofaScene) {
                sofaScene.animate = checked;
                fpsDisplay.enabled = checked;
            }
        }
    }

    function init() {
//        fixedBonesSwitch.checked = true;
        handleStiffness.setValue(moduleParameter.PhysScale_targetDefaultStiffness);
        skinYoungModulus.setValue(moduleParameter.PhysScale_skinYoungModulus);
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
            tooltip: "Reset to the initial position"
            Layout.alignment: Qt.AlignRight
            onClicked: {
                if(sofaScene)
                    sofaScene.reset();
            }
        }
//        Label {
//            text: "Fixed bones"
//        }
//        Switch {
//            id: fixedBonesSwitch
//            Layout.columnSpan: 2
//            checked: false
//            enabled: !sofaScene.animate
//            onCheckedChanged: {
//                sofaScene.sofaPythonInteractor.call("simulationController", "setBonesFixed", checked);
//            }
//        }
        Label {
            Layout.alignment: Qt.AlignRight
            text: "Handle stiffness:"
        }
        StiffnessInput {
            id: handleStiffness
            Layout.columnSpan: 2
            onValueChanged: {
                if (sofaScene.ready)
                    sofaScene.sofaPythonInteractor.call("skinNodeController", "setCompliance", 1./value);
            }
            ToolTip {
                text: "Point handle target stiffness"
            }
        }
        Label {
            Layout.alignment: Qt.AlignRight
            text: "Skin young modulus:"
        }
        StiffnessInput {
            id: skinYoungModulus
            Layout.columnSpan: 2
            onValueChanged: {
                if (sofaScene.ready)
                    sofaScene.sofaPythonInteractor.call("simulationController", "setSkinYoungModulus", 1./value);
            }
            ToolTip {
                text: "Skin triangle FEM young modulus"
            }
        }

    }

}
