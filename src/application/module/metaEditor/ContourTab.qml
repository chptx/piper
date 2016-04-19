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
                        id: contourBRList
                        ListElement {
                            nb: 1
                            contour: "Right_Foot"
                        }
                        ListElement {
                            nb: 2
                            contour: "Left_Foot"
                        }
                        ListElement {
                            nb: 3
                            contour: "Right_Ankle_to_Calf"
                        }
                        ListElement {
                            nb: 4
                            contour: "Left_Ankle_to_Calf"
                        }
                        ListElement {
                            nb: 5
                            contour: "Right_Knee_lower"
                        }
                        ListElement {
                            nb: 6
                            contour: "Left_Knee_lower"
                        }
                        ListElement {
                            nb: 7
                            contour: "Right_Knee_upper"
                        }
                        ListElement {
                            nb: 8
                            contour: "Left_Knee_upper"
                        }
                        ListElement {
                            nb: 9
                            contour: "Right_Thigh"
                        }
                        ListElement {
                            nb: 10
                            contour: "Left_Thigh"
                        }
                        ListElement {
                            nb: 11
                            contour: "Hip"
                        }
                        ListElement {
                            nb: 12
                            contour: "Abdomen"
                        }
                        ListElement {
                            nb: 13
                            contour: "Thorax"
                        }
                        ListElement {
                            nb: 14
                            contour: "Neck"
                        }
                        ListElement {
                            nb: 15
                            contour: "Head"
                        }
                        ListElement {
                            nb: 16
                            contour: "Right_Palm"
                        }
                        ListElement {
                            nb: 17
                            contour: "Left_Palm"
                        }
                        ListElement {
                            nb: 18
                            contour: "Right_Forearm"
                        }
                        ListElement {
                            nb: 19
                            contour: "Left_Forearm"
                        }
                        ListElement {
                            nb: 20
                            contour: "Right_Elbow_lower"
                        }
                        ListElement {
                            nb: 21
                            contour: "Left_Elbow_lower"
                        }
                        ListElement {
                            nb: 22
                            contour: "Right_Elbow_upper"
                        }
                        ListElement {
                            nb: 23
                            contour: "Left_Elbow_upper"
                        }
                        ListElement {
                            nb: 24
                            contour: "Right_Biceps"
                        }
                        ListElement {
                            nb: 25
                            contour: "Left_Biceps"
                        }
                        ListElement {
                            nb: 26
                            contour: "Right_biceps_to_shoulder"
                        }
                        ListElement {
                            nb: 27
                            contour: "Left_biceps_to_shoulder"
                        }
                        ListElement {
                            nb: 28
                            contour: "Hip_right"
                        }
                        ListElement {
                            nb: 29
                            contour: "Hip_left"
                        }
                        ListElement {
                            nb: 30
                            contour: "Keypoints"
                        }
                        ListElement {
                            nb: 31
                            contour: "Right_Abdomen"
                        }
                        ListElement {
                            nb: 32
                            contour: "Left_Abdomen"
                        }
                        ListElement {
                            nb: 33
                            contour: "Right_Thorax"
                        }
                        ListElement {
                            nb: 34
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
                        property variant vals;
                        function processClickedItem(index) {
                            contoursColumn.title =  contourBRList.get(index).contour + " Contours"
                            vals = myMetaEditor.getContourList(contourBRList.get(index).nb);
                            contoursList.clear()
                            for(var i =0; i<vals.length; i++){
                                contoursList.append({nb: i+1,contour: vals[i]});
                            }
                        }

                        TableViewColumn {
                            role: "nb"
                            title: "No."
                            width: 20
                        }
                        TableViewColumn {
                              role: "enabled"
                              width:20
                              delegate: CheckBox {
                                 checked:true
                                 onClicked: {
                                     if(checked == true){
                                         myMetaEditor.contourBodyRegionDisplay(1,model.nb - 1)
                                     }else{
                                         myMetaEditor.contourBodyRegionDisplay(0,model.nb - 1)
                                     }
                                 }
                              }
                           }
                        TableViewColumn {
                            role: "contour"
                            title: "Contour Body Regions"
                        }
                        model: contourBRList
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
                        model: contoursList
                        property variant vals;
                        function processClickedItem2(index) {
                            contourPtsColumn.title = "Contour Points of "+ contoursList.get(index).contour
                            vals = myMetaEditor.getContourList(listView.currentRow,index);
                            contourPointsList.clear()
                            for(var i =0; i<vals.length; i++){
                                contourPointsList.append({contour: vals[i]});
                            }
                        }

                        TableViewColumn {
                            role: "nb"
                            title: "No."
                            width: 20
                        }
                        TableViewColumn {
                          role: "enabled"
                          width:20
                          delegate: CheckBox {
                             checked:true
                             onClicked: {
                                 if(checked == true){
                                     myMetaEditor.contourDisplay(1,listView.currentRow,model.nb - 1)
                                 }else{
                                     myMetaEditor.contourDisplay(0,listView.currentRow,model.nb - 1)
                                 }
                             }
                          }
                       }
                        TableViewColumn {
                            id:contoursColumn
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
                                myMetaEditor.contourPointDisplay(1,listView.currentRow,listView2.currentRow,index)
                            }
                            else {
                               myMetaEditor.contourPointDisplay(0,listView.currentRow,listView2.currentRow,index)
                            }
                        }

                        TableViewColumn {
                            id:contourPtsColumn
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
