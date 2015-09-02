import QtQuick 2.0
import QtQuick.Controls 1.2
import QtQuick.Layouts 1.0
import SofaBasics 1.0
import Scene 1.0

CollapsibleGroupBox {
    id: root
    implicitWidth: 0
    Layout.fillWidth: true

    title: "Anatomical frames controller"

    function frameControllerDofId(controllerName,i) {
        var id = "frame_"+controllerName+String(i)+"Input";
        id = id.replace('-','_'); //a qml id cannot contain a '-';
        return id;
    }

    function frameControllerWidget(controllerName, mask, currentPosition) {
        var dofLabel = ["x","y","z","rx","ry","rz"];
        var dofLabelColor = ["red","green","blue","red","green","blue"];
        var widget = "";
        widget+='import QtQuick 2.0\n';
        widget+='import QtQuick.Controls 1.2\n';
        widget+='import QtQuick.Layouts 1.0\n';

        widget+='GroupBox {\n';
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
                    widget+='    decimals: 1\n'
                    widget+='    value:'+Math.round(currentPosition[i]*180/Math.PI)+'\n'
                    widget+='    onValueChanged:onTargetChanged("'+controllerName+'",'+k+',value*Math.PI/180)\n';
                    widget+='}\n';
                }
                k++;
            }
        }
        widget+='}}';
//        console.log("frameControllerWidget: "+widget);
        return widget;
    }

    function onTargetChanged(controllerName, index, value) {
        sofaScene.pythonInteractor.call("anatomicalFramesControllersInteractor", "setTarget", controllerName, index, value)
    }

    ListModel {
        id: anatomicalFramesListModel
    }

    Connections {
        target: sofaScene
        onStatusChanged: {
            if (sofaScene.status === Scene.Ready && !sofaPositioning.scenePreparation) {
                anatomicalFramesListModel.clear();
                var frameNames = sofaScene.pythonInteractor.call("anatomicalFramesControllersInteractor", "getFrameNames");
                for (var i=0; i < frameNames.length; i++) {
                    anatomicalFramesListModel.append({text: frameNames[i]});
                }
                addControllerButton.updateEnabled();
            }
        }
    }

    ColumnLayout {
        width: parent.width
        GroupBox {
            Layout.fillWidth: true
            title: "New controller"
            ColumnLayout {
                width:parent.width
                RowLayout {
                    Layout.fillWidth: true
                    ComboBox {
                        id: frame1Combo
                        Layout.fillWidth: true
                        //                tooltip: "Select frame1"
                        model: anatomicalFramesListModel
                    }
                    ComboBox {
                        id: frame2Combo
                        Layout.fillWidth: true
                        //                tooltip: "Select frame2"
                        model: anatomicalFramesListModel
                    }
                    Button {
                        id: addControllerButton
                        text: "add"
                        tooltip:"Add controller for frame1 to frame2 rotation"
                        enabled: false
                        onClicked: {
                            var frame1Name = frame1Combo.currentText;
                            var frame2Name = frame2Combo.currentText;
                            var controllerName = frame1Name+"_to_"+frame2Name;
                            var mask = [];
//                            mask = mask.concat([dofXCheckBox.checked?1:0]);
//                            mask = mask.concat([dofYCheckBox.checked?1:0]);
//                            mask = mask.concat([dofZCheckBox.checked?1:0]);
//                            mask = mask.concat([dofRxCheckBox.checked?1:0]);
//                            mask = mask.concat([dofRyCheckBox.checked?1:0]);
//                            mask = mask.concat([dofRzCheckBox.checked?1:0]);
                            if (dofTranslationCheckBox.checked)
                                mask = [1,1,1,0,0,0];
                            else
                                mask = [0,0,0,1,1,1];

                            sofaScene.pythonInteractor.call("anatomicalFramesControllersInteractor", "addController", controllerName, frame1Name, frame2Name, mask);
                            var currentPosition = sofaScene.pythonInteractor.call("anatomicalFramesControllersInteractor", "getCurrentPosition", controllerName)
//                            console.log("currentPosition "+currentPosition)
                            Qt.createQmlObject(frameControllerWidget(controllerName, mask, currentPosition), framesControllerParent, controllerName+"_ControllerWidget");

                            var k=0;
                            for (var i=0; i<mask.length; ++i) {
                                if (mask[i]===1) {
                                    onTargetChanged(controllerName, k, currentPosition[i]);
                                    k++;
                                }
                            }
                            frame1Combo.currentIndex=-1;
                            frame1Combo.editText="";
                            frame2Combo.currentIndex=-1;
                            frame2Combo.editText="";
                        }
                        function updateEnabled() {
                            // TODO: prevent from adding twice the same controller
                            if (anatomicalFramesListModel.count>0
                                    && frame1Combo.currentIndex>=0 && frame2Combo.currentIndex>=0
                                    && frame1Combo.currentIndex!==frame2Combo.currentIndex)
                                enabled=true;
                            else
                                enabled=false;
                        }
                    }
                    Connections {
                        target: frame1Combo
                        onCurrentIndexChanged : addControllerButton.updateEnabled()
                    }
                    Connections {
                        target: frame2Combo
                        onCurrentIndexChanged : addControllerButton.updateEnabled()
                    }
                }
                RowLayout {
                    ExclusiveGroup { id: dofGroup }
                    CheckBox {
                        id: dofTranslationCheckBox
                        checked: true
                        text: "translation"
                        exclusiveGroup: dofGroup
                    }
                    CheckBox {
                        id: dofRotationCheckBox
                        checked: false
                        text: "rotation"
                        exclusiveGroup: dofGroup
                    }
                }
            }
        }
        ColumnLayout {
            Layout.fillWidth: true
            id: framesControllerParent
        }
    }
}
