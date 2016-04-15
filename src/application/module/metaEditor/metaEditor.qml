import QtQuick 2.0
import QtQuick.Controls 1.2
import QtQuick.Layouts 1.0
import Qt.labs.settings 1.0
import QtQuick.Dialogs 1.1
import QtQuick.Controls.Styles 1.2
import QtGraphicalEffects 1.0

import SofaBasics 1.0
import SofaWidgets 1.0

import piper.MetaEditor 1.0
import VtkQuick 1.0
import piper.VtkDisplay 1.0

Item {
    objectName: "MetaEditorModuleRoot"
    id: root
    anchors.fill: parent

    MetaEditor {
        id: myMetaEditor
        Component.onCompleted : {
            myMetaEditor.displayModel();
        }
    }


    SplitView {
        anchors.fill: parent
        orientation: Qt.Horizontal
        layer.enabled: true

        SplitView {
            id: splitViewDisplayTools
            Layout.minimumWidth: 400
            Layout.fillWidth: true
            Layout.fillHeight: true
            orientation: Qt.Vertical

            Rectangle {
                color: "lightgrey"
                Layout.fillWidth: true
                height:250

                TabView {
                    id: tabView
                    anchors.fill: parent
                    Layout.fillWidth: true
                    Layout.minimumHeight: 250
                    Layout.preferredHeight: 250
                    Tab {
                        title: "Display Options"
                        Layout.fillWidth: true
                         id: tab1
                        DisplayTab {
                            id: myDisplayTab
                        }
                    }
                    Tab {
                        title: "Frames"
                        Layout.fillWidth: true
                        ToolsTab {
                            id: myToolsTab
                        }
                    }
                    Tab {
                        title: "Contours"
                        Layout.fillWidth: true
                        ContoursTab {
                            id: myContoursTab
                        }
                    }
                }
            }

            Item {
                RadialGradient {
                    anchors.fill: parent
                    gradient: Gradient {
                        GradientStop { position: 0.0; color: "#2980b9" }
                        GradientStop { position: 0.5; color: "#2c3e50" }
                    }
                    verticalRadius: horizontalRadius
                }

                VtkRenderWindow{
                    id: metaEditorRenderWindow
                    objectName : "metadataEditorRenderWindow"
                    anchors.fill : parent
                    Component.onCompleted : {
                        metaEditorDisplay.frameBuffer = Qt.binding(function(){ return metaEditorRenderWindow })
                        metaEditorDisplay.initialize()
                    }
                }
            }
        }
        Rectangle {
            clip: true
            color: "lightgrey"
            Layout.minimumWidth: 150
            Layout.fillHeight: true
            ColumnLayout {
                width: parent.width
                ExclusiveGroup {
                    id: group
                    onCurrentChanged: {
                        current.checked = true
                        if(framesMake.checked == true){
                            makeFramesOptions.visible = true;
                        }else{
                            makeFramesOptions.visible = false;
                        }
                    }
                }

                CollapsibleGroupBox {
                    Layout.fillWidth: true
                    title: "Pickers"
                    ColumnLayout{
                        RowLayout{
                            ColumnLayout {
                              anchors.centerIn: parent
                              RowLayout{
                                  anchors.centerIn: parent;
                                  Button{
                                      iconSource: "qrc:///module/iitd/icon/cursor.png"
                                      tooltip: "Entity Picker"
                                      checkable: true
                                      exclusiveGroup: group
                                      onClicked:{
                                          myMetaEditor.setPickingType(3);
                                      }
                                  }
                                  Button{
                                      tooltip: "Node Picker"
                                      checkable: true
                                      exclusiveGroup: group
                                      iconSource: "qrc:///module/iitd/icon/cursor.png"
                                      onClicked:{
                                          myMetaEditor.setPickingType(0);
                                      }
                                  }
                                  Button{
                                      tooltip: "Face Picker"
                                      checkable: true
                                      exclusiveGroup: group
                                      iconSource: "qrc:///module/iitd/icon/cursor.png"
                                      onClicked:{
                                          myMetaEditor.setPickingType(1);
                                      }
                                  }
                                  Button{
                                      tooltip: "Element Picker"
                                      checkable: true
                                      exclusiveGroup: group
                                      iconSource: "qrc:///module/iitd/icon/cursor.png"
                                      onClicked:{
                                          myMetaEditor.setPickingType(2);
                                      }
                                  }
                              }
                            }
                        }
                    }
                }

                CollapsibleGroupBox {
                    Layout.fillWidth: true
                    title: "Tools"
                    ColumnLayout{
                        RowLayout{
                            ColumnLayout {
                              anchors.centerIn: parent
                              RowLayout{
                                  anchors.centerIn: parent;
                                  Button{
                                      iconSource: "qrc:///module/iitd/icon/cursor.png"
                                      tooltip: "Default Cursor"
                                      checkable: true
                                      checked: true
                                      exclusiveGroup: group
                                      onClicked:{
                                          myMetaEditor.selectBoxWidget(false);
                                      }
                                  }
                                  Button{
                                      tooltip: "Plot Plane"
                                      checkable: true
                                      exclusiveGroup: group
                                      iconSource: "qrc:///module/iitd/icon/plot_plane.png"
                                      onClicked:{
                                          myMetaEditor.boundSelector();
                                      }
                                  }
                                  Button{
                                      tooltip: "Contour Editing"
                                      checkable: true
                                      exclusiveGroup: group
                                      iconSource: "qrc:///module/iitd/icon/contour_pt_edit.png"
                                      onClicked:{
                                          myMetaEditor.selectBoxWidget(true);
                                      }
                                  }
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
                            }
                        }

                        RowLayout{
                            ColumnLayout{
                                anchors.centerIn: parent
                                GroupBox{
                                    id: makeFramesOptions
                                    visible: false;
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

                        RowLayout{
                            ColumnLayout {
                              anchors.centerIn: parent
                              RowLayout{
                                  anchors.centerIn: parent;
                                  Button{
                                      iconSource: "qrc:///module/iitd/icon/cursor.png"
                                      tooltip: "Default Cursor"
                                      checkable: true
                                      exclusiveGroup: group
                                      onClicked:{
                                          myMetaEditor.setTool(4);
                                      }
                                  }
                              }
                            }
                        }
                    }
                }

                CollapsibleGroupBox {
                    Layout.fillWidth: true
                    title: "Slice / Section View"
                    ColumnLayout {
                        width: parent.width
                        RowLayout{
                            GroupBox{
                                title: "Planes"
                                ColumnLayout{
                                    ExclusiveGroup { id: radioAxes }
                                    RadioButton {id: clipXY; text: "XY"; exclusiveGroup: radioAxes ;property int a: 1;
                                        onClicked:{
                                            myMetaEditor.setClipAxis(a);
                                        }
                                    }
                                    RadioButton {id: clipYZ; text: "YZ"; exclusiveGroup: radioAxes;property int a: 2;
                                        onClicked:{
                                            myMetaEditor.setClipAxis(a);
                                        }
                                    }
                                    RadioButton {id: clipZX; text: "ZX"; exclusiveGroup: radioAxes; checked: true ;property int a: 3;
                                        onClicked:{
                                            myMetaEditor.setClipAxis(a);
                                        }
                                    }
                                }
                            }

                            GroupBox{
                                title: "Sides"
                                ColumnLayout{
                                    ExclusiveGroup { id: radioSides }
                                    RadioButton {id: clipPos; text: "+ve"; exclusiveGroup: radioSides ; checked: true ;property int a: 0;
                                        onClicked:{
                                            myMetaEditor.setClipSide(a);
                                        }
                                    }
                                    RadioButton {id: clipNeg; text: "-ve"; exclusiveGroup: radioSides;property int a: 1;
                                        onClicked:{
                                            myMetaEditor.setClipSide(a);
                                        }
                                    }
                                }
                            }
                        }

                        ColumnLayout{
                            Label{ text:"Slice Tickness"}
                            SpinBox { id: sliceDistance;
                                decimals: 2
                                minimumValue: 0
                                maximumValue: 999
                                stepSize: 1
                                value: 3.00
                                onValueChanged: {
                                    myMetaEditor.setSliceDistance(sliceDistance.value);
                                }
                            }
                            RowLayout{
                                Button {
                                    id: clipPlane
                                    tooltip: "Disect"
                                    iconSource: "qrc:///module/iitd/icon/disect.png"
                                    onClicked: {
                                        myMetaEditor.clip();
                                    }
                                }
                                Button {
                                    id: slicePlane
                                    iconSource: "qrc:///module/iitd/icon/slice.png"
                                    tooltip: "Slice"
                                    onClicked: {
                                        myMetaEditor.slicePlane();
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
            }
        }
    }
}
