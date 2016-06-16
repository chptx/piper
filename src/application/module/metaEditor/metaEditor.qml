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
import piper.MetaDisplay 1.0
import "../check"
import Piper 1.0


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
                        title: "Editor"
                        Layout.fillWidth: true
                        EditorTab {
                            id: myEditorTab
                        }
                    }/*
                    Tab {
                        title: "Landmarks"
                        Layout.fillWidth: true
                        LandmarkTab {
                            id: myLandmarkTab
                        }
                    }
                    Tab {
                        title: "Frames"
                        Layout.fillWidth: true
                        FrameTab {
                            id: myFrameTab
                        }
                    }
                    Tab {
                        title: "Contours"
                        Layout.fillWidth: true
                        ContourTab {
                            id: myContourTab
                        }
                    }*/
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
                        vtkDisplay.frameBuffer = Qt.binding(function(){ return metaEditorRenderWindow })
                        vtkDisplay.initialize()
                        metaDisplay.test()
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

                CollapsibleGroupBox {
                    Layout.fillWidth: true
                    title: "Pickers"
                    ColumnLayout{
                        RowLayout{
                            ColumnLayout {
                              anchors.centerIn: parent
                              RowLayout{
                                  anchors.centerIn: parent;
                                  id: pickerButtons
                                  Button{
                                      iconSource: "qrc:///module/iitd/icon/cursor.png"
                                      tooltip: "Entity Picker"
                                      checkable: true
                                      onClicked:{
                                          if (checked)
                                          {
                                              uncheckPickerButtons();
                                              checked = true;
                                              myMetaEditor.SetPickingType(3)
                                          }
                                          else myMetaEditor.SetPickingType(-1)
                                      }
                                  }
                                  Button{
                                      tooltip: "Node Picker"
                                      checkable: true
                                      iconSource: "qrc:///module/iitd/icon/cursor.png"
                                      onClicked:{
                                        if (checked)
                                        {
                                            uncheckPickerButtons();
                                            checked = true;
                                            myMetaEditor.SetPickingType(0);
                                        }
                                        else myMetaEditor.SetPickingType(-1);
                                      }
                                  }
                                  Button{
                                      tooltip: "Rubberband Element Picker"
                                      checkable: true
                                      iconSource: "qrc:///module/iitd/icon/cursor.png"
                                      onClicked:{
                                        if (checked)
                                        {
                                          uncheckPickerButtons();
                                          checked = true;
                                          myMetaEditor.SetPickingType(5);
                                        }
                                        else myMetaEditor.SetPickingType(-1);
                                      }
                                  }
                                  Button{
                                      tooltip: "Element Picker"
                                      checkable: true
                                      iconSource: "qrc:///module/iitd/icon/cursor.png"
                                      onClicked:{
                                        if (checked)
                                        {
                                          uncheckPickerButtons();
                                          checked = true;
                                          myMetaEditor.SetPickingType(2);
                                        }
                                        else myMetaEditor.SetPickingType(-1);
                                      }
                                  }
                                  Button{
                                  iconSource: "qrc:///module/iitd/icon/cursor.png"
                                      tooltip : "Landmark picker"
                                      checkable : true
                                      onClicked : {
                                          if (checked)
                                          {
                                              uncheckPickerButtons();
                                              checked = true;
                                              myMetaEditor.SetPickingType(7)
                                          }
                                          else myMetaEditor.SetPickingType(-1)
                                      }
                                  }
                            }
                        }
                    }
                }
            ModuleToolWindowButton 
            {
                id: compQualButton
                text:"\&Compute Quality"
                toolWindow: qualityColorationWindow
                sequence: "Ctrl+Q"

            }
/*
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
                                      checked: false
                                      exclusiveGroup: group
                                      onClicked:{
                                          //myMetaEditor.selectBoxWidget(false);
                                          myMetaEditor.test();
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
                            }
                        }
                    }
                }*/
            }
        }
    }


    // uncheck all the buttons in the pickerButtons panel
    function uncheckPickerButtons()
    {
        for (var i = 0; i < pickerButtons.children.length; i++)
        {
            pickerButtons.children[i].checked = false;
        }
    }

    QualityColorationWindow{
        id: qualityColorationWindow
    }
}
