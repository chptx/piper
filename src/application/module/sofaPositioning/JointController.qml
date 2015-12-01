import QtQml 2.2
import QtQuick 2.0
import QtQuick.Controls 1.2
import QtQuick.Layouts 1.0
import SofaBasics 1.0
import Scene 1.0

CollapsibleGroupBox {
    id: root
    implicitWidth: 0
    Layout.fillWidth: true
    
    title: "Joint controller"

    property var controlledJointList:[]
    
    function jointControllerDofId(jointName,i) {
        var id = "joint"+jointName+String(i)+"Input";
        id = id.replace('-','_'); //a qml id cannot contain a '-'
        return id;
    }
    
    function jointControllerWidget(jointName, mask, currentPosition) {
        var jointDofLabel = ["x","y","z","rx","ry","rz"];
        var jointDofLabelColor = ["red","green","blue","red","green","blue"];
        var widget = "";
        widget+='import QtQuick 2.0\n';
        widget+='import QtQuick.Controls 1.2\n';
        widget+='import QtQuick.Layouts 1.0\n';
        widget+='GroupBox {\n';
        widget+='    id : jc' + jointName + '\n';
        widget+='    title :"' + jointName + '"\n';
        widget+='    Layout.fillWidth: true\n';
        widget+='RowLayout {\n';
        var k = 0 // index of the target value
        for (var i=0 ; i < mask.length ; i++) {
            if (mask[i]===0) {
                if (i<3) {
                    // translation parameter
                    // TODO
                }
                else {
                    // rotation parameter
                    widget+='Label {\n'
                    widget+='    color: "'+jointDofLabelColor[i]+'"\n'
                    widget+='    text: "'+jointDofLabel[i]+':"'
                    widget+='}\n';
                    widget+='SpinBox {\n';
                    widget+='    id: '+jointControllerDofId(jointName,i)+'\n';
                    widget+='    suffix: "°"\n'
                    widget+='    minimumValue: -180.\n'
                    widget+='    maximumValue: 180.\n'
                    widget+='    stepSize: 5.\n'
                    widget+='    decimals: 1\n'
                    widget+='    value:'+Math.round(currentPosition[i]*180/Math.PI)+'\n'
                    widget+='    onValueChanged:onJointControllerTargetChanged("'+jointName+'",'+k+',value*Math.PI/180)\n';
                    widget+='}\n';
                }
                k++;
            }
        }
        widget+='Button {\n';
        widget+='    iconSource: "qrc:///icon/list-remove.png"\n';
        widget+='    tooltip: "Remove this controller"\n';
        widget+='    onClicked: {\n';
        widget+='        sofaScene.pythonInteractor.call("jointControllerInteractor", "removeJointController", "'+jointName+'");\n';
        widget+='        jc'+jointName+'.destroy();\n';
        widget+='        controlledJointList.splice(controlledJointList.indexOf("'+jointName+'"),1);\n';
        widget+='        addControllerButton.updateEnabled()\n';
        widget+='    }\n'
        widget+='}\n';
        widget+='}}';
//        console.log("jointControllerWidget: "+widget);
        return widget;
    }
    
    function onJointControllerTargetChanged(jointName, index, value) {
        sofaScene.pythonInteractor.call("jointControllerInteractor", "setJointTarget", jointName, index, value)
    }
    
    Connections {
        target: sofaScene
        onStatusChanged: {
            if (sofaScene.status === Scene.Ready && !sofaPositioning.scenePreparation) {
                jointsListModel.clear();
                var jointNames = sofaScene.pythonInteractor.call("jointControllerInteractor", "getJointIds");
                for (var i=0; i < jointNames.length; i++) {
                    jointsListModel.append({text: jointNames[i]})
                }
                addControllerButton.updateEnabled();
            }
        }
    }

    ColumnLayout {
        width: parent.width
        ColumnLayout {
            Layout.fillWidth: true
            id: jointsControllerParent
        }
        RowLayout {
            ComboBox {
                id: jointsCombo
                Layout.fillWidth: true
                model: ListModel {
                    id: jointsListModel
                }
            }
            Button {
                id: addControllerButton
                iconSource: "qrc:///icon/list-add.png"
                tooltip:"Add a controller for the joint"
                enabled: false
                onClicked: {
                    var jointName = jointsCombo.currentText;
                    var controllerCreated = sofaScene.pythonInteractor.call("jointControllerInteractor", "addJointController", jointName);
                    if (controllerCreated) {
                        var mask = sofaScene.pythonInteractor.call("jointControllerInteractor", "getJointMask", jointName);
                        var currentPosition = sofaScene.pythonInteractor.call("jointControllerInteractor", "getJointCurrentPosition", jointName);
                        Qt.createQmlObject(jointControllerWidget(jointName, mask, currentPosition), jointsControllerParent, jointName+"_ControllerWidget");
                        controlledJointList.push(jointsCombo.currentText);
                        updateEnabled();
                    }
                }
                function updateEnabled() {
                    if (jointsListModel.count>0 && jointsCombo.currentIndex>=0 && controlledJointList.indexOf(jointsCombo.currentText) ==-1)
                        enabled = true;
                    else
                        enabled = false;
                }
            }
            Connections {
                target: jointsCombo
                onCurrentIndexChanged : addControllerButton.updateEnabled()
            }
        }
    }
}
