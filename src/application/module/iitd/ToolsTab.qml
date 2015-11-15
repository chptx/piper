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
                Button {
                    id: sectionBetween
                    text: "Section Between"
                    tooltip: "Section Between"
                    onClicked: {
                        myIitd.sectionBetween();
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
					Button {
                        id: projPoints
                        text: "Clear Project Points"
                        tooltip: "Clear Project Points"
                        onClicked: {
                            myIitd.projectPoints();
                        }
                    }
                    Button {
                        id: makeContour
                        text: "Make Contour"
                        tooltip: "Make Contour"
                        onClicked: {
                            myIitd.makeContour();
                        }
                    }
                    Button {
                        id: sliceBetween
                        text: "Slice Between"
                        tooltip: "Slice Between"
                        onClicked: {
                            myIitd.sliceBetween();
                        }
                    }
                }
            }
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
        GroupBox{
            title:"Tools"
            ColumnLayout{
                ExclusiveGroup { id: radioTools }
                RadioButton {id: noneTool; text: "None"; exclusiveGroup: radioTools ; checked: true ;property int a: 0;
                    onClicked:{
                        myIitd.setTool(a);
                    }
                }
                RadioButton {id: plotPointTool; text: "Plot Point"; exclusiveGroup: radioTools ; checked: flase ;property int a: 1;
                    onClicked:{
                        myIitd.setTool(a);
                    }
                }
                RadioButton {id: plotLineTool; text: "Plot Line"; exclusiveGroup: radioTools ; checked: flase ;property int a: 2;
                    onClicked:{
                        myIitd.setTool(a);
                    }
                }
                RadioButton {id: plotPlaneTool; text: "Plot Plane"; exclusiveGroup: radioTools ; checked: flase ;property int a: 3;
                    onClicked:{
                        myIitd.setTool(a);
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
