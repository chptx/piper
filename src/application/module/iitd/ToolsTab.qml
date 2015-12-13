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
//                        Button {
//                            id: makeFrames
//                            text: "Make Frames"
//                            tooltip: "Make Frames"
//                            onClicked: {
//                                myIitd.makeFrames(framesNumb.value);
//                            }
//                        }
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
//                        Button {
//                            id: makeFrameContour
//                            text: "Make Frame Contour"
//                            tooltip: "Make Frame Contour"
//                            onClicked: {
//                                myIitd.makeFrameContour(framesNumb.value, frameNumb.value);
//                            }
//                        }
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
                    }
                }

            }
        }
    }

    function updateLine(){
        myIitd.updateLine(lineWidth.value,lineLength.value)
    }
	
}
