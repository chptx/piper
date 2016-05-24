import QtQuick 2.0
import QtQuick.Controls 1.2
import QtQuick.Controls.Styles 1.3
import QtQuick.Layouts 1.0

import SofaBasics 1.0
//import SofaScene 1.0

import Piper 1.0

ModuleToolWindow {
    id: root

    title: "Frame controller"

    property var dofLabel: ["x","y","z","rx","ry","rz"];
    property var dofLabelColor: ["red","green","blue","red","green","blue"];

    property var dofControllerComponent: Qt.createComponent("qrc:///module/sofaPositioning/DofController.qml");

    function frameControllerDofId(controllerName,i) {
        var id = "frame_"+controllerName+String(i)+"Input";
        id = id.replace('-','_'); //a qml id cannot contain a '-';
        return id;
    }

    function onTargetChanged(controllerName, index, value) {
        sofaScene.sofaPythonInteractor.call("frameControllerInteractor", "setTarget", controllerName, index, value);
    }

    function updateEnabled() {
        // TODO: prevent from adding twice the same controller

        // enable/disable add button
        if (frameListModel.count>0
                && frame1Combo.currentIndex>=0 && frame2Combo.currentIndex>=0
                && frame1Combo.currentIndex!==frame2Combo.currentIndex
                && (dofXCheckBox.checked || dofYCheckBox.checked || dofZCheckBox.checked
                  || dofRxCheckBox.checked || dofRyCheckBox.checked || dofRzCheckBox.checked ) )
            addControllerButton.enabled=true;
        else
            addControllerButton.enabled=false;

        // translation and rotation cannot be controlled by the same controler
        if (dofXCheckBox.checked || dofYCheckBox.checked || dofZCheckBox.checked) {
            dofRxCheckBox.enabled = false;
            dofRyCheckBox.enabled = false;
            dofRzCheckBox.enabled = false;
        }
        else {
            dofRxCheckBox.enabled = true;
            dofRyCheckBox.enabled = true;
            dofRzCheckBox.enabled = true;
        }
        if (dofRxCheckBox.checked || dofRyCheckBox.checked || dofRzCheckBox.checked) {
            dofXCheckBox.enabled = false;
            dofYCheckBox.enabled = false;
            dofZCheckBox.enabled = false;
        }
        else {
            dofXCheckBox.enabled = true;
            dofYCheckBox.enabled = true;
            dofZCheckBox.enabled = true;
        }
    }

    ListModel {
        id: frameListModel
    }

    function init() {
        frameListModel.clear();
        var frameNames = sofaScene.sofaPythonInteractor.call("frameControllerInteractor", "getFrameNames");
//                console.log("FrameController "+frameNames);
        for (var i=0; i < frameNames.length; i++) {
            frameListModel.append({text: frameNames[i]});
        }
        root.updateEnabled();
    }

    function addController(frameReference, frame, mask, initialValue) {
        var controllerName = frameReference+"_to_"+frame;
        for (var k=0; k< mask.length; ++k) {
            controllerName += mask[k]===1?"_"+dofLabel[k]:"";
        }

        var controllerCreated = sofaScene.sofaPythonInteractor.call("frameControllerInteractor", "addController", controllerName, frameReference, frame, mask);
        if (!controllerCreated)
            return false;

        var _initialValue = initialValue;
        if (typeof _initialValue === 'undefined')
            _initialValue = sofaScene.sofaPythonInteractor.call("frameControllerInteractor", "getCurrentPosition", controllerName);

        var controller = dofControllerComponent.createObject(frameControllerParent, {
                                                                 "controllerName": controllerName,
                                                                 "sofaPythonInteractorName": "frameControllerInteractor",
                                                                 "mask": mask,
                                                                 "initialValue": _initialValue
                                                         } );
        return true;
    }

    Component.onCompleted: setCurrentWindowSizeMinimum()

    ColumnLayout {
        width: parent.width
        height: parent.height
        ScrollView {
            Layout.minimumHeight: 100
            Layout.minimumWidth: 300
            Layout.fillHeight: true
            Layout.fillWidth: true
            ColumnLayout {
                id: frameControllerParent
            }
        }
        GroupBox {
            anchors.bottom: parent.bottom
            Layout.fillWidth: true
            title: "Add frame to frame controller"
            ColumnLayout {
                width:parent.width
                RowLayout {
                    Layout.fillWidth: true
                    ComboBox {
                        id: frame1Combo
                        Layout.fillWidth: true
                        //                tooltip: "Select frame1"
                        model: frameListModel
                        onCurrentIndexChanged : root.updateEnabled()
                    }
                    ComboBox {
                        id: frame2Combo
                        Layout.fillWidth: true
                        //                tooltip: "Select frame2"
                        model: frameListModel
                        onCurrentIndexChanged : root.updateEnabled()
                    }
                    Button {
                        id: addControllerButton
                        iconSource: "qrc:///icon/list-add.png"
                        tooltip:"Add controller \"frame1 to frame2\""
                        enabled: false
                        onClicked: {
                            var mask = [];
                            mask = mask.concat([dofXCheckBox.checked?1:0]);
                            mask = mask.concat([dofYCheckBox.checked?1:0]);
                            mask = mask.concat([dofZCheckBox.checked?1:0]);
                            mask = mask.concat([dofRxCheckBox.checked?1:0]);
                            mask = mask.concat([dofRyCheckBox.checked?1:0]);
                            mask = mask.concat([dofRzCheckBox.checked?1:0]);

//                            mask = mask.concat([Boolean(dofXCheckBox.checked)]);
//                            mask = mask.concat([Boolean(dofYCheckBox.checked)]);
//                            mask = mask.concat([Boolean(dofZCheckBox.checked)]);
//                            mask = mask.concat([Boolean(dofRxCheckBox.checked)]);
//                            mask = mask.concat([Boolean(dofRyCheckBox.checked)]);
//                            mask = mask.concat([Boolean(dofRzCheckBox.checked)]);

                            addController(frame1Combo.currentText, frame2Combo.currentText, mask);
                        }
                    }
                }
                RowLayout {
                    CheckBox {
                        id: dofXCheckBox
                        onCheckedChanged: root.updateEnabled()
                        style: CheckBoxStyle {
                            label: Label {
                                text: "x"
                                color: dofLabelColor[0]
                            }
                        }
                    }
                    CheckBox {
                        id: dofYCheckBox
                        onCheckedChanged: root.updateEnabled()
                        style: CheckBoxStyle {
                            label: Label {
                                text: "y"
                                color: dofLabelColor[1]
                            }
                        }
                    }
                    CheckBox {
                        id: dofZCheckBox
                        onCheckedChanged: root.updateEnabled()
                        style: CheckBoxStyle {
                            label: Label {
                                text: "z"
                                color: dofLabelColor[2]
                            }
                        }
                    }
                    CheckBox {
                        id: dofRxCheckBox
                        onCheckedChanged: root.updateEnabled()
                        style: CheckBoxStyle {
                            label: Label {
                                text: "rx"
                                color: dofLabelColor[3]
                            }
                        }
                    }
                    CheckBox {
                        id: dofRyCheckBox
                        onCheckedChanged: root.updateEnabled()
                        style: CheckBoxStyle {
                            label: Label {
                                text: "ry"
                                color: dofLabelColor[4]
                            }
                        }
                    }
                    CheckBox {
                        id: dofRzCheckBox
                        onCheckedChanged: root.updateEnabled()
                        style: CheckBoxStyle {
                            label: Label {
                                text: "rz"
                                color: dofLabelColor[5]
                            }
                        }
                    }
                }
            }
        }
    }
}
