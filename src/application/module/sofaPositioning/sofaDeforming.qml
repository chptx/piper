import QtQuick 2.0
import QtQuick.Layouts 1.0
import Qt.labs.settings 1.0
import QtQuick.Controls 1.4

import SofaBasics 1.0
import SofaWidgets 1.0
import SofaScene 1.0
import SofaApplication 1.0

import Piper 1.0

ModuleLayout {

    id: root

    property bool scenePreparation: true

    EnvironmentUpdater {id: envUpdater}
    Connections {
        target: context
        onEnvChanged: envUpdater.onEnvChanged()
        onEnvTranslated: envUpdater.onEnvTranslated(name, x, y, z)
        onEnvRotated: envUpdater.onEnvRotated(name, x, y, z)
        onEnvScaled: envUpdater.onEnvScaled(name, x, y, z)
        onEnvOpacityChanged: envUpdater.onEnvOpacityChanged(currentOpacity);
    }

    function loadSimulation() {
        if (!context.hasModel) {
            sofaScene.source = "";
        }
        else {
            var sceneFile = "file:scenePrepareDeforming.py"
            scenePreparation=true;
            if (Qt.resolvedUrl(sofaScene.source) === sceneFile)
                sofaScene.reload()
            else
                sofaScene.source = sceneFile;
        }
    }

    function initGui() {
        reloadModule.enabled = false;
        visualizationToolWindow.init();
    }

    Action {
        id: reloadModule
        text: "Reload"
        tooltip: "Reload the module"
        iconSource: "qrc:/icon/view-refresh.png"
        onTriggered: loadSimulation()
    }
    Connections {
        target: sofaSceneUpToDate
        onReloadNeeded: {
            if (!reloadModule.enabled) {
                context.logWarning("You need to reload the module for the changes to take effect");
                reloadModule.enabled=true;
            }
        }
    }

    Component.onCompleted: {
        if (currentModuleName !== sofaSceneUpToDate.moduleName)
            loadSimulation();
        else
            context.logInfo("Simulation already loaded")
        SofaApplication.interactorComponent = SofaApplication.interactorComponentMap[SofaApplication.defaultInteractorName];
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
        Button {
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




