import QtQuick 2.0
import QtQuick.Layouts 1.0
import Qt.labs.settings 1.0
import QtQuick.Controls 1.2

import SofaBasics 1.0
import SofaTools 1.0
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
    Action {
        id: loadTargetListAction
        text: "Load target list"
        onTriggered: {
            targetLoader.nbLoadedTargets=0;
            targetLoader.process("Default") // TODO: selection of a target list by name
        }
    }
    QTargetLoader {
        id: targetLoader
        property int nbLoadedTargets: 0 // TODO: move this to the c++ class
        onFixedBone: {
//            console.log("targetLoader: onFixedBone", boneName);
            sofaScene.sofaPythonInteractor.call("fixedBonesInteractor", "setBoneFixed", boneName, true);
            nbLoadedTargets+=1;
        }
        onNewJointTarget : {
//            console.log("targetLoader: onNewJointTarget: "+jointName);
            var controllerCreated = sofaScene.sofaPythonInteractor.call("jointControllerInteractor", "addJointController", jointName);
            nbLoadedTargets+=1;
        }
        onJointTargetValue : {
//            console.log("targetLoader: onJointTargetValue: "+jointName+" "+dofIndex+" "+value);
            sofaScene.sofaPythonInteractor.call("jointControllerInteractor", "setJointTarget", jointName, dofIndex, value);
        }
        onNewFrameToFrameTarget : {
//            console.log("targetLoader: onNewFrameToFrameTarget: "+targetName+" "+frameSource+" "+frameTarget);
            sofaScene.sofaPythonInteractor.call("frameControllerInteractor", "addController", targetName, frameSource, frameTarget, mask);
            nbLoadedTargets+=1;
        }
        onFrameToFrameTargetValue : {
            sofaScene.sofaPythonInteractor.call("frameControllerInteractor", "setTarget", targetName, dofIndex, value);
        }

        onFinished : {
            context.logInfo("Loaded "+nbLoadedTargets+" targets");
        }
    }

    Connections {
        target: sofaScene
        onStatusChanged: {
            if (!context.hasModel)
                return;
//            return;
            if (sofaScene.status === SofaScene.Ready) {
                if (root.scenePreparation) {
                    root.scenePreparation = false;
                    sofaScene.source = "file:scenePositioning.py";
                }
                else {
                    // back to the default value
                    root.scenePreparation = true;
                    sofaScene.sofaPythonInteractor.call("displayInteractor", "setShowAllNodes", false)
                    updateModelButton.enabled = false;
                    if (physPosiDeformAutoLoadTarget) {
                        loadTargetListAction.trigger();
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
                    properties: {"culling": true, "defaultCameraOrthographic": true, "highlightIfFocused": false }
                }
            }
        }
//        ScrollView {
//            Layout.minimumWidth: 300
            ColumnLayout {
                Layout.minimumWidth: 300
//                width: parent.width
                CollapsibleGroupBox {
//                    width: parent.width
                    Layout.fillWidth: true
                    title: "Control"
                    ColumnLayout {
//                        width: parent.width
                        RowLayout {
//                            Layout.fillWidth: true
                            Button {
                                id: positioningButton
                                text: "Positioning"
                                tooltip: "Start/Stop the positioning process"
                                checkable: true
                                onCheckedChanged: {
                                    if(sofaScene) {
                                        sofaScene.play = positioningButton.checked;
                                        fpsDisplay.enabled = positioningButton.checked;
                                    }
                                }

                                Connections {
                                    target: sofaScene
                                    ignoreUnknownSignals: true
                                    onPlayChanged: {
                                        positioningButton.checked = sofaScene.play;
                                    }
                                }
                            }
                            Button {
                                id: resetButton
                                text: "Reset"
                                tooltip: "Reset the positioning"
                                onClicked: {
                                    if(sofaScene)
                                        sofaScene.reset();
                                }
                            }
                            FPSDisplay {
                                id: fpsDisplay
                                Layout.fillWidth: true
                                Layout.alignment: Qt.AlignRight
                                enabled: false
                                horizontalAlignment: Text.AlignHRight
                                verticalAlignment: Text.AlignVCenter
                            }
                        }
                        RowLayout {
                            Layout.fillWidth: true
                            CheckBox {
                                text: "Compute all nodes"
                                checked: false
                                onClicked: {
                                    sofaScene.sofaPythonInteractor.call("displayInteractor", "setShowAllNodes", checked)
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
                CollapsibleGroupBox {
                    Layout.fillWidth: true
                    title: "Visualization"
                    ColumnLayout {
                        width: parent.width
                        GroupBox {
                            Layout.fillWidth: true
                            title: "Entity"
                            GridLayout {
                                columns: 2
                                CheckBox {
                                    text: "Bones"
                                    checked: true
                                    onClicked: sofaScene.sofaPythonInteractor.call("displayInteractor", "setShowBones", checked)
                                }
                                CheckBox {
                                    text: "Skin"
                                    checked: true
                                    onClicked: sofaScene.sofaPythonInteractor.call("displayInteractor", "setShowSkin", checked)
                                }
                                CheckBox {
                                    text: "Environment"
                                    checked: true
                                    onClicked: sofaScene.setDataValue("@/environment.activated", checked);
                                }
                            }
                        }
                        GroupBox {
                            Layout.fillWidth: true
                            title: "Model"
                            GridLayout {
                                columns: 2
                                CheckBox {
                                    text: "Anatomical frames"
                                    checked: false
                                    onClicked: sofaScene.sofaPythonInteractor.call("displayInteractor", "setShowAnatomicalFrames", checked)
                                }
                                CheckBox {
                                    text: "Joint frames"
                                    checked: false
                                    onClicked: sofaScene.sofaPythonInteractor.call("displayInteractor", "setShowJointsOffset", checked)
                                }
                                CheckBox {
                                    text: "World frames"
                                    checked: false
                                    onClicked: sofaScene.sofaPythonInteractor.call("displayInteractor", "setShowWorldFrames", checked)
                                }
                            }
                        }
                        GroupBox {
                            Layout.fillWidth: true
                            title: "Simulation"
                            GridLayout {
                                columns: 2
                                CheckBox {
                                    text: "Bone frames"
                                    checked: false
                                    onClicked: sofaScene.sofaPythonInteractor.call("displayInteractor", "setShowBonesRigids", checked)
                                }
                                CheckBox {
                                    text: "Soft tissue affines"
                                    checked: false
                                    onClicked: sofaScene.setDataValue("@/piper/dofAffine/dofs.showObject", checked);
                                }
                                CheckBox {
                                    text: "Sliding contacts"
                                    checked: false
                                    onClicked: sofaScene.sofaPythonInteractor.call("displayInteractor", "setShowSlidingContact", checked)
                                }
                                CheckBox {
                                    text: "Integration points"
                                    checked: false
                                    onClicked: sofaScene.sofaPythonInteractor.call("displayInteractor", "setShowGaussPoint", checked)
                                }
                            }
                        }
                    }
                }
                CollapsibleGroupBox {
                    id: targetLoadSave
                    implicitWidth: 0
                    Layout.fillWidth: true

                    title: "Target"
                    RowLayout {
                        Button {
                            action: loadTargetListAction
                        }
                    }
                }
            }
//        }
    }
}
