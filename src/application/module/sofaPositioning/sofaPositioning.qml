import QtQuick 2.0
import QtQuick.Layouts 1.0
import Qt.labs.settings 1.0
import QtQuick.Controls 1.2

import SofaBasics 1.0
import SofaWidgets 1.0
import SofaScene 1.0
import SofaApplication 1.0

import Piper 1.0

ModuleLayout {

    id: sofaPositioning

    property bool scenePreparation: true

    Component.onCompleted: {
        if (!context.hasModel)
            return;
        var sceneFile = "file:scenePreparePositioning.py"
        if (Qt.resolvedUrl(sofaScene.source) === sceneFile)
            sofaScene.reload()
        else
            sofaScene.source = sceneFile;
        visible = true;
    }
    Component.onDestruction: {
        sofaScene.source = "file:empty.scn";
    }

//    Connections {
//        target: sofaScene
//        onStatusMessageChanged : context.logDebug(sofaScene.statusMessage)
//    }

    Connections {
        target: sofaScene
        onStatusChanged: {
            console.log("onStatusChanged",sofaScene.source,sofaScene.ready);
            if (!sofaScene.ready)
                return;
            if (!context.hasModel)
                return;
            if (Qt.resolvedUrl(sofaScene.source) !== "file:scenePreparePositioning.py"
                    && Qt.resolvedUrl(sofaScene.source) !== "file:scenePositioning.py")
                return;
            if (sofaPositioning.scenePreparation) {
                sofaPositioning.scenePreparation = false;
                sofaScene.source = "file:scenePositioning.py";
            }
            else {
                fixedBoneToolWindow.init();
                landmarkToolWindow.init()
                jointToolWindow.init();
                frameToolWindow.init();
                // back to the default value
                sofaPositioning.scenePreparation = true;
                sofaScene.sofaPythonInteractor.call("simulationControlInteractor", "setAllNodesActivated", false)
            }
        }
    }

    content: DynamicSplitView {
        id: dynamicSplitView
        anchors.fill: parent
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
            sequence: "Ctrl+C"
            toolWindow: controlToolWindow
        }
        ModuleToolWindowButton {
            text: "\&Display"
            sequence: "Ctrl+D"
            toolWindow: visualizationToolWindow
        }
        ModuleToolWindowButton {
            text: "Fixed \&bones"
            sequence: "Ctrl+B"
            toolWindow: fixedBoneToolWindow
        }
        ModuleToolWindowButton {
            text: "\&Joint"
            sequence: "Ctrl+J"
            toolWindow: jointToolWindow
        }
        ModuleToolWindowButton {
            text: "\&Landmark"
            sequence: "Ctrl+L"
            toolWindow: landmarkToolWindow
        }
        ModuleToolWindowButton {
            text: "\&Frame"
            sequence: "Ctrl+F"
            toolWindow: frameToolWindow
        }
        ModuleToolWindowButton {
            text: "\&Target"
            sequence: "Ctrl+T"
            toolWindow: targetToolWindow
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
    TargetToolWindow {
        id: targetToolWindow
    }

    ModelHistoryNameDialog {
        id: myModelValidator
        text: "Physics positioning"
        onAccepted: {
            context.addNewHistory(myModelValidator.text);
            sofaScene.sendGUIEvent("","exportFullModel","");
            sofaScene.sendGUIEvent("","exportEntities","");
            context.modelChanged();
            context.logInfo("Model "+context.currentModel+" updated");
        }
    }

}
