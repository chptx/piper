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
                                                 showFullBodyContourSwitch.enabled = true
                                                 useTargets.enabled = true
                                                 myContourDeformation.ui_skeletonDisplay(1);

                                             }else{
                                                 myContourDeformation.ui_skeletonDisplay(0);
                                             }
                                         }
                                      }
                                }
                                RowLayout{
//                                    CheckBox {
//                                        id: generateFullBodyContours
//                                        text: qsTr("Generate/Clear full-body contours")
//                                        onClicked: {
//                                             if(checked == true){
//                                                     myContourDeformation.ui_contourDisplay(1);

//                                             }else{
//                                                    myContourDeformation.ui_contourDisplay(0);
//                                             }
//                                         }
//                                      }
                                    Button{
                                        id: generateFullBodyContours
                                        text: qsTr("Generate full-body contours")
                                        onClicked: {
                                             myContourDeformation.ui_contourDisplay(1);
//                                             if(checked == true){
//                                                     myContourDeformation.ui_contourDisplay(1);

//                                             }else{
//                                                    myContourDeformation.ui_contourDisplay(0);
//                                             }
                                         }
                                    }
                                }
                                RowLayout{
                                    id : showFullBodyContourSwitch
                                    enabled: false
                                    Switch{
                                        checked :false
                                        onCheckedChanged: {
                                            if(checked == true){

                                            }else{

                                            }
                                        }
                                    }
                                    Label {
                                        text : "Show full-body contours"
                                    }


//                                    CheckBox {
//                                        id: showContours
//                                        //enabled : false
//                                         text: qsTr("")
//                                         onClicked: {
//                                             if(checked == true){

//                                             }else{

//                                             }
//                                         }
//                                      }
                                }
                                RowLayout{
                                    id : useTargets
                                    enabled: false
                                    Switch{
                                        id: useTargetSwitch
                                        checked :false
                                        onCheckedChanged: {
                                            if(checked == true){
                                                targetComboBox.visible = true
                                                tableViewColumn.title = "Repositioning : Select Targets "
                                                listView.model = targetListModel
                                                targetListModel.clear()
                                            }else{
                                                listView.model = model1
                                                tableViewColumn.title = "Repositioning : Select Joint "
                                                targetComboBox.visible = false
                                                landmarkTargetParameters.visible = false
                                                landmarkTargetDisplay.visible = false
                                            }
                                        }
                                    }
                                    Label {
                                        text : "Use Tagets"
                                    }

                                }
                                RowLayout{
                                    id: targetComboBox
                                    visible: false
                                    Label{
                                        text : "Select type of target"
                                    }
                                    ComboBox{
                                        model: [ "" , "Landmark Target", "Frame to frame Target", "Fixed bone target", "", "" ,"" ]
                                        onCurrentIndexChanged:{
                                            listView.enabled = true
                                            if(currentText=="Landmark Target"){
                                                landmarkTargetParameters.visible = true
                                                landmarkTargetDisplay.visible = true
                                                targetListModel.clear()
                                                var vals =  contextMetaManager.getTargetList();
                                                var types =  contextMetaManager.getTargetTypeList();
                                                for(var i =0; i<vals.length; i++)
                                                {
                                                    if(types[i]!="Landmark")
                                                        continue
                                                    targetListModel.append({role: vals[i]});
                                                    listView.model = targetListModel
                                                }
                                            }else{
                                                landmarkTargetParameters.visible = false
                                                landmarkTargetDisplay.visible = false
                                            }

                                        }
                                    }
                                }

                            }
                        }

                        GroupBox{

                            title: "Load/Save Contours"

                            ColumnLayout {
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
                                            myContourDeformation.setCLOpacity(contourCLOpacity.value);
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
                        ListModel{
                            id:targetListModel
                        }
                        GroupBox{
                            anchors.top : parent.top
                            ColumnLayout{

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
                                        id : tableViewColumn
                                        role: "repositioning"
                                        title: "Select joint for Repositioning"
                                    }
                                    model: model1
                                    headerVisible:true
                                    selectionMode:SelectionMode.SingleSelection
                                    onClicked:{
                                        processClickedItem(row+1)

                                    }
                                }


                            GroupBox{
                                id: landmarkTargetDisplay
                                visible: false
                                ColumnLayout{
                                    RowLayout{
                                        Button{
                                            text:"Display all landmarks"
                                        }
                                        Button{
                                            text:"Display unmapped landmarks"
                                        }

                                    }
                                    Button{
                                        text:"Choose Body Region graphically for selected landmark"
                                    }
                                }
                            }
                      }
                  }



                        GroupBox{
                            id:typeBox
                            title:"Repositioning parameters"
                            enabled:false
                            property int joint

                            ColumnLayout{

                            RowLayout{
                                id:landmarkTargetParameters
                                visible: false
                                Label{
                                    text : "Select body region : "
                                }
                                ComboBox {
                                    id:brChoices
                                    model: [ "pelvis", "thorax", "neck", "upperarml", "forearml", "handl", "upperarmr", "forearmr", "handr", "thighl", "ankletocalfl", "footl", "thighr", "ankletocalfr", "footr", "pelvic_joint", "cervical_joint", "head", "shoulderl", "elbowl", "wristl", "shoulderr", "elbowr", "wristr", "hipl", "kneel", "anklel", "hipr", "kneer", "ankler" ]
                                    currentIndex: -1

                                    onCurrentIndexChanged:{
                                        if(listView.currentRow != -1 ){
                                            var landmarkTarget = targetListModel.get(listView.currentRow).role
                                            console.log(landmarkTarget+"\t"+currentText)
                                            myContourDeformation.ui_mapBRToTargetLandmark(targetListModel.get(listView.currentRow).role,currentText)
                                            var values = myContourDeformation.ui_getTargetLandmarkValues(targetListModel.get(listView.currentRow).role)
                                            console.log("Values fecthed : "+values[0]+","+values[1]+","+values[2]+","+values[3]+","+values[4])

                                            // setting default as flexion
                                            clipFlex.checked = true

                                            // For parent joints and angles
                                            var parentJoint  = values[0]
                                            var reposType = values[1]
                                            var side = values[2]
                                            var deformAngle = values[4]


                                            if(parentJoint == 1){
                                                clipAbd.visible = false
                                                clipTwist.visible = false
                                                clipLatFlex.visible = false
                                                sides.visible = true

                                            }
                                            if(parentJoint == 2){
                                                clipAbd.visible = false
                                                clipTwist.visible = true
                                                clipLatFlex.visible = false
                                                sides.visible = true

                                            }
                                            if(parentJoint == 3){
                                                clipAbd.visible = true
                                                clipTwist.visible = true
                                                clipLatFlex.visible = false
                                                sides.visible = true

                                            }
                                            if(parentJoint == 4){
                                                clipAbd.visible = false
                                                clipTwist.visible = true
                                                clipLatFlex.visible = true
                                                sides.visible = false

                                            }
                                            if(parentJoint == 5){
                                                clipAbd.visible = false
                                                clipTwist.visible = true
                                                clipLatFlex.visible = false
                                                sides.visible = true

                                            }
                                            if(parentJoint == 6){
                                                clipAbd.visible = false
                                                clipTwist.visible = false
                                                clipLatFlex.visible = false
                                                sides.visible = true

                                            }
                                            angle.value = deformAngle
                                            if(side==0)
                                                reposLeft.checked = true
                                            else
                                                reposRight.checked = true
                                            sides.enabled = false
                                            parentJointLabel.text = parentJoint
                                            parentJointLabel.visible = true
                                            myContourDeformation.ui_setReposFunc(parentJoint);
                                            myContourDeformation.ui_setReposType(reposType);
                                            myContourDeformation.ui_setReposSide(side);
                                            myContourDeformation.ui_setReposAngle(deformAngle);

                                            typeBox.joint = parentJoint
                                        }
                                        else{
//                                            messageDialog.visible = true
//                                            messageDialog.text = "Please select a landmark"
                                        }
                                    }

                                }
                                Label{
                                    id: parentJointLabel
                                    visible: false

                                    property string str: "Parent Joint : "

                                }
                            }



                                Label{
                                    text:"Select type :"
                                }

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
                                    Button{
                                        iconSource:  "qrc:///icon/information-icon.png"
                                        onClicked: {
                                              messageDialog.visible = true
                                              switch(typeBox.joint){
                                                case 1: messageDialog.text = "At the knee joint the angle between the "
                                                case 2: messageDialog.text = "At the ankle joint the angle between the tibia and the foot is limited to 40 to 120 degrees"
                                                case 3: messageDialog.text = "At the hip joint the angle between the "
                                                case 4: messageDialog.text = "At the neck the angle between the"
                                                case 5: messageDialog.text = "At the elbow joint the angle between the"
                                                case 6: messageDialog.text = "At the wrist joint the angle between the"
                                              }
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
                                    Row{
                                        Button {
                                            text: "Deform Contours"
                                            tooltip: "Deform Contours"
                                            onClicked: {
                                                if(useTargetSwitch.checked==false){
                                                     myContourDeformation.ui_deformContours();
                                                     prePros.enabled = true;
                                                     reposButton.enabled = true
                                                }else{
                                                    myContourDeformation.ui_deformContoursForLandmarkTarget(targetListModel.get(listView.currentRow).role)
                                                    listView.selection.clear()
                                                    listView.currentRow = -1
                                                }
                                            }
                                        }
                                        Button{
                                            iconSource:  "qrc:///icon/information-icon.png"
                                            onClicked: {
                                                  messageDialog.visible = true
                                                  messageDialog.text = ""
                                            }
                                        }
                                    }
                                    RowLayout{
                                        Switch{
                                            id: showRepositionedContourSwitch
                                            checked :false
                                            onCheckedChanged: {
                                                if(checked == true){


                                                }else{

                                                }
                                            }
                                        }
                                        Label {
                                            text : "Show repositioned contours"
                                        }

                                    }
//                                    CheckBox{
//                                        id: showRepositionedContours
//                                        text: "Show/Hide repositioned contours"
//                                        onCheckedStateChanged: {
//                                            if(checked==true){

//                                            }else{

//                                            }
//                                        }

//                                    }
                                }
                                RowLayout{
                                    CheckBox {text: "Pre-processing"; checked: false;
                                        id:prePros
                                        enabled: false
                                        onClicked:
                                        {
                                            myContourDeformation.ui_setReposMap(checked)
                                        }
                                    }
                                    Button{
                                        iconSource:  "qrc:///icon/information-icon.png"
                                        onClicked: {
                                              messageDialog.visible = true
                                              messageDialog.text = ""
                                        }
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
            MessageDialog {
                id: messageDialog
                visible: false
                title: "Alert"
                text: " text for message dialog "
                onAccepted: {
                }

            }
}
