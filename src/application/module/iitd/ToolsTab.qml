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

                ColumnLayout {
                    id: buttonsColumn
                    width:childrenRect.width
                    ColumnLayout {
                        id: entitiesButtonsColumn
                        enabled:true
                        width:childrenRect.width
                        Button {
							id: loadbutton
							action: loadFrameParameter
						} // Button
//                        Button {
//                            text: "Axes"
//                            tooltip: "clear selection"
//                        }
//                        Button {
//                            text: "Planes"
//                            tooltip: "clear selection"
//                        }
//                        Button {
//                            text: "Landmark"
//                            tooltip: "clear selection"
//                        }
//                        Button {
//                            text: "Points"
//                            tooltip: "clear selection"
//                        }
//                        Button {
//                            text: "Point Sets"
//                            tooltip: "clear selection"
//                        }
//                        Button {
//                            text: "Element Sets"
//                            tooltip: "clear selection"
//                        }
                    }
                }
   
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
					
		} //
		Action {
       id: loadFrameParameter
        text: qsTr("Coordinate Frames")
        shortcut: StandardKey.Refresh
        onTriggered: myWebbedDisplay.LoadFrames()
		}
		
        GroupBox{
            title:"Section View"
            ColumnLayout{
                RowLayout {
                    ExclusiveGroup { id: radioAxes }
                    RadioButton {id: clipXY; text: "XY"; exclusiveGroup: radioAxes ; checked: true ;property int a: 1;
                        onClicked:{
                            myIitd.setClipAxis(a);
                        }
                    }
                    RadioButton {id: clipYZ; text: "YZ"; exclusiveGroup: radioAxes;property int a: 2;
                        onClicked:{
                            myIitd.setClipAxis(a);
                        }
                    }
                    RadioButton {id: clipZX; text: "ZX"; exclusiveGroup: radioAxes;property int a: 3;
                        onClicked:{
                            myIitd.setClipAxis(a);
                        }
                    }
                }
                RowLayout {
                    ExclusiveGroup { id: radioSides }
                    RadioButton {id: clipPos; text: "+ve"; exclusiveGroup: radioSides ; checked: true ;property int a: 0;
                        onClicked:{
                            myIitd.setClipSide(a);
                        }
                    }
                    RadioButton {id: clipNeg; text: "-ve"; exclusiveGroup: radioSides;property int a: 1;
                        onClicked:{
                            myIitd.setClipSide(a);
                        }
                    }
                }
                RowLayout{
                    Button {
                        id: clipPlane
                        text: "Disect"
                        tooltip: "Disect"
                        onClicked: {
                            myIitd.clipPlane();
                        }
                    }
                }
            }
        }
        GroupBox{
            title:"Slice View"
            ColumnLayout{
                RowLayout {
                    ExclusiveGroup { id: radioAxes2 }
                    RadioButton {id: sliceXY; text: "XY"; exclusiveGroup: radioAxes2 ; checked: true ;property int a: 1;
                        onClicked:{
                            myIitd.setSliceAxis(a);
                        }
                    }
                    RadioButton {id: sliceYZ; text: "YZ"; exclusiveGroup: radioAxes2;property int a: 2;
                        onClicked:{
                            myIitd.setSliceAxis(a);
                        }
                    }
                    RadioButton {id: sliceZX; text: "ZX"; exclusiveGroup: radioAxes2;property int a: 3;
                        onClicked:{
                            myIitd.setSliceAxis(a);
                        }
                    }
                }
                RowLayout{
                    Label{ text:"Slice Tickness"}
                    SpinBox { id: sliceDistance;
                        decimals: 2
                        minimumValue: 0
                        maximumValue: 999
                        stepSize: 1
                        value: 3.00
                        onValueChanged: {
                            myIitd.setSliceDistance(sliceDistance.value);
                        }
                    }
                }

                RowLayout{
                    Button {
                        id: slicePlane
                        text: "Slice"
                        tooltip: "Slice"
                        onClicked: {
                            myIitd.slicePlane();
                        }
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

        }
    }
  
  
  }

    function updateLine(){
        myIitd.updateLine(lineWidth.value,lineLength.value)
    }
	
}
