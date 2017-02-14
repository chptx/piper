import QtQuick 2.5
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

    ExclusiveGroup {
        id: interactorExclusiveGroup
    }

    Shortcut {
        sequence: "F4"
        onActivated: controlToolWindow.sofaSceneAnimateAction.trigger()
    }

    Action {
        id: cameraInteractor
        checkable: true
        checked: true
        tooltip: "Camera only"
        exclusiveGroup: interactorExclusiveGroup
        onTriggered: {
            SofaApplication.interactorComponent = SofaApplication.interactorComponentMap[SofaApplication.defaultInteractorName];
        }
    }

    Action {
        id: startDeformation
        text: "Fine-Position"
        tooltip: "Physics based fine positioning on the current position"
        iconSource: "qrc:/icon/arrow-right.png"
        onTriggered: {
            sofaScene.sofaPythonInteractor.call("targetInteractor", "createAllBoneTargets");
            physPositioningDeformationAction.trigger();
            physPosiDeformAutoLoadTarget = true;
        }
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
            var sceneFile = "file:scenePreparePositioning.py"
            scenePreparation=true;
            if (Qt.resolvedUrl(sofaScene.source) === sceneFile)
                sofaScene.reload()
            else
                sofaScene.source = sceneFile;
            cameraInteractor.trigger();
        }
    }

    function initGui() {
        reloadModule.enabled = false;
        fixedBoneToolWindow.init();
        landmarkToolWindow.init()
        jointToolWindow.init();
        frameToolWindow.init();
        spineToolWindow.init();
        predictorToolWindow.init();
        visualizationToolWindow.init();
        cameraInteractor.trigger();
    }

    Component.onCompleted: {
        loadSimulation();
        visible = true;
    }
    Component.onDestruction: { }

    Connections {
        target: sofaScene
        onStatusChanged: {
            if (!sofaScene.ready)
                return;
            if (!context.hasModel)
                return;
            if ("" === sofaScene.source)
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
            }
        }
    }

    // [TL] TODO optimal solution, just send one event, but QML does not find the updatePosition() function !?
    // update manipulator position during simulation
//    Connections {
//        target: sofaScene
//        onStepEnd : {
//            if (null !== sofaScene.selectedManipulator)
//                sofaScene.selectedManipulator.updatePosition();
//        }
//    }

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

        GroupBox {
            title: "Mouse manipulator"
            GridLayout {
                columns: 3
                MouseInteractorToolButton {
                    action: cameraInteractor
                }
                MouseInteractorToolButton {
                    action: fixedBoneToolWindow.interactor
                }
                MouseInteractorToolButton {
                    action: landmarkToolWindow.interactor
                }
//                MouseInteractorToolButton {
//                    action: frameToolWindow.interactor
//                }
                MouseInteractorToolButton {
                    action: spineToolWindow.interactor
                }
            }
            Component.onCompleted: {
                enabled = context.hasModel;
            }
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
            text: "Fixed \&bones"
            shortcutChar: "B"
            toolWindow: fixedBoneToolWindow
        }
        ModuleToolWindowButton {
            text: "\&Joint"
            shortcutChar: "J"
            toolWindow: jointToolWindow
        }
        ModuleToolWindowButton {
            text: "\&Landmark"
            shortcutChar: "L"
            toolWindow: landmarkToolWindow
        }
        ModuleToolWindowButton {
            text: "\&Frame"
            shortcutChar: "F"
            toolWindow: frameToolWindow
        }
        ModuleToolWindowButton {
            text: "\&Spine"
            shortcutChar: "S"
            toolWindow: spineToolWindow
        }
        ModuleToolWindowButton {
            text: "\&Predictors"
            shortcutChar: "P"
            toolWindow: predictorToolWindow
            tooltip: "Statistical predictors for positioning"
        }

        ModuleToolWindowButton {
            text: "\&Target"
            shortcutChar: "T"
            toolWindow: targetToolWindow
        }
        Item {
            Layout.fillHeight: true
        }
        UpdateModel {
            enabled: moduleParameter.PhysPosiInter_modelUpdateEnabled
            Layout.fillWidth: true
        }
        Button {
            Layout.fillWidth: true
            action: startDeformation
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
    FixedBoneToolWindow {
        id: fixedBoneToolWindow
        Component.onCompleted: allToolWindows.push(fixedBoneToolWindow);
    }
    LandmarkToolWindow {
        id: landmarkToolWindow
        Component.onCompleted: allToolWindows.push(landmarkToolWindow);
    }
    JointToolWindow {
        id: jointToolWindow
        Component.onCompleted: allToolWindows.push(jointToolWindow);
    }
    FrameToolWindow {
        id: frameToolWindow
        Component.onCompleted: allToolWindows.push(frameToolWindow);
    }
    SpineToolWindow {
        id: spineToolWindow
        Component.onCompleted: allToolWindows.push(spineToolWindow);
    }
    PredictorToolWindow {
        id:predictorToolWindow
        frameToolWindow: frameToolWindow
        Component.onCompleted: allToolWindows.push(predictorToolWindow);
    }
    TargetToolWindow {
        id: targetToolWindow
        Component.onCompleted: allToolWindows.push(targetToolWindow);
    }

}
