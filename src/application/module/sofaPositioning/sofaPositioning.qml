import QtQuick 2.5
import QtQuick.Layouts 1.0
import Qt.labs.settings 1.0
import QtQuick.Controls 1.4

import SofaBasics 1.0
import SofaWidgets 1.0
import SofaScene 1.0
import SofaApplication 1.0

import Piper 1.0
import piper.QTargetLoader 1.0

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
        text: "Deformation"
        tooltip: "Physics based deformation on the current position"
        iconSource: "qrc:/icon/arrow-right.png"
        onTriggered: {
            sofaScene.sofaPythonInteractor.call("targetInteractor", "createAllBoneTargets");
            physPositioningDeformationAction.trigger();
            physPosiDeformAutoLoadTarget = true;
        }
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
        fixedBoneToolWindow.init();
        landmarkToolWindow.init()
        jointToolWindow.init();
        frameToolWindow.init();
        spineToolWindow.init();
        visualizationToolWindow.init();
        cameraInteractor.trigger();
    }

    Component.onCompleted: {
        if (currentModuleName !== sofaSceneUpToDate.moduleName)
            loadSimulation();
        else {
            context.logInfo("Simulation already loaded")
            initGui();
        }
        visible = true;
    }
    Component.onDestruction: {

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

    Connections {
        target: context
        onModelChanged: loadSimulation();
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
            Layout.fillWidth: true
        }
        Button {
            Layout.fillWidth: true
            action: startDeformation
        }
    }

    ControlToolWindow {
        id: controlToolWindow
    }
    VisualizationToolWindow {
        id: visualizationToolWindow
    }
    FixedBoneToolWindow {
        id: fixedBoneToolWindow
    }
    LandmarkToolWindow {
        id: landmarkToolWindow
    }
    JointToolWindow {
        id: jointToolWindow
    }
    FrameToolWindow {
        id: frameToolWindow
    }
    SpineToolWindow {
        id: spineToolWindow
    }
    PredictorToolWindow {
        id:predictorToolWindow
        frameToolWindow: frameToolWindow
    }
    TargetToolWindow {
        id: targetToolWindow
    }

}
