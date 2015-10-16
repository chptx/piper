import QtQuick 2.0
import QtQuick.Controls 1.2
import QtQuick.Controls.Styles 1.3
import QtQuick.Layouts 1.0
import SofaBasics 1.0
import Scene 1.0

CollapsibleGroupBox {
    id: root
    implicitWidth: 0
    Layout.fillWidth: true

    title: "Frame controller"

    property var dofLabel: ["x","y","z","rx","ry","rz"];
    property var dofLabelColor: ["red","green","blue","red","green","blue"];

    function frameControllerDofId(controllerName,i) {
        var id = "frame_"+controllerName+String(i)+"Input";
        id = id.replace('-','_'); //a qml id cannot contain a '-';
        return id;
    }

    function frameControllerWidget(controllerName, mask, currentPosition) {
        var widget = "";
        widget+='import QtQuick 2.0\n';
        widget+='import QtQuick.Controls 1.2\n';
        widget+='import QtQuick.Layouts 1.0\n';

        widget+='GroupBox {\n';
        widget+='    id : fc' + controllerName + '\n';
        widget+='    title :"' + controllerName + '"\n';
        widget+='RowLayout {\n';
        var k = 0; // index of the target value
//        console.log("mask: "+mask);
        for (var i=0 ; i < mask.length ; i++) {
            if (mask[i]===1) {
                if (i<3) {
                    // translation parameter
                    widget+='Label {\n'
                    widget+='    color: "'+dofLabelColor[i]+'"\n'
                    widget+='    text: "'+dofLabel[i]+':"'
                    widget+='}\n';
                    widget+='SpinBox {\n';
                    widget+='    id: '+frameControllerDofId(controllerName,i)+'\n';
                    widget+='    suffix: "mm"\n' // TODO: take care of units
                    widget+='    minimumValue: -1000.\n'
                    widget+='    maximumValue:  1000.\n'
                    widget+='    stepSize: 5.\n'
                    widget+='    decimals: 1\n'
                    widget+='    value:'+currentPosition[i]+'\n'
                    widget+='    onValueChanged:onTargetChanged("'+controllerName+'",'+k+',value)\n';
                    widget+='}\n';
                }
                else {
                    // rotation parameter
                    widget+='Label {\n'
                    widget+='    color: "'+dofLabelColor[i]+'"\n'
                    widget+='    text: "'+dofLabel[i]+':"'
                    widget+='}\n';
                    widget+='SpinBox {\n';
                    widget+='    id: '+frameControllerDofId(controllerName,i)+'\n';
                    widget+='    suffix: "°"\n'
                    widget+='    minimumValue: -180.\n'
                    widget+='    maximumValue:  180.\n'
                    widget+='    stepSize: 5.\n'
                    widget+='    decimals: 0\n'
                    widget+='    value:'+Math.round(currentPosition[i]*180/Math.PI)+'\n'
                    widget+='    onValueChanged:onTargetChanged("'+controllerName+'",'+k+',value*Math.PI/180)\n';
                    widget+='}\n';
                }
                k++;
            }
        }
        widget+='Button {\n';
//        widget+='    text:"remove"\n';
        widget+='    iconSource: "qrc:///icon/list-remove.png"\n';
        widget+='    tooltip: "Remove this controller"\n';
        widget+='    onClicked: {';
        widget+='        sofaScene.pythonInteractor.call("frameControllerInteractor", "removeController", "'+controllerName+'");\n';
        widget+='        fc'+controllerName+'.destroy();\n';
        widget+='    }\n'
        widget+='}\n';
        widget+='}}';
//        console.log("frameControllerWidget: "+widget);
        return widget;
    }

    function onTargetChanged(controllerName, index, value) {
        sofaScene.pythonInteractor.call("frameControllerInteractor", "setTarget", controllerName, index, value)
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

    Connections {
        target: sofaScene
        onStatusChanged: {
            if (sofaScene.status === Scene.Ready && !sofaPositioning.scenePreparation) {
                frameListModel.clear();
                var frameNames = sofaScene.pythonInteractor.call("frameControllerInteractor", "getFrameNames");
//                console.log("FrameController "+frameNames);
                for (var i=0; i < frameNames.length; i++) {
                    frameListModel.append({text: frameNames[i]});
                }
                root.updateEnabled();
            }
        }
    }

    ColumnLayout {
        width: parent.width
        ColumnLayout {
            Layout.fillWidth: true
            id: frameControllerParent
        }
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
//                    text: "add"
                    iconSource: "qrc:///icon/list-add.png"
                    tooltip:"Add controller for frame1 to frame2 rotation"
                    enabled: false
                    onClicked: {
                        var frame1Name = frame1Combo.currentText;
                        var frame2Name = frame2Combo.currentText;
                        var controllerName = frame1Name+"_to_"+frame2Name
                        var mask = [];
                        mask = mask.concat([dofXCheckBox.checked?1:0]);
                        mask = mask.concat([dofYCheckBox.checked?1:0]);
                        mask = mask.concat([dofZCheckBox.checked?1:0]);
                        mask = mask.concat([dofRxCheckBox.checked?1:0]);
                        mask = mask.concat([dofRyCheckBox.checked?1:0]);
                        mask = mask.concat([dofRzCheckBox.checked?1:0]);
//                        mask = mask.concat([0,0,0]);

                        for (var k=0; k< mask.length; ++k) {
                            controllerName += mask[k]===1?"_"+dofLabel[k]:"";
                        }

                        sofaScene.pythonInteractor.call("frameControllerInteractor", "addController", controllerName, frame1Name, frame2Name, mask);
                        var currentPosition = sofaScene.pythonInteractor.call("frameControllerInteractor", "getCurrentPosition", controllerName)
//                            console.log("currentPosition "+currentPosition)
                        Qt.createQmlObject(frameControllerWidget(controllerName, mask, currentPosition), frameControllerParent, controllerName+"_ControllerWidget");

                        var k=0;
                        for (var i=0; i<mask.length; ++i) {
                            if (mask[i]===1) {
                                onTargetChanged(controllerName, k, currentPosition[i]);
                                k++;
                            }
                        }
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
