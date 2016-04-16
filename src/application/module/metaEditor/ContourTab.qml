import QtQuick 2.0
import QtQuick.Layouts 1.0
import Qt.labs.settings 1.0
import QtQuick.Controls 1.2
import QtQuick.Dialogs 1.1

SplitView {
    id: myContourTab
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

                ColumnLayout {
                    id: buttonsColumn
                    width:childrenRect.width
                    ColumnLayout {
                        id: entitiesButtonsColumn
                        enabled:true
                        width:childrenRect.width
                        Action {
                            id: openContourAction
                            text: qsTr("Open Contour file")
                            tooltip: qsTr("Open contour file")
                            iconSource: "qrc:///icon/document-open.png"
                            onTriggered: openContourDialog.open()
                        }
                        ToolButton { action: openContourAction }
                        FileDialog {
                            id: openContourDialog
                            title: qsTr("Open Contour File...")
                            nameFilters: ["Contour files (*.txt *.xml)"]
                            onAccepted: {
                                myMetaEditor.openContour(openContourDialog.fileUrl);
                                contourTools.enabled = true;
                                listView.selection.selectAll()
                            }
                        }
                        Action {
                            id: saveConotourAction
                            text: qsTr("Save Contour as")
                            iconSource: "qrc:///icon/document-save.png"
                            onTriggered: saveAsDialog.open()
                        }
                        ToolButton { action: saveConotourAction }
                        FileDialog {
                            id: saveAsDialog
                            title: qsTr("Save contour as...")
                            selectExisting: false
                            nameFilters: ["Contour files (*.xml)"]
                            onAccepted: {
                                myMetaEditor.saveContour(saveAsDialog.fileUrl)
                            }
                        }
                    }
                }

                RowLayout{
                    id: contourTools
                    enabled: false;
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
                        selectionMode:SelectionMode.MultiSelection
                        Layout.minimumHeight: 100
                        Layout.fillHeight: true
                        Layout.fillWidth: true
                        enabled: true
                        clip: true
                        focus: false
                        property variant vals;
                        function processClickedItem(index) {
                            listView2.selection.selectAll()
                            vals = myMetaEditor.getContourList(index+1);
                            for(var i =0; i<vals.length; i++){
                                contoursList.append({contour: vals[i]});
                            }

                            if(listView.selection.contains(index)){
                                myMetaEditor.contourDisplay(1,index+1)
                            }
                            else {
                               myMetaEditor.contourDisplay(0,index+1)
                            }
                        }

                        TableViewColumn {
                            role: "contour"
                            title: "Contours"
                        }
                        model: model1
                        headerVisible:true
                        onClicked:processClickedItem(row)
                    }

                    ListModel{
                        id:contoursList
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
                        model: contoursList
                        property variant vals;
                        function processClickedItem2(index) {
                            vals = myMetaEditor.getContourList(listView.currentRow+1,index+1);
                            for(var i =0; i<vals.length; i++){
                                contourPointsList.append({contour: vals[i]});
                            }

                            if(listView2.selection.contains(index)){
                                myMetaEditor.contourDisplay(1,listView.currentRow+1,index+1)
                            }
                            else {
                               myMetaEditor.contourDisplay(0,listView.currentRow+1,index+1)
                            }
                        }

                        TableViewColumn {
                            role: "contour"
                            title: "Contours"
                        }
                        onClicked:processClickedItem2(row)
                    }

                    ListModel{
                        id:contourPointsList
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
                        model: contourPointsList

                        function processClickedItem3(index) {
                            if(listView3.selection.contains(index)){
                                myMetaEditor.contourDisplay(1,listView.currentRow+1,listView2.currentRow+1,index+1)
                            }
                            else {
                               myMetaEditor.contourDisplay(0,listView.currentRow+1,listView2.currentRow+1,index+1)
                            }
                        }

                        TableViewColumn {
                            id: valueColumn3
                            role: "ValueRole"
                            title: "Contour Points"
                            movable: false
                            resizable: false
                        } // TableViewColumn
                        onClicked:processClickedItem3(row)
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
                    Button {
                        text: "Edit Contours"
                        tooltip: "Edit Contours"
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
    }
    function clipping(){
        myMetaEditor.setClipAxis(3);
        myMetaEditor.clipPlane();
    }

    function slicing(){
        myMetaEditor.setSliceAxis(3);
        myMetaEditor.slicePlane();
    }

    function updateLine(){
        myMetaEditor.updateContourLine(lineWidth.value)
    }

    Rectangle {
        id:editSection
        visible: false
        width: 250
        Text {
            id:editorHeading
            text: "CONTOUR EDITOR"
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
                    tooltip: "Contour Editing"
                    checkable: true
                    exclusiveGroup: group
                    iconSource: "qrc:///module/iitd/icon/contour_pt_edit.png"
                    onClicked:{
                        myMetaEditor.selectBoxWidget(true);
                    }
                }
                Button {
                    id: makeContour
                    iconSource: "qrc:///module/iitd/icon/contour_make.png"
                    tooltip: "Make Contour"
                    onClicked: {
                        myMetaEditor.makeContour();
                    }
                }
            }
            GroupBox{
                title:"Add Contour"
                ColumnLayout{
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
                        //onCurrentIndexChanged: myMetaEditor.setBodyRegion(currentIndex+1)
                    }
                    Button {
                        id: addContour
                        text: "Add Contour"
                        tooltip: "Add Contour"
                        onClicked: {
                            myMetaEditor.displayModel();
                        }
                    }
                }
            }
        }
    }
}
