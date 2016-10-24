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

    property  bool targetParametersGiven : false
    property string selectedCLElement : ""
    property bool graphicalSelection : false

    onSelectedCLElementChanged: {
        //console.log("onSelectedCLElementChanged part ! graphicalSelection = "+root.graphicalSelection)
        if(root.graphicalSelection==true){
            //console.log("Calling root.selectBRForLandmarkTargetGraphically()")
            root.selectBRForLandmarkTargetGraphically()

        }
    }

    BusyIndicator {
            id: busyIndicator
            anchors.centerIn: parent
            width: 100
            height: width
            running: false

   }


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


    property bool contoursLoaded : false

            ColumnLayout {
                Layout.fillWidth: true
                Layout.alignment: Qt.AlignTop

                RowLayout{
                        GroupBox{
                            id : groupBox
                            ColumnLayout{
                                RowLayout{
                                    CheckBox {
                                        id: showSkeleton
                                        text: qsTr("Create ContourCL")
                                        onClicked: {
                                             if(checked == true){
                                                 root.contoursLoaded = false
                                                 if(myContourDeformation.ui_skeletonDisplay(1))
                                                 {
                                                    listView.enabled = true
                                                    useTargets.enabled = true
                                                    fullModelOpacity.value = 0.2
                                                    typeBox.enabled = true
                                                    myContourDeformation.ui_setReposAngle(0.0);
                                                    angle.value = 0.0
                                                 }
                                             }else{
                                                 myContourDeformation.ui_skeletonDisplay(0);
                                                 fullModelOpacity.value = 1
                                                 typeBox.enabled = false
                                                 useTargets.enabled = false
                                                 root.targetParametersGiven = false
                                             }
                                         }
                                      }
                                }


                                RowLayout{
                                    id : useTargets
                                    enabled: false
                                    Switch{
                                        id: useTargetSwitch
                                        checked :false
                                        onCheckedChanged: {
                                            if(checked == true){
                                                chooseTargetType.visible = true
                                                tableViewColumn.title = "Repositioning : Select Targets "
                                                targetListModel.clear()
                                                listView.model = targetListModel
                                                typeBox.enabled = false
                                                targetListing.visible = true
                                                root.setReposJointLabel(0)
                                                root.setReposSideLabel(0)
                                                root.setReposTypeLabel(0)
                                                root.setReposAngleLabel(0)

                                            }else{
                                                listView.model = model1
                                                tableViewColumn.title = "Repositioning : Select Joint "
                                                chooseTargetType.visible = false
                                                targetComboBox.currentIndex = -1
                                                landmarkTargetParameters.visible = false
                                                landmarkTargetDisplay.visible = false
                                                typeBox.enabled = true
                                                targetListing.visible  = false
                                                root.setReposJointLabel(-1)
                                                root.setReposSideLabel(-1)
                                                root.setReposTypeLabel(-1)
                                                root.setReposAngleLabel(-999)
                                                reposButton.enabled = false
                                                deformContoursButton.enabled = true
                                                root.enableReposParameters(true)
                                                if(jointComboBox.model[0]=="Hip")
                                                    jointComboBox.model = [ "Knee" , "Ankle" , "Hip" , "Neck" , "Elbow" , "Wrist"  ]
                                            }
                                        }
                                    }
                                    Label {
                                        text : "Use Tagets"
                                    }
                                  }
                            }
                    }







                    Rectangle{
                        height:groupBox.height; width:175
                        color: "transparent"
                        GroupBox{
                             height:parent.height;
                            ColumnLayout{
                                 RowLayout{
                                    Label{text:"Model Opacity : "}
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
                                    Label{text:"Contour CL Opacity : "}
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

                    Rectangle{
                        height:groupBox.height; width: 75
                        color: "transparent"
                        GroupBox{
                            height:parent.height;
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
                                        // Hiding the white contours
                                        contextMetaManager.openContour(openContourDialog.fileUrl);
                                        for(var i=1; i<35; i++)
                                            contextMetaManager.contourBodyRegionDisplay(0,i - 1)
                                       // listView.enabled = true;
                                        //listView.model = model2;
                                        //jointComboBox.model = ["Hip"]
                                        messageDialog.text = "Contour File Loaded."
                                        messageDialog.visible= true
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
                    }

                }






                    RowLayout{
                        id: myReposTabContent;
                        //enabled: false;

                        GroupBox{
                            id: targetListing
                            visible: false
                            anchors.top : parent.top
                            ColumnLayout{

                                RowLayout{
                                    id: chooseTargetType
                                    visible: false
                                    Label{
                                        text : "Select type of target: "
                                    }
                                    ComboBox{
                                        id : targetComboBox
                                        model: [ "Select type" , "Landmark Target" ]
                                        onCurrentIndexChanged:{
                                            if(currentIndex == -1)
                                                root.targetParametersGiven = false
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
                                                // selecting flexion when landmark targets are selected
                                                myContourDeformation.ui_setReposFunc(1);


                                            }else{

                                                landmarkTargetParameters.visible = false
                                                landmarkTargetDisplay.visible = false
                                                listView.currentRow = -1
                                                listView.model = []
                                                root.targetParametersGiven = false
                                                bodyRegionLabel.text = " Select body region : "
                                                brChoices.visible = true
                                                root.graphicalSelection = false


                                            }

                                        }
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
                                    currentRow: -1

                                    headerVisible:true
                                    selectionMode:SelectionMode.SingleSelection

                                    onCurrentRowChanged: {
                                        if(currentRow!=-1)
                                            typeBox.enabled = true
                                        else
                                            typeBox.enabled = false
                                        if(root.graphicalSelection == true){
                                            bodyRegionLabel.text = "Select body region : "
                                            brChoices.visible = true
                                            root.graphicalSelection = false
                                        }
                                    }

                                    TableViewColumn {
                                        id : tableViewColumn
                                        role: "repositioning"
                                        title: "Select joint for Repositioning"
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
                                        onClicked:{
                                           if(listView.currentRow!=-1)
                                                    messageDialog.text = "Click on a ContourCl linear/spline element to choose the body region for the selected landmark"
                                           else
                                                    messageDialog.text = "Select a landmark to map it with a body region"
                                           messageDialog.visible = true
                                           root.graphicalSelection = true

                                        }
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
                                    id : bodyRegionLabel
                                    text : "Select body region : "
                                }
                                ComboBox {
                                    id:brChoices
                                    model: [ "pelvis", "thorax", "neck", "upperarml", "forearml", "handl", "upperarmr", "forearmr", "handr", "thighl", "ankletocalfl", "footl", "thighr", "ankletocalfr", "footr", "pelvic_joint", "cervical_joint", "head", "shoulderl", "elbowl", "wristl", "shoulderr", "elbowr", "wristr", "hipl", "kneel", "anklel", "hipr", "kneer", "ankler" ]

                                    onCurrentTextChanged: {
                                        if( currentText != "pelvis" ){
                                             root.mapLandmarkTargetToBR(currentText)
                                        }
                                        else if(currentIndex==-1){
                                            messageDialog.text = "Please select a landmark"
                                            messageDialog.visible = true
                                        }
                                    }
                                }
                            }



                            RowLayout{
                                    id:selectReposFunc
                                    Label{
                                        id: reposJointLabel
                                        text : "Select joint : "


                                    }
                                    ComboBox {
                                        id:jointComboBox
                                        model: [ "Knee" , "Ankle" , "Hip" , "Neck" , "Elbow" , "Wrist"  ]
                                        currentIndex: -1
                                        onCurrentIndexChanged: {
                                            selectReposSide.enabled = true
                                            myContourDeformation.ui_setReposFunc(currentIndex+1);
                                            angleInfoButton.joint = currentIndex+1;
                                            switch(currentText){
                                                case "Knee":
                                                    typeComboBox.model = [ "Flexion" ]
                                                    break;
                                                case "Ankle":
                                                    typeComboBox.model = [ "Flexion", "Twisting" ]
                                                    break;
                                                case "Hip":
                                                    typeComboBox.model = [ "Flexion", "Abduction","Twisting" ]
                                                    break;
                                                case "Neck":
                                                    typeComboBox.model = [ "Flexion", "Twisting", "Lateral Flexion" ]
                                                    selectReposSide.enabled = false
                                                    break;
                                                case "Elbow":
                                                    typeComboBox.model = [ "Flexion", "Twisting" ]
                                                    break;
                                                case "Wrist":
                                                    typeComboBox.model = [ "Flexion" ]
                                                    break;

                                            }

                                        }

                                    }
                            }

                            RowLayout{
                                    id:selectReposSide
                                    enabled: false
                                    Label{
                                        id: reposSideLabel
                                        text : "Select side  : "
                                    }
                                    ComboBox {
                                        id:sideComboBox
                                        model: [ "Left" , "Right"  ]
                                        currentIndex: -1
                                        onCurrentIndexChanged: {
                                            selectReposType.enabled = true
                                            angleInfoButton.side = currentIndex
                                            myContourDeformation.ui_setReposSide(currentIndex);

                                        }
                                    }
                            }


                            RowLayout{
                                    id:selectReposType
                                    enabled: false
                                    Label{
                                        id : reposTypeLabel
                                        text : "Select type : "
                                    }
                                    ComboBox {
                                        id:typeComboBox
                                        model: [ "Flexion" ]
                                        currentIndex: -1
                                        onCurrentIndexChanged: {
                                            angleInfoButton.type = currentIndex
                                            switch(currentText){
                                                case "Flexion":
                                                    myContourDeformation.ui_setReposType(0)
                                                    break;
                                                case "Abduction":
                                                    myContourDeformation.ui_setReposType(1)
                                                    break;
                                                case "Twisting":
                                                    myContourDeformation.ui_setReposType(2)
                                                    break;
                                                case "Lateral Flexion":
                                                    myContourDeformation.ui_setReposType(3)
                                                    break;
                                            }
                                        }

                                    }
                            }

                            RowLayout{
                                    Label{ id: angleLabel ; text:"Angle :       "}

                                    SpinBox {
                                        id: angle;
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
                                        id : angleInfoButton
                                        iconSource:  "qrc:///icon/information-icon.png"
                                        property int joint
                                        property int side
                                        property int type
                                        property double angleComputed
                                        property double deformAngle
                                        property double min_angle
                                        property double max_angle
                                        onClicked: {
                                            root.generateTextForAngleInfo(joint,type,side,angleComputed,deformAngle,min_angle,max_angle)
                                            messageDialog.visible = true
                                        }
                                    }
                                }

                                ColumnLayout{
                                    Connections
                                    {
                                       target:   contextVtkDisplay
                                       onActorSelectDeselect :
                                       {
                                           var str  = contextVtkDisplay.getSelectedActorNameAsQString()
                                           str = str .split("_")
                                           str  = str[0]
                                           console.log("Selected bodyregion : "+str )
                                           if(root.graphicalSelection == true && str != ""){
                                               if(str == "cervical")
                                                   str = "cervical_joint"
                                               root.selectedCLElement = str
                                           }


                                       }
                                    }

                                    Button{
                                        id: generateFullBodyContours
                                        text: qsTr("Generate contours")
                                        onClicked: {
                                            setBusyIndicator(true)
                                            console.log("jointComboBox.currentIndex = "+jointComboBox.currentIndex)
                                            console.log("typeComboBox.currentIndex = "+typeComboBox.currentIndex)
                                            console.log("sideComboBox.currentIndex = "+sideComboBox.currentIndex)
                                            myContourDeformation.ui_contourDisplay(1);
                                            if(useTargetSwitch.checked == false){
                                                    deformContoursButton.enabled = true
                                            }else if(root.targetParametersGiven == true){
                                                    deformContoursButton.enabled = true
                                            }
                                           setBusyIndicator(false)
                                         }
                                    }


                                    Row{
                                        Button {
                                            id : deformContoursButton
                                            text: "Deform Contours"
                                            tooltip: "Deform Contours"
                                            enabled: false
                                            onClicked: {
                                                myContourDeformation.ui_deformContours()
//                                                if(useTargetSwitch.checked==false){
//                                                     myContourDeformation.ui_deformContours()

//                                                }else{
//                                                    myContourDeformation.ui_deformContoursForLandmarkTarget(targetListModel.get(listView.currentRow).role)

//                                                }
                                                prePros.enabled = true
                                                reposButton.enabled = true
                                                deformContoursButton.enabled = false
                                                root.enableReposParameters(false)
                                            }
                                        }
                                        Button{
                                            iconSource:  "qrc:///icon/information-icon.png"
                                            onClicked: {
                                                  messageDialog.text = " Deform the contours for the seleted joint\n Generate the contours before repositioning  "
                                                  messageDialog.visible = true


                                            }
                                        }
                                    }
                                 }
                                RowLayout{
                                    CheckBox {text: "Perform Pre-processing"; checked: false;
                                        id:prePros
                                        enabled: false
                                        onCheckedChanged:
                                        {
                                            myContourDeformation.ui_setReposMap(checked)
                                            console.log("pre process check: "+ checked)
                                        }
                                    }
                                    Button{
                                        iconSource:  "qrc:///icon/information-icon.png"
                                        onClicked: {
                                              messageDialog.text = " Perform pre-processing\nIf pre-processed information is already present, then unchecking this option speeds up repositioning. "
                                              messageDialog.visible = true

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

                                            myContourDeformation.ui_perfomDelaunnay();
                                            listView.selection.clear()
                                            listView.currentRow = -1
                                            reposButton.enabled = false
                                            root.enableReposParameters(true)


                                        }
                                    }
                                }
                            }
                        }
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

            function generateTextForAngleInfo(joint,type,side,angleComputed,deformAngle,min_angle,max_angle){
                    switch(joint){
                        //Knee
                        case 1:
                            if(side){
                                min_angle =120
                                max_angle =180
                            }else{
                                min_angle =100
                                max_angle =180
                            }
                            messageDialog.text =  "\nAt the knee joint the angle between the parent_entity and child_entity is limited to "+min_angle+" - "+max_angle+" degrees"
                            if(useTargetSwitch.checked==true)
                                    messageDialog.text += "\nAngle computed =  "+angleComputed
//                            if(angleComputed<min_angle || angleComputed>max_angle)
//                                    messageDialog.text += "\n Angle is beyond the permisible limit\n Angle is limited to = "+deformAngle
                            break

                        //Ankle
                        case 2:
                            if(side){
                               min_angle =81
                               max_angle =126
                            }else{
                               min_angle =81
                               max_angle =126
                            }
                            messageDialog.text = "\nAt the ankle joint the angle between the tibia and the foot is limited to "+min_angle+" - "+max_angle+" degrees"
                            if(useTargetSwitch.checked==true)
                                messageDialog.text += "\nAngle computed =  "+angleComputed
//                            if(angleComputed<min_angle || angleComputed>max_angle)
//                                messageDialog.text += "\n Angle is beyond the permisible limit\n Angle is limited to = "+deformAngle
                               break

                        // Hip
                        case 3:
                                if(side){
                                   min_angle =100
                                   max_angle =180
                                }else{
                                   min_angle =100
                                   max_angle =180
                                }
                            messageDialog.text =  "\nAt the hip joint the angle between the parent_entity and child_entity is limited to "+min_angle+" - "+max_angle+" degrees"
                            if(useTargetSwitch.checked==true)
                                messageDialog.text += "\nAngle computed =  "+angleComputed
//                            if(angle<min_angle || angle>max_angle)
//                                messageDialog.text += "\n Angle is beyond the permisible limit\n Angle is limited to = "+deformAngle
                            break

                        // Neck
                        case 4:
                                if(side){
                                   min_angle = -30
                                   max_angle = 30
                                }else{
                                   min_angle =-30
                                   max_angle =30
                                }
                           messageDialog.text =  "\nAt the neck the angle between the parent_entity and child_entity is limited to "+min_angle+" - "+max_angle+" degrees"
                           if(useTargetSwitch.checked==true)
                                messageDialog.text += "\nAngle computed =  "+angleComputed
//                           if(angle<min_angle || angle>max_angle)
//                                messageDialog.text += "\n Angle is beyond the permisible limit\n Angle is limited to = "+deformAngle
                            break

                        // Elbow
                        case 5:
                               if(side){
                                  min_angle =85
                                  max_angle =160
                               }else{
                                  min_angle =85
                                  max_angle =150
                               }
                           messageDialog.text =  "\nAt the elbow joint the angle between the parent_entity and child_entity is limited to "+min_angle+" - "+max_angle+" degrees"
                            if(useTargetSwitch.checked==true)
                                messageDialog.text += "\nAngle computed =  "+angleComputed
//                           if(angle<min_angle || angle>max_angle)
//                                messageDialog.text += "\n Angle is beyond the permisible limit\n Angle is limited to = "+deformAngle
                            break

                        // Wrist
                        case 6:
                               if(side){
                                  min_angle =-20
                                  max_angle =20
                               }else{
                                  min_angle =-20
                                  max_angle =20
                               }
                            messageDialog.text =  "\nAt the wrist joint the angle between the parent_entity and child_entity is limited to "+min_angle+" - "+max_angle+" degrees"
                            if(useTargetSwitch.checked==true)
                                messageDialog.text += "\nAngle computed =  "+angleComputed
//                            if(angle<min_angle || angle>max_angle)
//                                messageDialog.text += "\n Angle is beyond the permisible limit\n Angle is limited to = "+deformAngle
                            break

                  }
            }

            function setReposJointLabel(jointNo){
                if(jointNo==-1){
                    reposJointLabel.font.bold = false
                    jointComboBox.visible = true
                    reposJointLabel.text = "Select Joint :"
                    return
                }else{
                    jointComboBox.visible = false
                    reposJointLabel.font.bold = true
                    var str = "Joint : "
                    switch(jointNo){
                        case 0:
                            reposJointLabel.text = str
                            break
                        case 1:
                            reposJointLabel.text = str+"Knee"
                            break

                        case 2:
                            reposJointLabel.text = str+"Ankle"
                            break

                        case 3:
                            reposJointLabel.text = str+"Hip"
                            break

                        case 4:
                            reposJointLabel.text = str+"Neck"
                            break

                        case 5:
                            reposJointLabel.text = str+"Elbow"
                            break

                        case 6:
                            reposJointLabel.text = str+"Wrist"
                            break

                    }
                }

            }

            function setReposTypeLabel(type){
                    if(type==-1){
                        reposTypeLabel.font.bold = false
                        typeComboBox.visible = true
                        reposTypeLabel.text = "Select Type  :"
                        return
                    }else{
                        typeComboBox.visible = false
                        reposTypeLabel.font.bold = true
                        var str = "Type : "
                        switch(type){
                            case 0:
                                reposTypeLabel.text = str
                                break
                            case 1:
                                reposTypeLabel.text = str+"Flexion"
                                break

                            case 2:
                                reposTypeLabel.text = str+"Abduction"
                                break

                            case 3:
                                reposTypeLabel.text = str+"Twisting"
                                break

                            case 4:
                                reposTypeLabel.text = str+"Lateral Flexion"
                                break


                        }
                    }

            }

            function setReposSideLabel(side){
                if(side==-1){
                    reposSideLabel.font.bold = false
                    sideComboBox.visible = true
                    reposSideLabel.text = "Select Side :"
                    return
                }else{
                    reposSideLabel.font.bold = true
                    sideComboBox.visible = false
                    var str = "Side : "
                    switch(side){
                        case 0:
                            reposSideLabel.text = str
                            break
                        case 1:
                            reposSideLabel.text = str+"Left"
                            break
                        case 2:
                            reposSideLabel.text = str+"Right"
                            break

                    }
                }
            }

            function setReposAngleLabel(angleValue){
                if(angleValue==-999){
                    angleLabel.font.bold = false
                    angle.visible = true
                    angleLabel.text = "Angle :"
                    return
                }else{
                    angleLabel.font.bold = true
                    angle.visible = false
                    if(angleValue==0)
                        angleLabel.text = "Angle : "
                    else
                        angleLabel.text = "Angle : "+angleValue
                }
            }

            function enableReposParameters(flag){
                jointComboBox.enabled = flag
                sideComboBox.enabled =flag
                typeComboBox.enabled = flag
                angle.enabled = flag
            }

            function selectBRForLandmarkTargetGraphically(){
                console.log("selectBRForLandmarkTargetGraphically called for "+root.selectedCLElement)
                var list = [ "pelvis", "thorax", "neck", "upperarml", "forearml", "handl", "upperarmr", "forearmr", "handr", "thighl", "ankletocalfl", "footl", "thighr", "ankletocalfr", "footr", "pelvic_joint", "cervical_joint", "head", "shoulderl", "elbowl", "wristl", "shoulderr", "elbowr", "wristr", "hipl", "kneel", "anklel", "hipr", "kneer", "ankler" ]
                for(var i=0; i< list.length; i++){
                    if(list[i] === root.selectedCLElement){
                        root.mapLandmarkTargetToBR(root.selectedCLElement)
                        bodyRegionLabel.text = "Body region = "+root.selectedCLElement
                        brChoices.visible = false
                        root.graphicalSelection = false
                        break
                    }
                }

            }

            function mapLandmarkTargetToBR(bodyRegion){
                console.log("mapLandmarkTargetToBR called for "+bodyRegion)
                if( bodyRegion != "pelvis" ){
                    console.log("Mapping "+targetListModel.get(listView.currentRow).role+" to "+root.selectedCLElement)
                    var landmarkTarget = targetListModel.get(listView.currentRow).role
                    var selectedBR = bodyRegion
                    myContourDeformation.ui_mapBRToTargetLandmark(landmarkTarget,selectedBR)
                    var values = myContourDeformation.ui_getTargetLandmarkValues(landmarkTarget)
                    console.log("Values fecthed : "+values[0]+","+values[1]+","+values[2]+","+values[3]+","+values[4])

                    // For parent joints and angles
                    var parentJoint  = values[0]
                    var reposType = 0//values[1]
                    var side = values[2]
                    var angleComputed = values[3]
                    var deformAngle = values[4]


                    angle.value = deformAngle


                    myContourDeformation.ui_setReposFunc(parentJoint)
                    root.setReposJointLabel(parentJoint)
                    angleInfoButton.joint = parentJoint

                    myContourDeformation.ui_setReposType(reposType)
                    root.setReposTypeLabel(reposType+1)
                    angleInfoButton.type = reposType

                    myContourDeformation.ui_setReposSide(side);
                    root.setReposSideLabel(side+1)
                    angleInfoButton.side = side

                    angleInfoButton.angleComputed = angleComputed

                    myContourDeformation.ui_setReposAngle(deformAngle);
                    root.setReposAngleLabel(deformAngle)
                    angleInfoButton.deformAngle = deformAngle
                    root.targetParametersGiven = true

                }
            }

            function setBusyIndicator(value){
                busyIndicator.running = value
            }

}


