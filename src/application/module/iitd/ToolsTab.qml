import QtQuick 2.0
import QtQuick.Layouts 1.0
import Qt.labs.settings 1.0
import QtQuick.Controls 1.2
import QtQuick.Dialogs 1.1
import piper.Webbed 1.0

ScrollView {
    id: myToolsTab

    Layout.fillWidth: true

    Rectangle {
	
	Webbed {
       id: myWebbedDisplay
    }
        Layout.fillWidth: true
        height:childrenRect.height

        ColumnLayout {
            Layout.fillWidth: true
            Layout.alignment: Qt.AlignTop
            RowLayout {
                id: displayTools
                Layout.alignment: Qt.AlignTop
                Layout.fillWidth: true
   
                TableView {
                    id: listparamnames
                    Layout.minimumHeight: 100
                    Layout.fillWidth: true
                    //width: 500
                    height: 150
                    model: myWebbedDisplay.getModel()
                    function processClickedItem(index) {
                        if(listparamnames.selection.contains(index)) {
                            myIitd.setFrameActivated(index,true)
                            //mySofaDisplay.stepIfNeeded(listparamnames.model[index])
                        }
                        else {
                            myIitd.setFrameActivated(index,false)
                        }
                    }
                    TableViewColumn {
                        id: nameColumn
                        role: "NameRole"
                        title: "Frame ID"
                        movable: false
                        resizable: true
                    } // TableViewColumn
                    TableViewColumn {
                        id: valueColumn
                        role: "ValueRole"
                        title: "Frame Origin ID"
                        movable: false
                        resizable: false
                    } // TableViewColumn

                    selectionMode:SelectionMode.MultiSelection
                    selection.onSelectionChanged :{
                    }
                    onClicked:processClickedItem(row)
                    onDoubleClicked:processClickedItem(row)

                }
                Action {
                    id: loadFrameParameter
                    text: qsTr("Coordinate Frames")
                    shortcut: StandardKey.Refresh
                    onTriggered: myWebbedDisplay.LoadFrames()
                }
                GroupBox{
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
                                }
                            }
                        }
                        Button {
                            id: makeFrames
                            text: "Make Frames"
                            tooltip: "Make Frames"
                            onClicked: {
                                myIitd.makeFrames(framesNumb.value);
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
                        Button {
                            id: makeFrameContour
                            text: "Make Frame Contour"
                            tooltip: "Make Frame Contour"
                            onClicked: {
                                myIitd.makeFrameContour(framesNumb.value, frameNumb.value);
                            }
                        }
                    }
                }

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
                        Label{ text:"Length"}
                        SpinBox { id: lineLength;
                            decimals: 2
                            minimumValue: 0
                            maximumValue: 999
                            stepSize: 1
                            value: 0.50
                            onValueChanged: {
                                updateLine()
                            }
                        }
                    }
                }
                GroupBox{
                    title:"Add Contour"
                    ColumnLayout{
                        RowLayout{
                            Label{ text:"Body Region"}
                            ComboBox {
                                currentIndex: 0
                                model: ListModel {
                                    id: cbItems
                                    ListElement {text: "Right Foot";bodyRegion: "1";}
                                    ListElement {text: "Left Foot";bodyRegion: "2";}
                                    ListElement {text: "Right Ankle to Calf";bodyRegion: "3";}
                                    ListElement {text: "Left Ankle to Calf";bodyRegion: "4";}
                                    ListElement {text: "Right Knee lower";bodyRegion: "5";}
                                    ListElement {text: "Left Knee lower";bodyRegion: "6";}
                                    ListElement {text: "Right Knee upper";bodyRegion: "7";}
                                    ListElement {text: "Left Knee upper";bodyRegion: "8";}
                                    ListElement {text: "Right Thigh";bodyRegion: "9";}
                                    ListElement {text: "Left Thigh";bodyRegion: "10";}
                                    ListElement {text: "Hip";bodyRegion: "11";}
                                    ListElement {text: "Abdomen";bodyRegion: "12";}
                                    ListElement {text: "Thorax";bodyRegion: "13";}
                                    ListElement {text: "Neck";bodyRegion: "14";}
                                    ListElement {text: "Head";bodyRegion: "15";}
                                    ListElement {text: "Right Palm";bodyRegion: "16";}
                                    ListElement {text: "Left Palm";bodyRegion: "17";}
                                    ListElement {text: "Right Forearm";bodyRegion: "18";}
                                    ListElement {text: "Left Forearm";bodyRegion: "19";}
                                    ListElement {text: "Right Elbow lower";bodyRegion: "20";}
                                    ListElement {text: "Left Elbow lower";bodyRegion: "21";}
                                    ListElement {text: "Right Elbow upper";bodyRegion: "22";}
                                    ListElement {text: "Left Elbow upper";bodyRegion: "23";}
                                    ListElement {text: "Right Biceps";bodyRegion: "24";}
                                    ListElement {text: "Left Biceps";bodyRegion: "25";}
                                    ListElement {text: "Right biceps to shoulder";bodyRegion: "26";}
                                    ListElement {text: "Left biceps to shoulder";bodyRegion: "27";}
                                    ListElement {text: "Hip right";bodyRegion: "28";}
                                    ListElement {text: "Hip left";bodyRegion: "29";}
                                    ListElement {text: "Keypoints";bodyRegion: "30";}
                                    ListElement {text: "Right Abdomen";bodyRegion: "31";}
                                    ListElement {text: "Left Abdomen";bodyRegion: "32";}
                                    ListElement {text: "Right Thorax";bodyRegion: "33";}
                                    ListElement {text: "Left Thorax";bodyRegion: "34";}
                                }
                                width: 200
                                onCurrentIndexChanged: myIitd.setBodyRegion(currentIndex+1)
                            }
                        }
                        Button {
                            id: addContour
                            text: "Add Contour"
                            tooltip: "Add Contour"
                            onClicked: {
                                myIitd.addContour();
                            }
                        }
                    }
                }
            }
        }
    }

    function updateLine(){
        myIitd.updateLine(lineWidth.value,lineLength.value)
    }
	
}
