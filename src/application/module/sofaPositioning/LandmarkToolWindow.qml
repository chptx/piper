import QtQuick 2.0
import QtQuick.Controls 1.2
import QtQuick.Controls.Styles 1.3
import QtQuick.Layouts 1.0

import SofaScene 1.0

import Piper 1.0

import "dof.js" as DofConstants

ModuleToolWindow {
    id: root

    title: "Landmark Controller"

    property var dofControllerComponent: Qt.createComponent("qrc:///module/sofaPositioning/DofController.qml");

    function updateEnabled() {
        // TODO: prevent from adding twice the same controller

        // enable/disable add button
        if (landmarkListModel.count>0
//                && frameListModel.count>0
//                && frameCombo.currentIndex>=0
                && landmarkCombo.currentIndex>=0
                && (dofXCheckBox.checked || dofYCheckBox.checked || dofZCheckBox.checked ) )
            addControllerButton.enabled=true;
        else
            addControllerButton.enabled=false;

        //TODO disable if a dof is already controlled
    }

    ListModel {
        id: landmarkListModel
    }

//    ListModel {
//        id: frameListModel
//    }

    function init() {
        landmarkListModel.clear();
        var landmarkNames = sofaScene.sofaPythonInteractor.call("landmarkControllerInteractor", "getLandmarkNames");
//                console.log("FrameController "+frameNames);
        for (var i=0; i < landmarkNames.length; i++) {
            landmarkListModel.append({text: landmarkNames[i]});
        }

//        var frameNames = sofaScene.sofaPythonInteractor.call("frameControllerInteractor", "getFrameNames");
////                console.log("FrameController "+frameNames);
//        for (i=0; i < frameNames.length; i++) {
//            frameListModel.append({text: frameNames[i]});
//        }

        root.updateEnabled();
    }

    function addController(landmark, mask, initialValue) {
        var controllerName = landmark;
        for (var k=0; k< mask.length; ++k) {
            controllerName += mask[k]===1?"_"+DofConstants.dofLabel[k]:"";
        }

        var controllerCreated = sofaScene.sofaPythonInteractor.call("landmarkControllerInteractor", "addController", controllerName, landmark, mask);
        if (!controllerCreated)
            return false;

        var _initialValue = initialValue;
        if (typeof _initialValue === 'undefined')
            _initialValue = sofaScene.sofaPythonInteractor.call("landmarkControllerInteractor", "getCurrentPosition", controllerName);

        var controller = dofControllerComponent.createObject(frameControllerParent, {
                                                                 "controllerName": controllerName,
                                                                 "sofaPythonInteractorName": "landmarkControllerInteractor",
                                                                 "mask": mask,
                                                                 "initialValue": _initialValue
                                                         } );
        return true;
    }

    ColumnLayout {
        width: parent.width
        height: parent.height
        GroupBox {
            Layout.fillWidth: true
            title: "Add landmark controller"
            ColumnLayout {
                width:parent.width
                RowLayout {
                    Layout.fillWidth: true
//                    ComboBox {
//                        id: frameCombo
//                        Layout.fillWidth: true
//                        //                tooltip: "Select frame"
//                        model: frameListModel
//                        onCurrentIndexChanged : root.updateEnabled()
//                    }
                    ComboBox {
                        id: landmarkCombo
                        Layout.fillWidth: true
                        //                tooltip: "Select frame2"
                        model: landmarkListModel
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

                            addController(landmarkCombo.currentText, mask);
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
