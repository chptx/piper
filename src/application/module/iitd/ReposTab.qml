import QtQuick 2.0
import QtQuick.Layouts 1.0
import Qt.labs.settings 1.0
import QtQuick.Controls 1.2
import QtQuick.Dialogs 1.1
import piper.Webbed 1.0

ScrollView {
    id: myReposTab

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

                ListModel {
                    id: model1
                    ListElement {
                        contour: "Knee"
                    }
                    ListElement {
                        contour: "Hip"
                    }
                    ListElement {
                        contour: "Upper"
                    }
                    ListElement {
                        contour: "Elbow"
                    }
                    ListElement {
                        contour: "Shoulder"
                    }
                    ListElement {
                        contour: "Neck"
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
                        role: "repositioning"
                        title: "Repositioning"
                    }
                    model: model1
                    headerVisible:true
                    selectionMode:SelectionMode.SingleSelection
                    onClicked:processClickedItem(row+1)
                }
		
        GroupBox{
            title:"Type"
            ColumnLayout{
                RowLayout {
                    ExclusiveGroup { id: radioType }
                    RadioButton {id: clipFlex; text: "Flexion"; exclusiveGroup: radioType ; checked: true ;property int a: 0;
                        onClicked:{
                            myIitd.setClipSide(a);
                        }
                    }
                    RadioButton {id: clipAbd; text: "Abduction"; exclusiveGroup: radioType;property int a: 1;
                        onClicked:{
                            myIitd.setClipSide(a);
                        }
                    }
                    RadioButton {id: clipTwist; text: "Twisting"; exclusiveGroup: radioType;property int a: 2;
                        onClicked:{
                            myIitd.setClipSide(a);
                        }
                    }
                }
                RowLayout {
                    ExclusiveGroup { id: radioSides }
                    RadioButton {id: clipLeft; text: "Left"; exclusiveGroup: radioSides ; checked: true ;property int a: 0;
                        onClicked:{
                            myIitd.setClipSide(a);
                        }
                    }
                    RadioButton {id: clipRight; text: "Right"; exclusiveGroup: radioSides;property int a: 1;
                        onClicked:{
                            myIitd.setClipSide(a);
                        }
                    }
                }
                RowLayout{
                    Label{ text:"Angle"}
                    SpinBox { id: angle;
                        decimals: 2
                        minimumValue: -999
                        maximumValue: 999
                        stepSize: 1
                        value: 0
                        onValueChanged: {
                            //updateSofa()
                        }
                    }
                }
                RowLayout{
                    Button {
                        id: repos
                        text: "Apply"
                        tooltip: "Apply"
                        onClicked: {
							viewMod.checked = true;
                            myIitd.repositioning();
                        }
                    }
                }
            }
        }
        GroupBox{
            title:"Views"
            ColumnLayout{
                RowLayout {
                    ExclusiveGroup { id: radioView }
                    RadioButton {id: viewOrg; text: "Original Model"; exclusiveGroup: radioView ; checked: true ;property int a: 0;
                        onClicked:{
                            myIitd.setModifiedState(a);
                        }
                    }
                }
                RowLayout {
                    RadioButton {id: viewMod; text: "Modified Model"; exclusiveGroup: radioView;property int a: 1;
                        onClicked:{
                            myIitd.setModifiedState(a);
                        }
                    }
                }
                RowLayout{
                    Button {
                        id: reposApply
                        text: "Apply"
                        tooltip: "Apply"
                        onClicked: {
                            //myIitd.repositioning();
                        }
                    }
                }
            }
        }

        }
    }
  }
	
}
