import QtQuick 2.0
import QtQuick.Controls 1.2
import QtQuick.Controls.Styles 1.3
import QtQuick.Layouts 1.0

import SofaScene 1.0

import Piper 1.0

import "dof.js" as DofConstants

ModuleToolWindow {
    id: root

    title: "Frame Controller"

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

        //TODO disable if a dof is already controlled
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
            controllerName += mask[k]===1?"_"+DofConstants.dofLabel[k]:"";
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
        GroupBox {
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
                                color: DofConstants.dofLabelColor[0]
                            }
                        }
                    }
                    CheckBox {
                        id: dofYCheckBox
                        onCheckedChanged: root.updateEnabled()
                        style: CheckBoxStyle {
                            label: Label {
                                text: "y"
                                color: DofConstants.dofLabelColor[1]
                            }
                        }
                    }
                    CheckBox {
                        id: dofZCheckBox
                        onCheckedChanged: root.updateEnabled()
                        style: CheckBoxStyle {
                            label: Label {
                                text: "z"
                                color: DofConstants.dofLabelColor[2]
                            }
                        }
                    }
                    CheckBox {
                        id: dofRxCheckBox
                        onCheckedChanged: {
                            dofRyCheckBox.checked=checked;
                            dofRzCheckBox.checked=checked;
                            root.updateEnabled();
                        }
                        style: CheckBoxStyle {
                            label: Label {
                                text: "rx"
                                color: DofConstants.dofLabelColor[3]
                            }
                        }
                    }
                    CheckBox {
                        id: dofRyCheckBox
                        onCheckedChanged: {
                            dofRxCheckBox.checked=checked;
                            dofRzCheckBox.checked=checked;
                            root.updateEnabled();
                        }
                        style: CheckBoxStyle {
                            label: Label {
                                text: "ry"
                                color: DofConstants.dofLabelColor[4]
                            }
                        }
                    }
                    CheckBox {
                        id: dofRzCheckBox
                        onCheckedChanged: {
                            dofRxCheckBox.checked=checked;
                            dofRyCheckBox.checked=checked;
                            root.updateEnabled();
                        }
                        style: CheckBoxStyle {
                            label: Label {
                                text: "rz"
                                color: DofConstants.dofLabelColor[5]
                            }
                        }
                    }
                }
            }
        }
        ScrollView {
            Layout.minimumHeight: 100
            Layout.minimumWidth: 300
            Layout.fillHeight: true
            Layout.fillWidth: true
            ColumnLayout {
                id: frameControllerParent
                width: root.width
            }
        }
    }
}
