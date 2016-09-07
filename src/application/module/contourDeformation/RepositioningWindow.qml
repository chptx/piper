import QtQuick 2.0
import QtQuick.Layouts 1.0
import Qt.labs.settings 1.0
import QtQuick.Controls 1.2
import QtQuick.Dialogs 1.1

import Piper 1.0

ModuleToolWindow {
    id: root
    title: "Repositioning"
    minimumHeight : 200
    minimumWidth : 250

    property bool contoursLoaded : false

            ColumnLayout {
                Layout.fillWidth: true
                Layout.alignment: Qt.AlignTop

                RowLayout{
                        GroupBox{
                            ColumnLayout{
                                RowLayout{
                                    CheckBox {
                                        id: showSkeleton
                                        text: qsTr("Create ContourCL")
                                        onClicked: {
                                             if(checked == true){
                                                 root.contoursLoaded = false
                                                 listView.enabled = true
                                                 listView.model = model1
                                                 showContours.enabled = true
                                                 myContourDeformation.ui_skeletonDisplay(1);

                                             }else{
                                                 myContourDeformation.ui_skeletonDisplay(0);
                                             }
                                         }
                                      }
                                }
                                RowLayout{
                                    CheckBox {
                                        id: generateFullBodyContours
                                        text: qsTr("Generate/Clear full-body contours")
                                        onClicked: {
                                             if(checked == true){
                                                     myContourDeformation.ui_contourDisplay(1);

                                             }else{
                                                    myContourDeformation.ui_contourDisplay(0);
                                             }
                                         }
                                      }
                                }
                                RowLayout{
//
                                    CheckBox {
                                        id: showContours
                                        //enabled : false
                                         text: qsTr("Show/Hide full-body contours")
                                         onClicked: {
                                             if(checked == true){

                                             }else{

                                             }
                                         }
                                      }
                                }

                            }
                        }

                        GroupBox{

                            title: "Load/Save Contours"

                            RowLayout {
                                id: buttonsColumn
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
                                        myContourDeformation.ui_openContour(openContourDialog.fileUrl);
                                        listView.enabled = true;
                                        listView.model = model2;
                                        root.contoursLoaded = true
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
                                        myContourDeformation.ui_saveContour(saveAsDialog.fileUrl)
                                    }
                                }
                            }

                        }

                        GroupBox{
                            ColumnLayout{
                                RowLayout{
                                    CheckBox {
                                         text: qsTr("Full Model")
                                         onClicked: {
                                             if(checked == true){
                                                myContourDeformation.displayModel(0);
                                             }else{
                                                 myContourDeformation.displayModel(1);
                                             }
                                         }
                                      }
                                }
                                RowLayout{
                                    Label{text:"Model Opacity"}
                                    SpinBox {
                                        id: fullModelOpacity;
                                        decimals: 2
                                        minimumValue: 0.00
                                        maximumValue: 1.00
                                        stepSize: 0.10
                                        value: 1.00
                                        onValueChanged: {
                                            myContourDeformation.setOpacity(fullModelOpacity.value);
                                        }
                                    }
                                }
                                RowLayout{
                                    Label{text:"Contour CL Opacity"}
                                    SpinBox {
                                        id: contourCLOpacity;
                                        decimals: 2
                                        minimumValue: 0.00
                                        maximumValue: 1.00
                                        stepSize: 0.10
                                        value: 1.00
                                        onValueChanged: {
// ***********Need to call the right function for the job here****************//
                                            //myContourDeformation.setOpacity(fullModelOpacity.value);
                                        }
                                    }
                                }

                           }
                        }
                    }



                    RowLayout{
                        id: myReposTabContent;
                        //enabled: false;
                        ListModel {
                            id: model1
                            ListElement {
                                contour: "Knee"
                            }
                            ListElement {
                                contour: "Ankle"
                            }
                            ListElement {
                                contour: "Hip"
                            }
                            ListElement {
                                contour: "Neck"
                            }
                           ListElement {
                                contour: "Elbow"
                            }
                           ListElement {
                                contour: "Wrist"
                            }
                        }
                        ListModel {
                            id: model2

                            ListElement {
                                contour: "Hip"
                            }

                        }
                        TableView  {
                            id : listView
                            Layout.minimumHeight: 100
                            Layout.fillHeight: true
                            Layout.fillWidth: true
                            enabled: false
                            clip: true
                            focus: false

                            function processClickedItem(index) {
                                if( root.contoursLoaded == true)
                                    index = 3
                                console.log(index);
                                myContourDeformation.ui_setReposFunc(index);
                                typeBox.enabled = true
                                if(index == 1){
                                    clipAbd.visible = false
                                    clipTwist.visible = false
                                    clipLatFlex.visible = false
                                    sides.visible = true

                                }
                                if(index == 2){
                                    clipAbd.visible = false
                                    clipTwist.visible = true
                                    clipLatFlex.visible = false
                                    sides.visible = true

                                }
                                if(index == 3){
                                    clipAbd.visible = true
                                    clipTwist.visible = true
                                    clipLatFlex.visible = false
                                    sides.visible = true

                                }
                                if(index == 4){
                                    clipAbd.visible = false
                                    clipTwist.visible = true
                                    clipLatFlex.visible = true
                                    sides.visible = false

                                }
                                if(index == 5){
                                    clipAbd.visible = false
                                    clipTwist.visible = true
                                    clipLatFlex.visible = false
                                    sides.visible = true

                                }
                                if(index == 6){
                                    clipAbd.visible = false
                                    clipTwist.visible = false
                                    clipLatFlex.visible = false
                                    sides.visible = true

                                }
                            }

                            TableViewColumn {
                                role: "repositioning"
                                title: "Repositioning"
                            }
                            model: model1
                            headerVisible:true
                            selectionMode:SelectionMode.SingleSelection
                            onClicked:{
                                processClickedItem(row+1)

                            }
                        }

                        GroupBox{
                            id:typeBox
                            title:"Type"
                            enabled:false
                            ColumnLayout{
                                RowLayout {
                                    ExclusiveGroup {
                                        id: radioType

                                    }
                                    RadioButton {id: clipFlex; text: "Flexion"; exclusiveGroup: radioType ; checked: true ;property int a: 0;
                                        onClicked:{
                                            myContourDeformation.ui_setReposType(a)
                                        }
                                    }
                                    RadioButton {id: clipAbd; text: "Abduction"; exclusiveGroup: radioType;property int a: 1;
                                        onClicked:{
                                            myContourDeformation.ui_setReposType(a)
                                        }
                                    }
                                    RadioButton {id: clipTwist; text: "Twisting"; exclusiveGroup: radioType;property int a: 2;
                                        onClicked:{
                                            myContourDeformation.ui_setReposType(a)
                                        }
                                    }
                                    RadioButton {id: clipLatFlex; text: "Lateral Flexion"; exclusiveGroup: radioType;property int a: 3;
                                        onClicked:{
                                            myContourDeformation.ui_setReposType(a)
                                        }
                                    }
                                }
                                RowLayout {
                                    id:sides
                                    ExclusiveGroup { id: radioSides }
                                    RadioButton {id: reposLeft; text: "Left"; exclusiveGroup: radioSides ; checked: true ;property int a: 0;
                                        onClicked:{
                                            myContourDeformation.ui_setReposSide(a);
                                        }
                                    }
                                    RadioButton {id: reposRight; text: "Right"; exclusiveGroup: radioSides;property int a: 1;
                                        onClicked:{
                                            myContourDeformation.ui_setReposSide(a);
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
                                            myContourDeformation.ui_setReposAngle(angle.value);
                                        }
                                    }
                                }
                                ColumnLayout{
                                    CheckBox{
                                        id: generateJointContours
                                        text: "Generate/Clear contours for joint"
                                        onCheckedStateChanged: {
                                            if(checked==true){

                                            }else{

                                            }
                                        }

                                    }
                                    Button {
                                        text: "Deform Contours"
                                        tooltip: "Deform Contours"
                                        onClicked: {
                                            //viewMod.checked = true;
                                            myContourDeformation.ui_deformContours();
                                            //modelViews.enabled = true;
                                            prePros.enabled = true;
                                            reposButton.enabled = true
                                        }
                                    }
                                    CheckBox{
                                        id: showRepositionedContours
                                        text: "Show/Hide repositioned contours"
                                        onCheckedStateChanged: {
                                            if(checked==true){

                                            }else{

                                            }
                                        }

                                    }
                                }
                                CheckBox {text: "Pre-processing"; checked: false;
                                    id:prePros
                                    enabled: false
                                    onClicked:
                                    {
                                        myContourDeformation.ui_setReposMap(checked)
                                    }
                                }
                                RowLayout{
                                    Button {
                                        id:reposButton
                                        enabled: false
                                        text: "Reposition"
                                        tooltip: "Reposition"
                                        onClicked: {
                                            //viewMod.checked = true;
                                            myContourDeformation.ui_perfomDelaunnay();
                                            //modelViews.enabled = true;
                                        }
                                    }
                                }
                            }
                        }/*
                        GroupBox{
                            id: modelViews
                            enabled: false
                            title:"Views"
                            ColumnLayout{
                                RowLayout {
                                    ExclusiveGroup { id: radioView }
                                    RadioButton {id: viewOrg; text: "Original Model"; exclusiveGroup: radioView ; checked: true ;property int a: 0;
                                        onClicked:{
                                            myContourDeformation.ui_setModifiedState(a);
                                        }
                                    }
                                }
                                RowLayout {
                                    RadioButton {id: viewMod; text: "Modified Model"; exclusiveGroup: radioView;property int a: 1;
                                        onClicked:{
                                            myContourDeformation.ui_setModifiedState(a);
                                        }
                                    }
                                }
                                RowLayout{
                                    Button {
                                        id: reposApply
                                        text: "Apply"
                                        tooltip: "Apply"
                                        onClicked: {
                                            myContourDeformation.ui_applyState();
                                            viewOrg.checked = true;
                                            modelViews.enabled = false;
                                        }
                                    }
                                }
                            }
                        }*/
                    }


            }
}
