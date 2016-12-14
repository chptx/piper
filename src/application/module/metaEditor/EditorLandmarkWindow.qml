import QtQuick 2.0
import QtQuick.Layouts 1.0
import Qt.labs.settings 1.0
import QtQuick.Controls 1.4
import QtQuick.Dialogs 1.2

import Piper 1.0

ModuleToolWindow
{
    id:mainWindow
    title: "Landmark Editor"

    minimumHeight : 350
    minimumWidth : 260
    //Component.onCompleted: setCurrentWindowSizeFixed()
    property int nb: 0;

    property var landmarkList: []
    property string lmrkType : ""

    property string create : ""

    onCreateChanged: {
        if(create!=""){
            landmarkName.text = create
            var type = contextMetaManager.getTypeOfLandmark(create)
            if(type == "POINT"){
                landmarkType.model = [ "point","sphere", "barycentre" ]
            }else if(type == "BARYCENTER" ){
                landmarkType.model = [ "barycentre","point","sphere"  ]
            }else if(type == "SPHERE"){
                landmarkType.model = [ "sphere","point", "barycentre" ]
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

    GroupBox{
        title: ""
    GridLayout
    {
        width: parent.width
        Layout.fillHeight: true
        //anchors.centerIn: parent
        anchors.leftMargin: 5

                    TextField
                    {
                        id:landmarkName;
                        placeholderText: qsTr("Enter Landmark Name")
                        Layout.row: 0
                        Layout.column : 0

                        onTextChanged: {
                            if(landmarkList.length === 0)
                                landmarkList = contextMetaManager.getLandmarkList()
                            else{
                                var found = false
                                for(var landmark in landmarkList)
                                    if(text === landmark){
                                        found = true
                                        break
                                    }
                                if(found){
                                    addPointSet.enabled = false
                                    updateLandmark.enabled = true
                                }
                                else{
                                    updateLandmark.enabled = false
                                    addPointSet.enabled = true
                                 }
                            }
                        }

                    }

//                    ColumnLayout {
//                        Layout.row: 0
//                        Layout.column : 0
//                        RowLayout{
//                            Label
//                            {
//                                text: "Select Database : "

//                            }
//                            ComboBox {
//                                width: parent.width
//                                model: [  "None","Anatomy DB", "Ansur"]
//                                onCurrentTextChanged:  {
//                                    switch(currentText){
//                                        case "Anatomy DB":
//                                            dbDescription.message = "Use Anatomy DB for seraching a name for a new landmark";
//                                            landmarkBrowser.database = "AnatomyDB"
//                                            landmarkBrowser.treeViewTitle = "Anatomy DB Landmarks"
//                                            landmarkDescription.visible = true
//                                            landmarkBrowser.treeView.visible = false
//                                            break;

//                                        case "Ansur":
//                                            dbDescription.message = "Use Ansur DB for seraching a name for a new landmark";
//                                            landmarkBrowser.database = "Ansur"
//                                            landmarkDescription.visible = true
//                                            landmarkBrowser.treeViewTitle = "Ansur DB Landmarks"
//                                             landmarkBrowser.treeView.visible = false
//                                            break;

//                                       case "None":
//                                            dbDescription.message = "Disable searching";
//                                            landmarkBrowser.database = "none"
//                                            landmarkDescription.visible = false
//                                            landmarkBrowser.treeView.visible = false
//                                            break;

//                                    }
//                                }
//                            }

//                            Button{
//                                id:dbDescription
//                                property string message: ""
//                                iconSource:  "qrc:///icon/information-icon.png"
//                                onClicked: {
//                                     messageDialog.text =  dbDescription.message
//                                     messageDialog.visible = true
//                                }
//                            }

//                        }
//                    }


//        ColumnLayout{
//            Layout.row: 1
//            Layout.column : 0
//            RowLayout{

//                visible:true
//                property bool isInited: false

//                LandmarkTreeBrowser
//                {


//                    id: landmarkBrowser
//                    visualizeSelected : true


//                    function checkIfPresentInHBM(landmark)
//                    {
//                        var vals = contextMetaManager.getLandmarkList();
//                        for(var i =0; i<vals.length; i++)
//                            if(landmark === vals[i])
//                                return true;
//                        return false;
//                    }

//                 }

//                function initialize() {
//                    if (!isInited)
//                    {
//                        landmarkBrowser.treeModel.updateEntityList();
//                        //landmarkBrowser.treeView.selection.selectAll();
//                        isInited = true
//                    }
//                }

//                Connections {
//                    target: context
//                    onVisDataLoaded: {
//                        landmarkBrowser.treeModel.updateEntityList();
//                        //landmarkBrowser.treeView.selection.selectAll();
//                    }
//                }

//                Button{
//                    id:landmarkDescription
//                    iconSource:  "qrc:///icon/information-icon.png"
//                    onClicked: {
//                        if(landmarkBrowser.searchText === "")
//                            messageDialog.text = "Please select a landmark"
//                        if( landmarkBrowser.searchText !== ""){
//                                var found = false
//                                for(var i=0; i<landmarkBrowser.anatomyDBLandmarks.length; i++)
//                                    if(landmarkBrowser.searchText === landmarkBrowser.anatomyDBLandmarks[i])
//                                        found = true
//                                if(found==true)
//                                    messageDialog.text = contextMetaManager.getAnatomyDBDescription(landmarkBrowser.searchText)
//                         }
//                         messageDialog.visible = true
//                    }
//                }
//            }
//        }


        ColumnLayout{
//            z:-1
//            Layout.row: 2
//            Layout.column : 0
            Layout.row: 1
            Layout.column : 0

            RowLayout {

                Label
                {
                    text: "Select Type : "
                }
                ComboBox {
                    id: landmarkType
                    width: parent.width
                    model: [ "sphere", "barycentre", "point"]
                    currentIndex: -1
                    onCurrentIndexChanged: {
                        switch(currentIndex){
                            case 0:
                                mainWindow.lmrkType = currentText
                                typeDescription.message = "A sphere type landmark ";
                                //pickers.visible = true
                                centroidOfSectionParameters.visible = false
                                landmarkTypeHint.text = "Select atleast 5 nodes."
                                break;

                            case 1:
                                mainWindow.lmrkType = currentText
                                typeDescription.message = "A bary centre type landmark ";
                                //pickers.visible = true
                                centroidOfSectionParameters.visible = false
                                landmarkTypeHint.text = "Select atleast 1 node."
                                break;

                            case 2:
                                mainWindow.lmrkType = currentText
                                typeDescription.message = "A point type landmark ";
                                //pickers.visible = true
                                centroidOfSectionParameters.visible = false
                                landmarkTypeHint.text = "Select only 1 node."
                                break;

                            case 3:
                                mainWindow.lmrkType = currentText
                                typeDescription.message = "A centroid of points type landmark ";
                                //pickers.visible = true
                                centroidOfSectionParameters.visible = false
                                break;

                            case 4:
                                mainWindow.lmrkType = currentText
                                typeDescription.message = "A Centroid of section";
                                //pickers.visible = false
                                centroidOfSectionParameters.visible = true
                                break;


                        }
                    }
                }

                Button{
                    visible: false
                    id:typeDescription
                    property string message: ""
                    iconSource:  "qrc:///icon/information-icon.png"
                    onClicked: {
                         messageDialog.text =  typeDescription.message
                         messageDialog.visible = true
                    }
                }

            }
            RowLayout{
                Label{
                    id: landmarkTypeHint;
                    text: "Load Target File"
                    font.pixelSize: 10
                    color: "red"
                }
            }
        }

            ColumnLayout{
//                Layout.row: 3
//                Layout.column : 0
                Layout.row: 2
                Layout.column : 0

                ExclusiveGroup{
                    id : group
                }

                Column{

                    visible: false

                        Row{

                            Label{
                                text: "Single node picker : "
                            }

                            Button{
                                Layout.alignment: Qt.AlignVCenter | Qt.AlignHCenter
                                Layout.row: 1
                                Layout.column : 2
                                tooltip: "Node Picker"
                                checkable: true
                                exclusiveGroup: group
                                iconSource: "qrc:///icon/picker-node.png"
                                onClicked:
                                {
                                    if (checked)
                                        hintLabel.text = contextVtkDisplay.SetPickingType(0);
                                    else
                                        hintLabel.text = contextVtkDisplay.SetPickingType(-1);
                                }
                            }
                        }

                        Row{

                            Label{
                                text: "Box node picker : "
                            }

                            Button
                            {
                                Layout.alignment: Qt.AlignVCenter | Qt.AlignHCenter
                                Layout.row: 3
                                Layout.column : 2
                                tooltip: "Box Node Picker"
                                checkable: true
                                exclusiveGroup: group
                                iconSource: "qrc:///icon/box-node.png"
                                onClicked:
                                {
                                    if (checked)
                                        hintLabel.text = contextVtkDisplay.SetPickingType(7);
                                     else
                                        hintLabel.text = contextVtkDisplay.SetPickingType(-1);
                                }
                            }
                        }


                }

                Label{
                    id:hintLabel
                    visible:false
                }


                ColumnLayout{
                    id: entityByElements
                    GroupBox{
                        title: "Pickers"
                        GridLayout
                        {
                            id: pickerButtons
                            Label
                            {
                                Layout.alignment: Qt.AlignVCenter | Qt.AlignHCenter
                                text: "Node"
                                Layout.row: 0
                                Layout.column: 1

                            }
                            Label
                            {
                                Layout.alignment: Qt.AlignVCenter | Qt.AlignHCenter
                                text: "Single Pick"
                                Layout.row: 1
                                Layout.column: 0
                            }
                            Label
                            {
                                Layout.alignment: Qt.AlignVCenter | Qt.AlignHCenter
                                text: "Rubber Band"
                                Layout.row: 2
                                Layout.column: 0
                            }
                            Label
                            {
                                Layout.alignment: Qt.AlignVCenter | Qt.AlignHCenter
                                text: "Box"
                                Layout.row: 3
                                Layout.column: 0
                            }
                            Button
                            {
                                Layout.alignment: Qt.AlignVCenter | Qt.AlignHCenter
                                Layout.row: 1
                                Layout.column : 1
                                tooltip: "Node Picker"
                                checkable: true
                                iconSource: "qrc:///icon/picker-node.png"
                                onClicked:
                                {
                                    if (checked)
                                    {
                                        pickerButtons.uncheckPickerButtons();
                                        checked = true;
                                        hintLabel.text = contextVtkDisplay.SetPickingType(0);
                                    }
                                    else hintLabel.text = contextVtkDisplay.SetPickingType(-1);
                                }
                            }
                            Button
                            {
                                Layout.alignment: Qt.AlignVCenter | Qt.AlignHCenter
                                Layout.row: 3
                                Layout.column : 1
                                tooltip: "Box Node Picker"
                                checkable: true
                                iconSource: "qrc:///icon/box-node.png"
                                onClicked:
                                {
                                    if (checked)
                                    {
                                        pickerButtons.uncheckPickerButtons();
                                        checked = true;
                                        hintLabel.text = contextVtkDisplay.SetPickingType(7);
                                    }
                                    else hintLabel.text = contextVtkDisplay.SetPickingType(-1);
                                }
                            }
                            // uncheck all the buttons in the pickerButtons panel
                            function uncheckPickerButtons()
                            {
                                for (var i = 0; i < pickerButtons.children.length; i++)
                                {
                                    if (pickerButtons.children[i].checkable)
                                        pickerButtons.children[i].checked = false;
                                }
                            }
                        }
                    }
                 }

                GroupBox{
                    id: centroidOfSectionParameters
                    visible: false
                    title: "Give parameters for landmark creation "
                    ColumnLayout{

                            GroupBox{
                                title: "Step 1 : Entity Selection"
                                ColumnLayout{
                                    RowLayout{
                                        Label{
                                            text : "Select entity : "
                                        }
                                        RowLayout {
                                               ExclusiveGroup { id: entitySelection }
                                               RadioButton {
                                                   text: "from the list"
                                                   exclusiveGroup: entitySelection
                                                   onClicked: {
                                                        entityPickerButton.visible = false
                                                        entityList.visible = true
                                                   }
                                               }
                                               RadioButton {
                                                   text: "interactively"
                                                   checked: true
                                                   exclusiveGroup: entitySelection
                                                   onClicked: {
                                                        entityPickerButton.visible = true
                                                        entityList.visible = false
                                                   }
                                               }
                                           }
                                        Button
                                        {
                                            id: entityPickerButton
                                            visible : true
                                            Layout.alignment: Qt.AlignVCenter | Qt.AlignHCenter
                                            Layout.row: 1
                                            Layout.column: 1
                                            iconSource: "qrc:///icon/picker-entity.png"
                                            tooltip: "Entity Picker"
                                            checkable: true
                                            onClicked:
                                            {
                                                if (checked)
                                                {
                                                    pickerButtons.uncheckPickerButtons();
                                                    checked = true;
                                                    hintLabel.text = contextVtkDisplay.SetPickingType(3)
                                                }
                                                else hintLabel.text = contextVtkDisplay.SetPickingType(-1);
                                            }
                                        }
                                    }
                                    //
                                    ColumnLayout{
                                        visible: false
                                        id:entityList
                                        property bool isInited: false
                                        EntityTreeBrowser
                                        {
                                            anchors.fill: parent
                                            id: landmarkBrowser1
                                            visualizeSelected : true
                                            selectMode : SelectionMode.SingleSelection
                                        }

                                        function initialize() {
                                            if (!isInited)
                                            {
                                                landmarkBrowser1.treeModel.updateEntityList();
                                                landmarkBrowser1.treeView.selection.selectAll();
                                                isInited = true
                                            }
                                        }

                                        Connections {
                                            target: context
                                            onVisDataLoaded: {
                                                landmarkBrowser1.treeModel.updateEntityList();
                                                landmarkBrowser1.treeView.selection.selectAll();
                                            }
                                        }
                                    }
                                }
                           }
                           GroupBox{
                               title: "Step 2 : Origin selection "
                               RowLayout{
                                   Label{
                                       text : "Select a node : "
                                   }
                                   Button
                                   {
                                       Layout.alignment: Qt.AlignVCenter | Qt.AlignHCenter
                                       Layout.row: 1
                                       Layout.column : 2
                                       tooltip: "Node Picker"
                                       checkable: true
                                       iconSource: "qrc:///icon/picker-node.png"
                                       onClicked:
                                       {
                                           if (checked)
                                           {
                                               pickerButtons.uncheckPickerButtons();
                                               checked = true;
                                               hintLabel.text = contextVtkDisplay.SetPickingType(0);
                                           }
                                           else hintLabel.text = contextVtkDisplay.SetPickingType(-1);
                                       }
                                   }
                               }
                           }
                           GroupBox{
                               title : "Step 3 : Direction selection "

                               ColumnLayout{

                                   RowLayout{
                                       Label
                                       {
                                           text: " Select direction by : "
                                       }
                                       ComboBox {
                                           width: parent.width
                                           model: [ " Two landmarks ", " Eigen ", " Axis of a frame "]
                                           currentIndex: -1
                                           onCurrentIndexChanged: {
                                               switch(currentIndex){
                                                   case 0: {
                                                       dirFromLandmarks.visible = true;
                                                       dirFromAxis.visible = false;
                                                       break;
                                                   }
                                                   case 1: {
                                                       dirFromLandmarks.visible = false;
                                                       dirFromAxis.visible = false;
                                                       break;
                                                   }
                                                   case 2: {
                                                       dirFromLandmarks.visible = false
                                                       dirFromAxis.visible = true
                                                       break;
                                                   }
                                                   default:{
                                                       dirFromLandmarks.visible = false;
                                                       dirFromAxis.visible = false;
                                                   }
                                               }
                                           }
                                       }
                                   }

                                   GroupBox{
                                        id:dirFromLandmarks
                                        visible:false
                                        title: "Select two landmarks"
                                        ColumnLayout{
                                            RowLayout{
                                                Label
                                                {
                                                    text: " Select first landmark : "
                                                }
                                                Button
                                                {
                                                    Layout.alignment: Qt.AlignVCenter | Qt.AlignHCenter
                                                    Layout.row: 1
                                                    Layout.column : 4
                                                    iconSource: "qrc:///icon/picker-landmark.png"
                                                    tooltip : "Landmark picker"
                                                    checkable : true
                                                    onClicked :
                                                    {
                                                        if (checked)
                                                        {
                                                            pickerButtons.uncheckPickerButtons();
                                                            checked = true;
                                                            hintLabel.text = contextVtkDisplay.SetPickingType(4)
                                                        }
                                                        else hintLabel.text = contextVtkDisplay.SetPickingType(-1);
                                                    }
                                                }
                                            }
                                            RowLayout{
                                                Label
                                                {
                                                    text: " Select second landmark : "
                                                }
                                                Button
                                                {
                                                    Layout.alignment: Qt.AlignVCenter | Qt.AlignHCenter
                                                    Layout.row: 1
                                                    Layout.column : 4
                                                    iconSource: "qrc:///icon/picker-landmark.png"
                                                    tooltip : "Landmark picker"
                                                    checkable : true
                                                    onClicked :
                                                    {
                                                        if (checked)
                                                        {
                                                            pickerButtons.uncheckPickerButtons();
                                                            checked = true;
                                                            hintLabel.text = contextVtkDisplay.SetPickingType(4)
                                                        }
                                                        else hintLabel.text = contextVtkDisplay.SetPickingType(-1);
                                                    }
                                                }
                                            }
                                        }
                                   }

                                   GroupBox{
                                       id:dirFromAxis
                                       visible:false
                                       title:"Select an axis of a frame"
                                       ColumnLayout{
                                           RowLayout{
                                                   Label{
                                                       text: " Select a frame : "
                                                   }
                                                   Button
                                                   {
                                                       Layout.alignment: Qt.AlignVCenter | Qt.AlignHCenter
                                                       Layout.row: 1
                                                       Layout.column: 5
                                                       iconSource: "qrc:///icon/picker-entity.png"
                                                       tooltip: "Frame Picker"
                                                       checkable: true
                                                       onClicked:
                                                       {
                                                           if (checked)
                                                           {
                                                               pickerButtons.uncheckPickerButtons();
                                                               checked = true;
                                                               hintLabel.text = contextVtkDisplay.SetPickingType(3) // right now, frame picking is the same as entity picking
                                                           }
                                                           else hintLabel.text = contextVtkDisplay.SetPickingType(-1);
                                                       }
                                                   }
                                                   RowLayout {
                                                          ExclusiveGroup { id: tabPositionGroup }
                                                          RadioButton {
                                                              text: "X axis"
                                                              checked: true
                                                              exclusiveGroup: tabPositionGroup
                                                          }
                                                          RadioButton {
                                                              text: "Y axis"
                                                              exclusiveGroup: tabPositionGroup
                                                          }
                                                          RadioButton {
                                                              text: "Z axis"
                                                              exclusiveGroup: tabPositionGroup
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
//        }
        RowLayout
        {
//            Layout.row: 5
//            Layout.column : 0
            Layout.row: 4
            Layout.column : 0
            Button
            {
                id: addPointSet
                text: "Add"
                tooltip: "Add"
                onClicked:
                {                    
//                    myMetaEditor.addLandmark(landmarkBrowser.searchText, mainWindow.lmrkType);
//                    listModel.append({role: landmarkBrowser.searchText});
                        myMetaEditor.getSelectedNodeIDsBusyIndicator(landmarkName.text, mainWindow.lmrkType, 0);
                        listModel.append({role: landmarkName.text});
                }
            }

           Button{
                 id: updateLandmark
                 text: "Update"
                 tooltip: "Update"
                 onClicked:{
                    create = ""
                 }
            }
            Button{
                id: remove
                text: "Remove"
                tooltip: "Remove landmark"
                visible: false
                onClicked:{

                    for(var i=0; i<listModel.count; i++){
                        if(listModel.get(i).role == tableView.currentRow.landmark){
                             listModel.remove(i)

                              //myMetaEditor.removeEntity(tableView.currentRow.landmark);
                        }
                    }
                }
            }
        }
        RowLayout
        {
//            Layout.row: 6
//            Layout.column : 0
            Layout.row: 5
            Layout.column : 0
            ListModel
            {
                id:listModel
            }

            TableView
            {
                id: tableView
                Layout.minimumHeight: 100
                Layout.fillHeight: true
                Layout.fillWidth: true
                clip: true
                focus: false
                headerVisible:true
                selectionMode:SelectionMode.MultiSelection
                model: listModel
                property variant vals;

                function processClickedItem(index)
                {
                    if(tableView.selection.contains(index))
                    {
                        contextMetaManager.landmarkDisplay(true, listModel.get(index).role, false);
                    }
                    else
                    {
                        contextMetaManager.landmarkDisplay(false, listModel.get(index).role, false);
                    }
                }

                TableViewColumn
                {
                    role: "landmark"
                    title: "New Landmarks"
                }
                onClicked:processClickedItem(row)
            }
        }


    }
   }
}
