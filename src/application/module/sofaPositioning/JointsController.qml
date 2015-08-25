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
    
    title: "Joints controller"
    
    function jointControllerDofId(jointName,i) {
        var id = "joint"+jointName+String(i)+"Input";
        id = id.replace('-','_'); //a qml id cannot contain a '-'
        return id;
    }
    
    function jointControllerWidget(jointName, mask, currentPosition) {
        var jointsDofLabel = ["x","y","z","rx","ry","rz"];
        var jointsDofLabelColor = ["red","green","blue","red","green","blue"];
        var widget = "";
        widget+='import QtQuick 2.0\n';
        widget+='import QtQuick.Controls 1.2\n';
        widget+='import QtQuick.Layouts 1.0\n';
        widget+='GroupBox {\n';
        widget+='    title :"' + jointName + '"\n';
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
                    widget+='    color: "'+jointsDofLabelColor[i]+'"\n'
                    widget+='    text: "'+jointsDofLabel[i]+':"'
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
        widget+='}}';
//         console.log("jointControllerWidget: "+widget);
        return widget;
    }
    
    function onJointControllerTargetChanged(jointName, index, value) {
        sofaScene.pythonInteractor.call("jointControllersInteractor", "setJointTarget", jointName, index, value)
    }
    
    Connections {
        target: sofaScene
        onStatusChanged: {
            if (sofaScene.status === Scene.Ready && !sofaPositioning.scenePreparation) {
                jointsListModel.clear();
                var jointNames = sofaScene.pythonInteractor.call("jointControllersInteractor", "getJointIds");
                for (var i=0; i < jointNames.length; i++) {
                    jointsListModel.append({text: jointNames[i]})
                }
            }
        }
    }

    ColumnLayout {
        width: parent.width
        RowLayout {
            ComboBox {
                id: jointsCombo
                Layout.fillWidth: true
//                editable: true
                model: ListModel {
                    id: jointsListModel
                }
            }
            Button {
                id: addControllerButton
                text: "add"
                tooltip:"Add a controller for the joint"
                enabled: false
                onClicked: {
                    var jointName = jointsCombo.currentText;
                    var controllerCreated = sofaScene.pythonInteractor.call("jointControllersInteractor", "addJointController", jointName);
                    if (controllerCreated) {
                        var mask = sofaScene.pythonInteractor.call("jointControllersInteractor", "getJointMask", jointName);
                        var currentPosition = sofaScene.pythonInteractor.call("jointControllersInteractor", "getJointCurrentPosition", jointName);
                        Qt.createQmlObject(jointControllerWidget(jointName, mask, currentPosition), jointsControllerParent, jointName+"_ControllerWidget");
                        jointsListModel.remove(jointsCombo.currentIndex);
                        jointsCombo.currentIndex=-1;
                        jointsCombo.editText="";
                    }
                }
                function updateEnabled() {
                    console.log("updateEnabled "+enabled+" "+jointsCombo.currentIndex);
                    if (jointsCombo.currentIndex>=0)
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
        ColumnLayout {
            Layout.fillWidth: true
            id: jointsControllerParent
        }
    }
}
