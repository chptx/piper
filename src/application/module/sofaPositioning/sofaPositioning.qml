import QtQuick 2.0
import QtQuick.Layouts 1.0
import Qt.labs.settings 1.0
import QtQuick.Controls 1.2

import SofaBasics 1.0
import SofaWidgets 1.0
import SofaScene 1.0
import SofaApplication 1.0

import piper.QTargetLoader 1.0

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

    Connections {
        target: sofaScene
        onStatusChanged: {
            if (!context.hasModel)
                return;
//            return;
            if (sofaScene.ready) {
                if (sofaPositioning.scenePreparation) {
                    sofaPositioning.scenePreparation = false;
                    sofaScene.source = "file:scenePositioning.py";
                }
                else {
                    fixedBoneToolWindow.init();
                    jointToolWindow.init();
                    frameToolWindow.init();
                    // back to the default value
                    sofaPositioning.scenePreparation = true;
                    sofaScene.sofaPythonInteractor.call("simulationControlInteractor", "setAllNodesActivated", false)
                }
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
            text: "\&Frame"
            sequence: "Ctrl+F"
            toolWindow: frameToolWindow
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
    JointToolWindow {
        id: jointToolWindow
    }
    FrameToolWindow {
        id: frameToolWindow
    }



//            CollapsibleGroupBox {
//                id: targetLoadSave
//                implicitWidth: 0
//                Layout.fillWidth: true
//                title: "Target"

//                QTargetLoader {
//                    id: targetLoader
//                    property int nbTarget
//                    onStarted: { nbTarget=0; }
//                    onFixedBone: {
//                        var success = fixedBoneController.setBoneFixed(boneName);
//                        if (success) {
//                            context.logDebug("Fixed bone target added: "+boneName)
//                            ++nbTarget;
//                        }
//                        else
//                            context.logWarning("Fixed bone target failed: "+boneName);
//                    }
//                    onNewJointTarget : {
//                        var success = jointController.addController(jointName, value);
//                        if (success) {
//                            context.logDebug("Joint target added: "+targetName)
//                            ++nbTarget;
//                        }
//                        else
//                            context.logWarning("Joint target failed: "+targetName);
//                    }
//                    onNewFrameToFrameTarget: {
//                        var success = frameController.addController(frameSource, frameTarget, mask, value);
//                        if (success) {
//                            context.logDebug("Frame target added: "+targetName)
//                            ++nbTarget;
//                        }
//                        else
//                            context.logWarning("Frame target failed: "+targetName);
//                    }
//                    onFinished: { context.logInfo("Loaded "+nbTarget+" targets"); }

//                }

//                ColumnLayout {
//                    width: parent.width
//                    GroupBox {
//                        Layout.fillWidth: true
//                        title: "Save"
//                        GridLayout {
//                            width: parent.width
//                            columns: 2
//                            CheckBox {
//                                id: targetUserDefined
//                                text: "User defined targets"
//                                checked: true
//                            }
////                                CheckBox {
////                                    id: targetJointsAll
////                                    text: "All joints"
////                                    checked: false
////                                }
//                            Button {
//                                text: "Save"
//                                tooltip: "Save target list"
//                                onClicked: sofaScene.sofaPythonInteractor.call("targetInteractor", "save", false, targetUserDefined.checked)
//                            }
//                        }

//                    }
//                    TargetLoad {
//                        Layout.fillWidth: true
//                        targetLoader: targetLoader
//                    }
//                }
//            }
//        }
//    }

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
