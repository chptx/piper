import QtQuick 2.0
import QtQuick.Layouts 1.0
import Qt.labs.settings 1.0
import QtQuick.Controls 1.2

import SofaBasics 1.0
import SofaWidgets 1.0
import SofaScene 1.0
import SofaApplication 1.0

import Piper 1.0
import piper.QTargetLoader 1.0

ModuleLayout {

    id: root

    property bool scenePreparation: true

    Component.onCompleted: {
        if (!context.hasModel)
            return;
        var sceneFile = "file:scenePrepareDeforming.py"
        scenePreparation=true;
        if (Qt.resolvedUrl(sofaScene.source) === sceneFile)
            sofaScene.reload()
        else
            sofaScene.source = sceneFile;
        SofaApplication.interactorComponent = SofaApplication.interactorComponentMap[SofaApplication.defaultInteractorName];
        visible = true;
    }
    Component.onDestruction: {
        sofaScene.source = "file:empty.scn";
    }

    Connections {
        target: sofaScene
        onStatusChanged: {
            if (!sofaScene.ready)
                return;
            if (!context.hasModel)
                return;
            if (Qt.resolvedUrl(sofaScene.source) !== "file:scenePrepareDeforming.py"
                    && Qt.resolvedUrl(sofaScene.source) !== "file:scenePositioning.py")
                return;
            if (scenePreparation) {
                scenePreparation = false;
                sofaScene.source = "file:scenePositioning.py";
            }
            else {
                // back to the default value
                scenePreparation = true;
                sofaScene.sofaPythonInteractor.call("simulationControlInteractor", "setAllNodesActivated", false);
                if (physPosiDeformAutoLoadTarget) {
                    targetLoader.process("Default")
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
        TargetLoad {
            Layout.fillWidth: true
            targetLoader: sofaDeformationTargetLoader
            //TODO: remove all current targets
        }
        Item {
            Layout.fillHeight: true
        }
    }
    ControlToolWindow {
        id: controlToolWindow
    }
    VisualizationToolWindow {
        id: visualizationToolWindow
    }

    ModelHistoryNameDialog {
        id: myModelValidator
        text: "Physics deformation"
        onAccepted: {
            context.addNewHistory(myModelValidator.text);
            sofaScene.sendGUIEvent("","exportFullModel","");
            sofaScene.sendGUIEvent("","exportEntities","");
            context.modelChanged();
            context.logInfo("Model "+context.currentModel+" updated");
        }
    }

    QTargetLoader {
        id: sofaDeformationTargetLoader
        property int nbTargets
        onStarted: { nbTargets=0; }
        onFixedBone:
        {
            sofaScene.sofaPythonInteractor.call("fixedBonesInteractor", "setBoneFixed", boneName, true);
            ++nbTargets;
        }
        onNewLandmarkTarget :
        {
            var controllerCreated = sofaScene.sofaPythonInteractor.call("landmarkControllerInteractor", "addController", targetName, landmarkName, mask);
            if (controllerCreated) {
                for (var i=0; i< mask.length; ++i)
                    if (mask[i]===1)
                        sofaScene.sofaPythonInteractor.call("landmarkControllerInteractor", "setTarget", targetName, i, value[i]);
                ++nbTargets;
            }
        }
        onNewJointTarget :
        {
            var controllerCreated = sofaScene.sofaPythonInteractor.call("jointControllerInteractor", "addJointController", jointName);
            if (controllerCreated) {
                var mask = sofaScene.sofaPythonInteractor.call("jointControllerInteractor", "getMask", jointName);
                for (var i=0; i< mask.length; ++i)
                    if (mask[i]===1)
                        sofaScene.sofaPythonInteractor.call("jointControllerInteractor", "setTarget", jointName, i, value[i]);
                ++nbTargets;
            }
        }
        onNewFrameToFrameTarget :
        {
            var controllerCreated = sofaScene.sofaPythonInteractor.call("frameControllerInteractor", "addController", targetName, frameSource, frameTarget, mask);
            if (controllerCreated) {
                for (var i=0; i< mask.length; ++i)
                    if (mask[i]===1)
                        sofaScene.sofaPythonInteractor.call("frameControllerInteractor", "setTarget", targetName, i, value[i]);
                ++nbTargets;
            }
        }
        onFinished :
        {
            context.logInfo("Loaded "+nbTargets+" targets");
        }
    }
}




