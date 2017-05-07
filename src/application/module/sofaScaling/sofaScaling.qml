import QtQuick 2.5
import QtQuick.Layouts 1.3
import QtQuick.Controls 1.4

import SofaBasics 1.0
import SofaWidgets 1.0
import SofaScene 1.0
import SofaApplication 1.0

import Piper 1.0
import PiperSofa 1.0

ModuleLayout {

    id: root

    Action {
        id: cameraInteractor
        checkable: true
        checked: true
        tooltip: "Camera only"
        property string leftButtonHelp: "double-click to set the rotation center"
        property string middleButtonHelp: "click to pan view, wheel to zoom"
        property string rightButtonHelp: "click to rotate view"
        onTriggered: {
            SofaApplication.interactorComponent = SofaApplication.interactorComponentMap[SofaApplication.defaultInteractorName];
        }
    }

    Action {
        id: reloadModule
        onTriggered: physScalingAction.trigger()
    }

    function loadSimulation() {
        if (!context.hasModel) {
            sofaScene.source = "";
            sofaSceneUpToDate.loaded();
            return;
        }
        else {
            context.setBusy();
            var sceneFile = "file:sceneScaling.py"
            if (Qt.resolvedUrl(sofaScene.source) === sceneFile) {
                sofaScene.reload()
            }
            else
                sofaScene.source = sceneFile;
            cameraInteractor.trigger();
        }
    }

    Component.onCompleted: {
        loadSimulation();
        visible = true;
    }

    Connections {
        target: sofaScene
        onStatusChanged: {
            if (!sofaScene.ready)
                return;
            if (!context.hasModel)
                return;
            if ("" === sofaScene.source)
                return;
            initGui();
            sofaScene.sofaPythonInteractor.call("simulationController", "setAllNodesActivated", false);
            sofaSceneUpToDate.loaded();
        }
    }

    content: DynamicSplitView {
        id: dynamicSplitView
        anchors.fill: parent
        uiId: 2000
        reloadSavedViews: false
        sourceComponent: Component {
            DynamicContent {
                defaultContentName: "SofaViewer"
                sourceDir: "qrc:/SofaWidgets"
                properties: {"culling": true, "defaultCameraOrthographic": true, "highlightIfFocused": false, "hideBusyIndicator": true }
            }
        }
    }

    toolbar: ColumnLayout {
        anchors.right: parent.right
        anchors.left: parent.left
        Button {
            Layout.fillWidth: true
            action: controlToolWindow.sofaSceneAnimateAction
        }
        MouseToolSelection {
            Layout.fillWidth: true
            mouseToolActionArray: [
                cameraInteractor,
                skinNodeToolWindow.interactor
            ]
        }
        ModuleToolWindowButton {
            text: "\&Control"
            shortcutChar: "C"
            toolWindow: controlToolWindow
        }
        ModuleToolWindowButton {
            text: "\&Display"
            shortcutChar: "D"
            toolWindow: displayToolWindow
        }
//        ModuleToolWindowButton {
//            text: "Skin \&Node"
//            shortcutChar: "N"
//            toolWindow: skinNodeToolWindow
//        }
        Item {
            Layout.fillHeight: true
        }
        UpdateModel {
            Layout.fillWidth: true
        }
        ReloadButton {
            Layout.fillWidth: true
            action: reloadModule
        }
    }

    function initGui() {
        controlToolWindow.init();
        displayToolWindow.init();
//        skinNodeToolWindow.init();
    }

    ControlToolWindow {
        id: controlToolWindow
        Component.onCompleted: allToolWindows.push(controlToolWindow);
    }

    DisplayToolWindow {
        id: displayToolWindow
        Component.onCompleted: allToolWindows.push(displayToolWindow);
    }

    SkinNodeToolWindow {
        id: skinNodeToolWindow
        Component.onCompleted: allToolWindows.push(skinNodeToolWindow);
    }

    EnvironmentUpdater {id: envUpdater}
    Connections {
        target: context
        onEnvChanged: envUpdater.onEnvChanged()
        onEnvTranslated: envUpdater.onEnvTranslated(name, x, y, z)
        onEnvRotated: envUpdater.onEnvRotated(name, x, y, z)
        onEnvScaled: envUpdater.onEnvScaled(name, x, y, z)
        onEnvOpacityChanged: envUpdater.onEnvOpacityChanged(currentOpacity);
    }
    Connections {
        target: sofaScene
        onReseted: envUpdater.onSceneReseted()
    }
}
