import QtQuick 2.0
import QtQml 2.2
import QtQuick.Controls 1.2
import QtQuick.Layouts 1.0

import SofaScene 1.0

import Piper 1.0

ModuleToolWindow {
    id: root
    
    title: "Joint Controller"

    property var controlledJointList: []
    property var jointNames: []
    
    property var dofControllerComponent: Qt.createComponent("qrc:///module/sofaPositioning/DofController.qml");

    function jointControllerDofId(jointName,i) {
        var id = "joint"+jointName+String(i)+"Input";
        id = id.replace('-','_'); //a qml id cannot contain a '-'
        return id;
    }
    
    function init() {
        jointsListModel.clear();
        jointNames = sofaScene.sofaPythonInteractor.call("jointControllerInteractor", "getJointIds");
        for (var i=0; i < jointNames.length; i++) {
            jointsListModel.append({text: jointNames[i]})
        }
        addControllerButton.updateEnabled();
    }

    function addController(jointName, initialValue) {
        var controllerCreated = sofaScene.sofaPythonInteractor.call("jointControllerInteractor", "addJointController", jointName);
        if (!controllerCreated)
            return false;
        var mask = sofaScene.sofaPythonInteractor.call("jointControllerInteractor", "getMask", jointName);

        var _initialValue = initialValue;
        if (typeof _initialValue === 'undefined')
            _initialValue = sofaScene.sofaPythonInteractor.call("jointControllerInteractor", "getTarget", jointName);

        var controller = dofControllerComponent.createObject(jointsControllerParent, {
                                                                 "controllerName": jointName,
                                                                 "sofaPythonInteractorName": "jointControllerInteractor",
                                                                 "mask": mask,
                                                                 "initialValue": _initialValue,
                                                                 "defaultStiffness": moduleParameter.PhysPosiInter_targetDefaultStiffness,
                                                                 "enableShowDofsButton": true
                                                             } );
        controller.removed.connect(onControllerRemoved);
        controlledJointList.push(jointName);
        addControllerButton.updateEnabled();
        return true;
    }

    function onControllerRemoved(jointName) {
        controlledJointList.splice(controlledJointList.indexOf(jointName),1);
        addControllerButton.updateEnabled();
    }

    Component.onCompleted: {
        adjustWindowSizeToContent();
        width = 500;
        setCurrentWindowSizeMinimum();
    }

    ColumnLayout {
        width: parent.width
        height: parent.height
        GroupBox {
            Layout.fillWidth: true
            title: "Add joint controller"
            RowLayout {
                width: parent.width
                ComboBox {
                    id: jointsCombo
                    Layout.minimumWidth: 200
                    Layout.fillWidth: true
                    editable: true
                    model: ListModel {
                        id: jointsListModel
                    }
                    onCurrentIndexChanged: addControllerButton.updateEnabled()
                    onEditTextChanged: addControllerButton.updateEnabled()
                }
                Button {
                    id: addControllerButton
                    anchors.right: parent.right
                    iconSource: "qrc:///icon/list-add.png"
                    tooltip:"Add a controller for the joint"
                    enabled: false
                    onClicked: {
                        var jointName = jointsCombo.currentText;
                        addController(jointName);
                    }

                    function updateEnabled() {
                        enabled = (jointsListModel.count>0 && jointsCombo.currentIndex>=0
                                   && (-1 !== jointNames.indexOf(jointsCombo.editText))
                                   && controlledJointList.indexOf(jointsCombo.currentText) ==-1);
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
                id: jointsControllerParent
                width: root.width
            }
        }
    }
}
