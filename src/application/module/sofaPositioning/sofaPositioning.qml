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
                    // back to the default value
                    sofaPositioning.scenePreparation = true;
                    var boneIds = sofaScene.sofaPythonInteractor.call("fixedBonesInteractor", "getBoneIds");
                    fixedBonesListModel.clear();
                    for (var i=0; i<boneIds.length; i++)
                        fixedBonesListModel.append({"id":boneIds[i]});
                    fixedBonesTableView.resizeColumnsToContents();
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
                    properties: {"culling": true, "defaultCameraOrthographic": true, "highlightIfFocused": false }
                }
            }
        }

        ColumnLayout {
            Layout.minimumWidth: 300
//                width: parent.width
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
                                onPlayChanged: {
                                    positioningButton.checked = sofaScene.play;
                                }
                            }
                        }
                        CheckBox {
                            id: positioningAutoStop
                            checked: false
                            text: "auto stop"
                        }
                        Connections {
                            target: sofaScene
                            onPlayChanged: {
                                if (positioningAutoStop.checked && sofaScene.play)
                                    context.logStart("Positioning");
                                if (positioningAutoStop.checked && !sofaScene.play)
                                    context.logDone();
                            }
                            onStepEnd: {
                                if (positioningAutoStop.checked && sofaScene.dataValue("@/odesolver.lastVelocity") < 1e-6) // TODO: threshold as a user parameter ?
                                    sofaScene.play = false;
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
                        Button {
                            id: resetButton
                            text: "Reset"
                            tooltip: "Reset the positioning"
                            Layout.alignment: Qt.AlignRight
                            onClicked: {
                                if(sofaScene)
                                    sofaScene.reset();
                            }
                        }
                    }
                    RowLayout {
                        Switch {
//                            tooltip: "Enable/Disable bone collision"
                            checked: moduleParameter.PhysPosi_boneCollision
                            enabled: moduleParameter.PhysPosi_boneCollision
                            onCheckedChanged: {
                                if (sofaScene.ready)
                                    sofaScene.sofaPythonInteractor.call("simulationControlInteractor", "setBoneCollision", checked);
                            }
                        }
                        Label {
                            text: "Bone collision"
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
                                    sofaScene.sofaPythonInteractor.call("fixedBonesInteractor", "setBoneFixed", fixedBonesListModel.get(i)["id"], fixedBonesTableView.selection.contains(i));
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
                    if (sofaScene.ready && !scenePreparation) {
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
                    if (sofaScene.ready && !scenePreparation) {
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
                                onClicked: {
                                    sofaScene.sofaPythonInteractor.call("displayInteractor", "setShowBones", checked)
                                    if (!sofaScene.playing)
                                        sofaScene.step(); // needed to update bone mesh positions
                                }
                            }
                            CheckBox {
                                text: "Skin"
                                checked: true
                                onClicked: {
                                    sofaScene.sofaPythonInteractor.call("displayInteractor", "setShowSkin", checked);
                                    if (!sofaScene.playing)
                                        sofaScene.step(); // needed to update skin mesh positions
                                }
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
                                onClicked: sofaScene.sofaPythonInteractor.call("targetInteractor", "save", false, targetUserDefined.checked)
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
