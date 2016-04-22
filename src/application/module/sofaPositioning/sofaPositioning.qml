import QtQuick 2.0
import QtQuick.Layouts 1.0
import Qt.labs.settings 1.0
import QtQuick.Controls 1.2

import SofaBasics 1.0
import SofaWidgets 1.0
import SofaScene 1.0
import SofaApplication 1.0

import piper.QTargetLoader 1.0

import "qrc:///qml"

Item {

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
                    fixedBoneController.init();
                    jointController.init();
                    frameController.init();
                    // back to the default value
                    sofaPositioning.scenePreparation = true;
                    sofaScene.sofaPythonInteractor.call("simulationControlInteractor", "setAllNodesActivated", false)
                }
            }
        }
    }

    SplitView {
        anchors.fill: parent
        orientation: Qt.Horizontal

        DynamicSplitView {
            id: dynamicSplitView
            Layout.minimumWidth: 400
            Layout.fillWidth: true
            Layout.fillHeight: true
            uiId: 2000
            sourceComponent: Component {
                DynamicContent {
                    defaultContentName: "SofaViewer"
                    sourceDir: "qrc:/SofaWidgets"
                    properties: {"culling": true, "defaultCameraOrthographic": true, "highlightIfFocused": false, "hideBusyIndicator": true }
                }
            }
        }

        ColumnLayout {
            Layout.minimumWidth: 350
//                width: parent.width
            CollapsibleGroupBox {
                Layout.fillWidth: true
                title: "Control"
                ColumnLayout {
                    width: parent.width
                    SimuController {
                        width: parent.width
                    }
                    RowLayout {
                        Layout.fillWidth: true
                        CheckBox {
                            text: "Compute all nodes"
                            checked: false
                            onClicked: {
                                sofaScene.sofaPythonInteractor.call("simulationControlInteractor", "setAllNodesActivated", checked)
                                if (!sofaScene.playing)
                                    sofaScene.step(); // needed to update nodes positions
                                updateModelButton.enabled = checked;
                            }
                        }
                        Button {
                            id: updateModelButton
                            text: "Update Model"
                            enabled: true
                            onClicked: {
                                sofaScene.animate = false;
                                myModelValidator.open();
                            }
                        }
                    }
                    Button {
                        Layout.alignment: Qt.AlignRight
                        text: "Deformation"
                        iconSource: "qrc:///icon/arrow-right.png"
                        onClicked: {
                            sofaScene.sofaPythonInteractor.call("targetInteractor", "save", false, true);
                            physPosiDeformAutoLoadTarget=true;
                            physPositioningDeformationAction.trigger();
                        }
                    }
                }
            }
            FixedBoneController {
                id: fixedBoneController
                width: parent.width
            }
            JointController {
                id: jointController
                width: parent.width
            }
            FrameController {
                id: frameController
                width: parent.width
            }
            Visualization {
                width: parent.width
            }
            CollapsibleGroupBox {
                id: targetLoadSave
                implicitWidth: 0
                Layout.fillWidth: true
                title: "Target"

                QTargetLoader {
                    id: targetLoader
                    property int nbTarget
                    onStarted: { nbTarget=0; }
                    onFixedBone: {
                        var success = fixedBoneController.setBoneFixed(boneName);
                        if (success) {
                            context.logDebug("Fixed bone target added: "+boneName)
                            ++nbTarget;
                        }
                        else
                            context.logWarning("Fixed bone target failed: "+boneName);
                    }
                    onNewJointTarget : {
                        var success = jointController.addController(jointName, value);
                        if (success) {
                            context.logDebug("Joint target added: "+targetName)
                            ++nbTarget;
                        }
                        else
                            context.logWarning("Joint target failed: "+targetName);
                    }
                    onNewFrameToFrameTarget: {
                        var success = frameController.addController(frameSource, frameTarget, mask, value);
                        if (success) {
                            context.logDebug("Frame target added: "+targetName)
                            ++nbTarget;
                        }
                        else
                            context.logWarning("Frame target failed: "+targetName);
                    }
                    onFinished: { context.logInfo("Loaded "+nbTarget+" targets"); }

                }

                ColumnLayout {
                    width: parent.width
                    GroupBox {
                        Layout.fillWidth: true
                        title: "Save"
                        GridLayout {
                            width: parent.width
                            columns: 2
                            CheckBox {
                                id: targetUserDefined
                                text: "User defined targets"
                                checked: true
                            }
//                                CheckBox {
//                                    id: targetJointsAll
//                                    text: "All joints"
//                                    checked: false
//                                }
                            Button {
                                text: "Save"
                                tooltip: "Save target list"
                                onClicked: sofaScene.sofaPythonInteractor.call("targetInteractor", "save", false, targetUserDefined.checked)
                            }
                        }

                    }
                    TargetLoad {
                        Layout.fillWidth: true
                        targetLoader: targetLoader
                    }
                }
            }
        }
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
