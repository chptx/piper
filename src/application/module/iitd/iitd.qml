import QtQuick 2.0
import QtQuick.Layouts 1.0
import Qt.labs.settings 1.0
import QtQuick.Controls 1.2
import QtQuick.Dialogs 1.1

import piper.iitd 1.0






import QtQuick 2.0
import QtQuick.Layouts 1.0
import Qt.labs.settings 1.0
import QtQuick.Controls 1.2

import SofaBasics 1.0
import SofaTools 1.0
import SofaWidgets 1.0
import Scene 1.0

Item {

    id: iitdModule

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
               //     anchors.margins: UI.margin
                //    tabPosition: UI.tabPosition
                    Layout.fillWidth: true
                    Layout.minimumHeight: 250
                    Layout.preferredHeight: 250
                    Tab {
                        title: "Display Options"
                        Layout.fillWidth: true
                        //  anchors.fill: parent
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
                    Tab {
                        title: "Repositioning"
                        Layout.fillWidth: true
                        ReposTab {
                            id: myReposTab
                        }
                    }
                    Tab {
                        title: "Personalization"
                        Layout.fillWidth: true
                        PersonalizeTab {
                            id: myPersonalizeTab
                        }
                    }
                }
            }
            Rectangle {
                Iitd {
                    id: myIitd
                }
            }
        }

        Rectangle {
            clip: true
            color: "lightgrey"
            Layout.minimumWidth: 300
            Layout.fillHeight: true
            ColumnLayout {
                width: parent.width

                CollapsibleGroupBox {
                    Layout.fillWidth: true
                    title: "Plotting Tools"
                    ColumnLayout {
                        width: parent.width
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
                                clipZX.checked = true;
                                myIitd.setClipAxis(3);
                                myIitd.setTool(a);
                            }
                        }
                    }
                }

                CollapsibleGroupBox {
                    Layout.fillWidth: true
                    title: "Slice / Section View"
                    ColumnLayout {
                        width: parent.width
                        GroupBox{
                            title: "Axes"
                            RowLayout {
                                ExclusiveGroup { id: radioAxes }
                                RadioButton {id: clipXY; text: "XY"; exclusiveGroup: radioAxes ;property int a: 1;
                                    onClicked:{
                                        myIitd.setClipAxis(a);
                                    }
                                }
                                RadioButton {id: clipYZ; text: "YZ"; exclusiveGroup: radioAxes;property int a: 2;
                                    onClicked:{
                                        myIitd.setClipAxis(a);
                                    }
                                }
                                RadioButton {id: clipZX; text: "ZX"; exclusiveGroup: radioAxes; checked: true ;property int a: 3;
                                    onClicked:{
                                        myIitd.setClipAxis(a);
                                    }
                                }
                            }
                        }

                        GroupBox{
                            title: "Sides"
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
                                id: slicePlane
                                text: "Slice"
                                tooltip: "Slice"
                                onClicked: {
                                    myIitd.slicePlane();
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
                        }
                    }
                }
            }
        }
    }
}
