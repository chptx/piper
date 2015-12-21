import QtQuick 2.0
import QtQuick.Layouts 1.0
import Qt.labs.settings 1.0
import QtQuick.Controls 1.2

import SofaBasics 1.0
import SofaTools 1.0
import SofaWidgets 1.0
import Scene 1.0
import SofaApplication 1.0

import piper.QTargetLoader 1.0

Item {

    id: sofaPositioning

    property bool scenePreparation: true
//    property var viewers: SofaApplication.viewers // TODO: Move this somewhere else ?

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
            if (sofaScene.status === Scene.Ready) {
                if (sofaPositioning.scenePreparation) {
                    sofaPositioning.scenePreparation = false;
                    sofaScene.source = "file:scenePositioning.py";
                }
                else {
                    // back to the default value
                    sofaPositioning.scenePreparation = true;
                    var boneIds = sofaScene.pythonInteractor.call("fixedBonesInteractor", "getBoneIds");
                    fixedBonesListModel.clear();
                    for (var i=0; i<boneIds.length; i++)
                        fixedBonesListModel.append({"id":boneIds[i]});
                    fixedBonesTableView.resizeColumnsToContents();
                    sofaScene.pythonInteractor.call("displayInteractor", "setShowAllNodes", false)
//                    updateModelButton.enabled = false;
                }
            }
        }
    }

    // TODO: Move this somewhere else ?
//    Connections {
//        target: sofaScene
//        onStepEnd: {
//            for (var i = 0; i < viewers.length; i++) {
//                if(viewers[i].saveVideo) {
//                    var folder = viewers[i].folderToSaveVideo;
//                    viewers[i].saveVideoInFile(folder,i);
//                }
//            }
//        }
//    }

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
                    defaultContentName: "Viewer"
                    sourceDir: "qrc:/SofaWidgets"
                    properties: {"scene": sofaScene, "culling": true, "defaultCameraOrthographic": true }
                }
            }
        }

        Rectangle {
            clip: true
            color: "lightgrey"
            Layout.minimumWidth: 300
            Layout.fillHeight: true
            ColumnLayout {
                width: parent.width
                CollapsibleGroupBox {
                    Layout.fillWidth: true
                    title: "Control"
                    ColumnLayout {
                        width: parent.width
                        RowLayout {
                            width: parent.width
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
//                        RowLayout {
//                            width: parent.width
//                            CheckBox {
//                                text: "Compute all nodes"
//                                checked: false
//                                onClicked: {
//                                    sofaScene.pythonInteractor.call("displayInteractor", "setShowAllNodes", checked)
//                                    if (!sofaScene.playing)
//                                        sofaScene.step(); // needed to update nodes positions
//                                    updateModelButton.enabled = checked;
//                                }
//                            }
//                            Button {
//                                id: updateModelButton
//                                text: "Update Model"
//                                enabled: true
//                                onClicked: {
//                                    sofaScene.sendGUIEvent("","exportFullModel","");
//                                    sofaScene.sendGUIEvent("","exportEntities","");
//                                    context.logInfo("Model updated");
//                                }
//                            }
//                        }
                        Button {
                            Layout.alignment: Qt.AlignRight
                            text: "Deformation"
                            iconSource: "qrc:///icon/arrow-right.png"
                            onClicked: {
                                sofaScene.pythonInteractor.call("targetInteractor", "save", false, true)
                                physPosiDeformAutoLoadTarget=true;
                                physPositioningDeformationAction.trigger();
                            }
                        }
                    }
                }

                CollapsibleGroupBox {
                    Layout.fillWidth: true
                    title: "Fixed bones"
                    ColumnLayout {
                        width: parent.width
                        RowLayout {
                            Button {
                                text: "All"
                                tooltip: "Select all bones"
                                onClicked: {
                                    fixedBonesTableView.selection.selectAll();
                                }
                            }
                            Button {
                                text: "None"
                                tooltip: "Deselect all bones"
                                onClicked: {
                                    fixedBonesTableView.selection.clear();
                                }
                            }
                        }
                        TableView {
                            id: fixedBonesTableView
                            Layout.fillWidth: true
                            Layout.minimumHeight: 150
                            selectionMode: SelectionMode.MultiSelection
                            headerVisible: false
                            model: ListModel {
                                id: fixedBonesListModel
                            }
                            TableViewColumn {
                                title: "Bone"
                                role: "id"
                                width: fixedBonesTableView.viewport.width
                                resizable: false
                            }
                            Connections {
                                target: fixedBonesTableView.selection
                                onSelectionChanged: {
                                    for (var i=0; i<fixedBonesListModel.count; i++) {
//                                        console.log(i+" "+fixedBonesListModel.get(i)["id"]+" "+fixedBonesTableView.selection.contains(i))
                                        sofaScene.pythonInteractor.call("fixedBonesInteractor", "setBoneFixed", fixedBonesListModel.get(i)["id"], fixedBonesTableView.selection.contains(i));
                                    }
                                }
                            }
                        }
                    }
                }
                JointController {
                    id: jointController
                    width: parent.width
                }
                Connections {
                    target: sofaScene
                    onStatusChanged: {
                        if (sofaScene.status === Scene.Ready && !scenePreparation) {
                            jointController.init();
                        }
                    }
                }
                FrameController {
                    id: frameController
                    width: parent.width
                }
                Connections {
                    target: sofaScene
                    onStatusChanged: {
                        if (sofaScene.status === Scene.Ready && !scenePreparation) {
                            frameController.init();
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
                                    onClicked: sofaScene.pythonInteractor.call("displayInteractor", "setShowBones", checked)
                                }
                                CheckBox {
                                    text: "Skin"
                                    checked: true
                                    onClicked: sofaScene.pythonInteractor.call("displayInteractor", "setShowSkin", checked)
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
                                    onClicked: sofaScene.pythonInteractor.call("displayInteractor", "setShowAnatomicalFrames", checked)
                                }
                                CheckBox {
                                    text: "Joint frames"
                                    checked: false
                                    onClicked: sofaScene.pythonInteractor.call("displayInteractor", "setShowJointsOffset", checked)
                                }
                                CheckBox {
                                    text: "World frames"
                                    checked: false
                                    onClicked: sofaScene.pythonInteractor.call("displayInteractor", "setShowWorldFrames", checked)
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
                                    onClicked: sofaScene.pythonInteractor.call("displayInteractor", "setShowBonesRigids", checked)
                                }
                                CheckBox {
                                    text: "Soft tissue affines"
                                    checked: false
                                    onClicked: sofaScene.setDataValue("@/piper/dofAffine/dofs.showObject", checked);
                                }
                                CheckBox {
                                    text: "Sliding contacts"
                                    checked: false
                                    onClicked: sofaScene.pythonInteractor.call("displayInteractor", "setShowSlidingContact", checked)
                                }
                                CheckBox {
                                    text: "Integration points"
                                    checked: false
                                    onClicked: sofaScene.pythonInteractor.call("displayInteractor", "setShowGaussPoint", checked)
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
                                    text: "Save target list"
                                    onClicked: sofaScene.pythonInteractor.call("targetInteractor", "save", false, targetUserDefined.checked)
                                }
                            }

                        }
//                        GroupBox {
//                            Layout.fillWidth: true
//                            title: "Load"
//                            Button {
//                                text: "Load target list"
//                                onClicked: targetLoader.process("Default") // TODO: selection of a target list by name
//                                QTargetLoader {
//                                    id: targetLoader
//                                    onNewJointTarget : {
//                                        console.log("targetLoader: onJoint: "+jointName)
//                                        jointController.addController(jointName);
//                                    }
//                                }
//                            }
//                        }
                    }

                }
            }
        }
    }
}
