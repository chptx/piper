import QtQuick 2.0
import QtQuick.Layouts 1.0
import Qt.labs.settings 1.0
import QtQuick.Controls 1.2

import SofaBasics 1.0
import SofaWidgets 1.0
import SofaScene 1.0
import SofaApplication 1.0

import piper.QTargetLoader 1.0

Item {

    id: root

    property bool scenePreparation: true

    Component.onCompleted: {
        if (!context.hasModel)
            return;
        var sceneFile = "file:scenePrepareDeforming.py"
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
                if (root.scenePreparation) {
                    root.scenePreparation = false;
                    sofaScene.source = "file:sceneDeforming.py";
                }
                else {
                    // back to the default value
                    root.scenePreparation = true;
                    // sofa simulation gui related initialisation
                    fixedBoneController.init();
                    jointController.init();
                    frameController.init();
                    sofaScene.sofaPythonInteractor.call("simulationControlInteractor", "setAllNodesActivated", false)
                    sofaScene.sofaPythonInteractor.call("displayInteractor", "setShowEmbeddingHexa", false)
                    updateModelButton.enabled = false;
                    if (physPosiDeformAutoLoadTarget) {
                        targetLoader.process("Default")
                        physPosiDeformAutoLoadTarget=false;
                    }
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
            uiId: 2000
            sourceComponent: Component {
                DynamicContent {
                    defaultContentName: "SofaViewer"
                    sourceDir: "qrc:/SofaWidgets"
                    properties: {"culling": true, "defaultCameraOrthographic": true, "highlightIfFocused": false, "hideBusyIndicator": true }
                }
            }
        }
//        ScrollView {
//            Layout.minimumWidth: 300
            ColumnLayout {
                Layout.minimumWidth: 350
//                width: parent.width
                CollapsibleGroupBox {
//                    width: parent.width
                    Layout.fillWidth: true
                    title: "Control"
                    ColumnLayout {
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
                                    sofaScene.sendGUIEvent("","exportFullModel","");
                                    sofaScene.sendGUIEvent("","exportEntities","");
                                    context.logInfo("Model updated");
                                }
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
                        property int nbTargets
                        onStarted: { nbTargets=0; }
                        onFixedBone: {
                            sofaScene.sofaPythonInteractor.call("fixedBonesInteractor", "setBoneFixed", boneName, true);
                            ++nbTargets;
                        }
                        onNewJointTarget : {
                            var controllerCreated = sofaScene.sofaPythonInteractor.call("jointControllerInteractor", "addJointController", jointName);
                            if (controllerCreated) {
                                var mask = sofaScene.sofaPythonInteractor.call("jointControllerInteractor", "getMask", jointName);
                                for (var i=0; i< mask.length; ++i)
                                    if (mask[i]===1)
                                        sofaScene.sofaPythonInteractor.call("jointControllerInteractor", "setTarget", jointName, i, value[i]);
                                ++nbTargets;
                            }
                        }
                        onNewFrameToFrameTarget : {
                            var controllerCreated = sofaScene.sofaPythonInteractor.call("frameControllerInteractor", "addController", targetName, frameSource, frameTarget, mask);
                            if (controllerCreated) {
                                for (var i=0; i< mask.length; ++i)
                                    if (mask[i]===1)
                                        sofaScene.sofaPythonInteractor.call("frameControllerInteractor", "setTarget", targetName, i, value[i]);
                                ++nbTargets;
                            }
                        }
                        onFinished : {
                            context.logInfo("Loaded "+nbTargets+" targets");
                        }
                    }
                    RowLayout {
                        width: parent.width
                        TargetLoad {
                            Layout.fillWidth: true
                            targetLoader: targetLoader
                        }
                    }
                }
            }
//        }
    }
}
