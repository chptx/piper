import QtQuick 2.0
import QtQuick.Layouts 1.0
import Qt.labs.settings 1.0
import QtQuick.Controls 1.2
import QtQuick.Dialogs 1.1

import piper.Contour 1.0
import piper.ContourPoints 1.0

ScrollView {
    id: myContoursTab

    Layout.fillWidth: true

    Rectangle {
        Contour {
           id: myContourDisplay
        }
        ContourPoints {
           id: myContourPointsDisplay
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
                            id: readContours
                            text: "Read Contours"
                            tooltip: "Read Contours"
                            onClicked: {
                                myIitd.readContours()
                            }
                        }
                        Button {
                            id: writeContoursXML
                            text: "Write XML"
                            tooltip: "Write XML"
                            onClicked: {
                                myIitd.writeXML()
                            }
                        }
                        Button {
                            id: readContoursXML
                            text: "Read XML"
                            tooltip: "Read XML"
                            onClicked: {
                                myIitd.readContours2()
                            }
                        }
                    }
                }

                ListModel {
                    id: model1
                    ListElement {
                        contour: "Right_Foot"
                    }
                    ListElement {
                        contour: "Left_Foot"
                    }				  // body_region = 2
                    ListElement {
                        contour: "Right_Ankle_to_Calf"
                    }	  // body_region = 3
                    ListElement {
                        contour: "Left_Ankle_to_Calf"
                    }		  // body_region = 4
                    ListElement {
                        contour: "Right_Knee_lower"
                    }		  // body_region = 5
                    ListElement {
                        contour: "Left_Knee_lower"
                    }		  // body_region = 6
                    ListElement {
                        contour: "Right_Knee_upper"
                    }		  // body_region = 7
                    ListElement {
                        contour: "Left_Knee_upper"
                    }		  // body_region = 8
                    ListElement {
                        contour: "Right_Thigh"
                    }			  // body_region = 9
                    ListElement {
                        contour: "Left_Thigh"
                    }				  // body_region = 10
                    ListElement {
                        contour: "Hip"
                    }					  // body_region = 11
                    ListElement {
                        contour: "Abdomen"
                    }				  // body_region = 12
                    ListElement {
                        contour: "Thorax"
                    }					  // body_region = 13
                    ListElement {
                        contour: "Neck"
                    }					  // body_region = 14
                    ListElement {
                        contour: "Head"
                    }					  // body_region = 15
                    ListElement {
                        contour: "Right_Palm"
                    }				  // body_region = 16
                    ListElement {
                        contour: "Left_Palm"
                    }				  // body_region = 17
                    ListElement {
                        contour: "Right_Forearm"
                    }			  // body_region = 18
                    ListElement {
                        contour: "Left_Forearm"
                    }			  // body_region = 19
                    ListElement {
                        contour: "Right_Elbow_lower"
                    }		  // body_region = 20
                    ListElement {
                        contour: "Left_Elbow_lower"
                    }		  // body_region = 21
                    ListElement {
                        contour: "Right_Elbow_upper"
                    }		  // body_region = 22
                    ListElement {
                        contour: "Left_Elbow_upper"
                    }		  // body_region = 23
                    ListElement {
                        contour: "Right_Biceps"
                    }			  // body_region = 24
                    ListElement {
                        contour: "Left_Biceps"
                    }			  // body_region = 25
                    ListElement {
                        contour: "Right_biceps_to_shoulder"
                    }  // body_region = 26
                    ListElement {
                        contour: "Left_biceps_to_shoulder"
                    }  // body_region = 27
                    ListElement {
                        contour: "Hip_right"
                    }   				  // body_region = 28
                    ListElement {
                        contour: "Hip_left"
                    }   				  // body_region = 29
                    ListElement {
                        contour: "Keypoints"
                    }   				  // body_region = 30
                    ListElement {
                        contour: "Right_Abdomen"
                    }   		      // body_region = 31
                    ListElement {
                        contour: "Left_Abdomen"
                    }   			  // body_region = 32
                    ListElement {
                        contour: "Right_Thorax"
                    }   			  // body_region = 33
                    ListElement {
                        contour: "Left_Thorax"
                    }
                }
                TableView  {
                    id : listView

                    Layout.minimumHeight: 100
                    Layout.fillHeight: true
                    Layout.fillWidth: true
                    enabled: true
                    clip: true
                    focus: false

                    function processClickedItem(index) {
                        myContourDisplay.setBodyRegion(index)
                        myIitd.contourDisplay(index)
                    }

                    TableViewColumn {
                        role: "contour"
                        title: "Contours"
                    }
                    model: model1
                    headerVisible:true
                    selectionMode:SelectionMode.SingleSelection
                    onClicked:processClickedItem(row+1)
                }
                TableView {
                    id: listView2
                    Layout.minimumHeight: 100
                    Layout.fillHeight: true
                    Layout.fillWidth: true
                    clip: true
                    focus: false
                    headerVisible:true
                    selectionMode:SelectionMode.MultiSelection
                    model: myContourDisplay.getModel()

                    function processClickedItem2(index) {
                        myContourPointsDisplay.listContourPoints(listView.currentRow + 1,index)
                        myIitd.singleContourDisplay(index)
                    }

                    TableViewColumn {
                        id: valueColumn
                        role: "ValueRole"
                        title: "Contour"
                        movable: false
                        resizable: false
                    } // TableViewColumn
                    onClicked:processClickedItem2(row+1)
                }
                TableView {
                    id: listView3
                    Layout.minimumHeight: 100
                    Layout.fillHeight: true
                    Layout.fillWidth: true
                    clip: true
                    focus: false
                    headerVisible:true
                    selectionMode:SelectionMode.MultiSelection
                    model: myContourPointsDisplay.getModel()

                    function processClickedItem3(index) {
                        myIitd.singleContourPointDisplay(listView.currentRow + 1,listView2.currentRow + 1,index)
                    }

                    TableViewColumn {
                        id: valueColumn3
                        role: "ValueRole"
                        title: "Contour Points"
                        movable: false
                        resizable: false
                    } // TableViewColumn
                    onClicked:processClickedItem3(row+1)
                }
                GroupBox{
                    title:"Contour Editing"
                    ColumnLayout{
                        Button {
                            id: addCntrPt
                            text: "Add Point"
                            tooltip: "Add Point"
                            onClicked: {
                               myIitd.addContourPoint();
                            }
                        }
                        Button {
                            id: removeCntrPt
                            text: "Delete Point"
                            tooltip: "Delete Point"
                            onClicked: {
                               myIitd.removeContourPoint();
                            }
                        }
                    }
                }
                GroupBox{
                    title:"Section View"
                    ColumnLayout{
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
                                   clipping()
                                }
                            }
                        }
                    }
                }
                GroupBox{
                    title:"Slice View"
                    ColumnLayout{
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
                                    slicing()
                                }
                            }
                        }
                    }
                }
                GroupBox{
                    title:"Contour Line Options"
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
                GroupBox{
                    title:"Contour Editing"
                    ColumnLayout{
                        ExclusiveGroup { id: radioContourTools }
                        RadioButton {id: noneTool; text: "None"; exclusiveGroup: radioContourTools ; checked: true ;property int a: 0;
                            onClicked:{
                                //myIitd.setTool(a);
                            }
                        }
                        RadioButton {id: addContourTool; text: "Add Contour"; exclusiveGroup: radioContourTools ; checked: flase ;property int a: 1;
                            onClicked:{
                                //myIitd.setTool(a);
                            }
                        }
                        RadioButton {id: delContourTool; text: "Delete Contour"; exclusiveGroup: radioContourTools ; checked: flase ;property int a: 2;
                            onClicked:{
                                //myIitd.setTool(a);
                            }
                        }
                        RadioButton {id: editContourTool; text: "Edit Contour"; exclusiveGroup: radioContourTools ; checked: flase ;property int a: 3;
                            onClicked:{
                                //myIitd.setTool(a);
                            }
                        }
                    }
                }
            }
        }
    }
    function clipping(){
        myIitd.setClipAxis(3);
        myIitd.clipPlane();
    }

    function slicing(){
        myIitd.setSliceAxis(3);
        myIitd.slicePlane();
    }

    function updateLine(){
        myIitd.updateContourLine(lineWidth.value)
    }
}
