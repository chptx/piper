import QtQuick 2.0
import QtQuick.Layouts 1.0
import Qt.labs.settings 1.0
import QtQuick.Controls 1.2
import QtQuick.Dialogs 1.1

SplitView {
    id: myFrameTab
    anchors.fill: parent
    orientation: Qt.Horizontal
    Rectangle {
        Layout.fillWidth: true
        height:childrenRect.height

        ColumnLayout {

            Layout.fillWidth: true
            Layout.alignment: Qt.AlignTop
            RowLayout {
                id: displayTools
                Layout.alignment: Qt.AlignTop
                Layout.fillWidth: true
   
                ListModel{
                    id:framesList
                }

                TableView {
                    id: listView
                    Layout.minimumHeight: 100
                    Layout.fillHeight: true
                    Layout.fillWidth: true
                    clip: true
                    focus: false
                    headerVisible:true
                    selectionMode:SelectionMode.MultiSelection
                    model: framesList
                    property variant vals;

                    function getList() {
                        vals = myMetaEditor.getFrameList();
                        for(var i =0; i<vals.length; i++){
                            framesList.append({contour: vals[i]});
                        }
                    }

                    function processClickedItem(index) {
                        if(listView.selection.contains(index)) {
                            myMetaEditor.frameDisplay(1,index+1)
                        }
                        else {
                            myMetaEditor.frameDisplay(0,index+1)
                        }
                    }

                    TableViewColumn {
                        role: "frames"
                        title: "Frames"
                    }
                    onClicked:processClickedItem(row)
                    Component.onCompleted: {
                        getList()
                    }
                }

                /*
                GroupBox{
                    title:"Frame Line Options"
                    RowLayout{
                        Label{ text:"Width"}
                        SpinBox { id: lineWidth;
                            decimals: 2
                            minimumValue: 0
                            maximumValue: 999
                            stepSize: 1
                            value: 3.00
                            onValueChanged: {
                                updateLine()
                            }
                        }
                    }
                }*/

                Button {
                    text: "Edit Frames"
                    tooltip: "Edit Frames"
                    checkable: true
                    onClicked: {
                        if(editSection.visible == true){
                            editSection.visible = false
                        }else{
                            editSection.visible = true
                        }
                    }
                }

            }
        }        
    }
    Rectangle {
        id:editSection
        visible: false
        width: 250
        Text {
            id:editorHeading
            text: "FRAME EDITOR"
            anchors.left: parent.left
            anchors.top: parent.top
            width: parent.width
            horizontalAlignment : Text.AlignHCenter
        }
        ColumnLayout{
            width: parent.width
            anchors.top: editorHeading.bottom
            Layout.fillHeight: true
            RowLayout{
                width: parent.width
                Button{
                    id: framesMake
                    tooltip: "Make Frames"
                    checkable: true
                    exclusiveGroup: group
                    iconSource: "qrc:///module/iitd/icon/frame_make.png"
                    onClicked:{
                        myMetaEditor.makeFrames(framesNumb.value);
                    }
                }
            }
            RowLayout{
                width: parent.width
                ColumnLayout{
                    anchors.centerIn: parent
                    GroupBox{
                        id: makeFramesOptions
                        title:"Make Frames"
                        ColumnLayout{
                            RowLayout{
                                Label{ text:"No. of Frames"}
                                SpinBox { id: framesNumb;
                                    decimals: 0
                                    minimumValue: 1
                                    maximumValue: 999
                                    stepSize: 1
                                    value: 1
                                    onValueChanged: {
                                        frameNumb.maximumValue = framesNumb.value;
                                        myMetaEditor.makeFrames(framesNumb.value);
                                    }
                                }
                            }
                            RowLayout{
                                Label{ text:"Frame No."}
                                SpinBox { id: frameNumb;
                                    decimals: 0
                                    minimumValue: 1
                                    maximumValue: 999
                                    stepSize: 1
                                    value: 1
                                }
                            }
                        }
                    }
                }
            }
        }
    }
}
