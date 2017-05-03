import QtQuick 2.5
import QtQuick.Layouts 1.0
import Qt.labs.settings 1.0
import QtQuick.Controls 1.4

import SofaBasics 1.0
import SofaWidgets 1.0
import SofaScene 1.0
import SofaApplication 1.0

import Piper 1.0
import PiperSofa 1.0

ModuleLayout {

    id: root

    property bool scenePreparation: true

    Shortcut {
        sequence: "F4"
        onActivated: controlToolWindow.sofaSceneAnimateAction.trigger()
    }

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
        onTriggered: physPositioningDeformationAction.trigger()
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

    function loadSimulation() {
        if (!context.hasModel) {
            sofaScene.source = "";
            sofaSceneUpToDate.loaded();
            return;
        }
        else {
            context.setBusy();
            context.busyCancelVisible = true;
            var sceneFile = "file:scenePrepareDeforming.py"
            scenePreparation=true;
            if (Qt.resolvedUrl(sofaScene.source) === sceneFile)
                sofaScene.reload()
            else
                sofaScene.source = sceneFile;
            cameraInteractor.trigger();
        }
    }

    function initGui() {
        visualizationToolWindow.init();
    }

    Component.onCompleted: {
        loadSimulation();
        visible = true;
    }
    Component.onDestruction: {
//        sofaScene.source = "file:empty.scn";  // TODO find a way to free sofa ressources
    }

    Connections {
        target: sofaScene
        onStatusChanged: {
            if (!sofaScene.ready)
                return;
            if (!context.hasModel)
                return;
            if (context.busyTaskCancelRequested) {
                sofaSceneUpToDate.cancelSceneLoading();
                return;
            }
            if (scenePreparation) {
                scenePreparation = false;
                sofaScene.source = "file:scenePositioning.py";
            }
            else {
                initGui();
                // back to the default value
                scenePreparation = true;
                sofaScene.sofaPythonInteractor.call("simulationControlInteractor", "setAllNodesActivated", false);
                if (physPosiDeformAutoLoadTarget) {
                    targetToolWindow.targetLoader.process("Default");
                    physPosiDeformAutoLoadTarget=false;
                }
                sofaSceneUpToDate.loaded();
            }
        }
    }

    content: DynamicSplitView {
        id: dynamicSplitView
            Layout.minimumWidth: 400
            Layout.fillWidth: true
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
                cameraInteractor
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
            toolWindow: visualizationToolWindow
        }
        ModuleToolWindowButton {
            text :"\&Target"
            shortcutChar: "T"
            toolWindow: targetToolWindow
        }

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
    ControlToolWindow {
        id: controlToolWindow
        Component.onCompleted: allToolWindows.push(controlToolWindow);
    }
    VisualizationToolWindow {
        id: visualizationToolWindow
        Component.onCompleted: allToolWindows.push(visualizationToolWindow);
    }
    DeformationTargetToolWindow {
        id: targetToolWindow
        Component.onCompleted: allToolWindows.push(targetToolWindow);
    }

}




