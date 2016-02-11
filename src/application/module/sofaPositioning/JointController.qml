import QtQml 2.2
import QtQuick 2.0
import QtQuick.Controls 1.2
import QtQuick.Layouts 1.0
import SofaBasics 1.0
import SofaScene 1.0

CollapsibleGroupBox {
    id: root
    implicitWidth: 0
    Layout.fillWidth: true
    
    title: "Joint controller"

    property var controlledJointList:[]

    property var controlledValue:[]
    
    function jointControllerDofId(jointName,i) {
        var id = "joint"+jointName+String(i)+"Input";
        id = id.replace('-','_'); //a qml id cannot contain a '-'
        return id;
    }

//    Component {
//        id: jointControllerAbstractComponent

//        JointControllerAbstract {
//            property string axis: ""

//            Component {
//                id: jointControllerTranslationComponent

//                JointControllerTranslation {

//                }
//            }

//            Component {
//                JointControllerRotation {

//                }
//            }

//            Loader {
//                sourceComponent: jointControllerTranslationComponent
//            }
//        }
//    }
    
    // TODO: jointControllerRotationComponent.createObject(parent, {"axis": "x"})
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
//                    widget+='    Component.onCompleted: {controlledValue["'+jointControllerDofId(jointName,i)+'"]='+jointControllerDofId(jointName,i)+'}\n';
                    widget+='    onValueChanged: sofaScene.sofaPythonInteractor.call("jointControllerInteractor", "setJointTarget","'+jointName+'",'+i+' ,value*Math.PI/180)\n';
                    widget+='}\n';
                }
            }
        }
        widget+='Button {\n';
        widget+='    iconSource: "qrc:///icon/list-remove.png"\n';
        widget+='    tooltip: "Remove this controller"\n';
        widget+='    onClicked: {\n';
        widget+='        sofaScene.sofaPythonInteractor.call("jointControllerInteractor", "removeJointController", "'+jointName+'");\n';
        widget+='        jc'+jointName+'.destroy();\n';
        widget+='        controlledJointList.splice(controlledJointList.indexOf("'+jointName+'"),1);\n';
        widget+='        addControllerButton.updateEnabled()\n';
        widget+='    }\n'
        widget+='}\n';
        widget+='}}';
//        console.log("jointControllerWidget: "+widget);
        return widget;
    }
    
    function init() {
        jointsListModel.clear();
        var jointNames = sofaScene.sofaPythonInteractor.call("jointControllerInteractor", "getJointIds");
        for (var i=0; i < jointNames.length; i++) {
            jointsListModel.append({text: jointNames[i]})
        }
        addControllerButton.updateEnabled();
    }

    function addController(jointName) {
        var mask = sofaScene.sofaPythonInteractor.call("jointControllerInteractor", "getJointMask", jointName);
        var currentPosition = sofaScene.sofaPythonInteractor.call("jointControllerInteractor", "getJointCurrentPosition", jointName);
//        console.log("JointController.addController: "+jointName+" "+mask+" "+currentPosition);
        Qt.createQmlObject(jointControllerWidget(jointName, mask, currentPosition), jointsControllerParent, jointName+"_ControllerWidget");
        controlledJointList.push(jointsCombo.currentText);
        addControllerButton.updateEnabled();
    }

    function setTargetValue(jointName, index, value) {
//        console.log("setTargetValue "+index+" "+value);
        var _value;
        if (index > 2)
             _value = Math.round(value*180/Math.PI);
        else
            _value=value;
//        controlledValue[jointControllerDofId(jointName,index)].value=_value;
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
                    var controllerCreated = sofaScene.sofaPythonInteractor.call("jointControllerInteractor", "addJointController", jointsCombo.currentText);
                    if (controllerCreated)
                        addController(jointsCombo.currentText)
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
