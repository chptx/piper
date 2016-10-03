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

    minimumHeight : 200
    minimumWidth : 250
    //Component.onCompleted: setCurrentWindowSizeFixed()
    property int nb: 0;
    property string landmarkName : ""
    property string lmrkType : ""


    MessageDialog {
        id: messageDialog
        title: "Information"
        Component.onCompleted: visible = false
    }

    GridLayout
    {
        width: parent.width
        Layout.fillHeight: true
        //anchors.centerIn: parent
        anchors.leftMargin: 5

        ColumnLayout {
            Layout.row: 0
            Layout.column : 0
            RowLayout{
                Label
                {
                    text: "Select Database : "
                }
                ComboBox {
                    width: parent.width
                    model: [ "Anatomy DB", "Ansur", "Any", "None"]
                    currentIndex: 0
                    onCurrentIndexChanged: {
                        switch(currentIndex){
                            case 0: {
                                dbDescription.text = "This is Anatomy DB";
                                landmarkBrowser.database = "anatomyDB"
                                break;
                            }
                            case 1: {
                                dbDescription.text = "This is Ansur DB";
                                landmarkBrowser.database = "ansurDB"
                                break;
                            }
                            case 2: {
                                dbDescription.text = "Use any DB";
                                landmarkBrowser.database = "any"
                                break;
                            }
                            case 3: {
                                dbDescription.text = "Use no DB";
                                landmarkBrowser.database = "none"
                                break;
                            }
                        }
                    }
                }
    //            Button{
    //                iconSource:  "qrc:///module/metaEditor/icon/information-icon.png"
    //                onClicked: {
    //                      messageDialog.visible = true
    //                }
    //            }
                CheckBox {
                        text: qsTr("Description")
                        checked: false
                        onCheckedChanged: {
                            if(checked==false)
                               dbDescription.visible = false;
                            else
                               dbDescription.visible = true;
                        }

                }
            }
            Label{
                id: dbDescription
                visible: false
                text: "This is Anatomy DB"
                color:"blue"
            }

        }

        ColumnLayout{
            Layout.row: 1
            Layout.column : 0
            RowLayout{

                visible:true
                property bool isInited: false

                LandmarkTreeBrowser
                {

                    anchors.fill: parent
                    id: landmarkBrowser
                    visualizeSelected : true

                    //Checks if the landmark selected is already present in HBM
                    function checkIfPresentInHBM(landmark)
                    {
                        var vals = contextMetaManager.getLandmarkList();
                        for(var i =0; i<vals.length; i++)
                            if(landmark==vals[i])
                                return true;
                        return false;
                    }

                    onSearchTextChanged:{
                        mainWindow.landmarkName = searchText
                        if(checkIfPresentInHBM(searchText)){
                            messageDialog.text = "This landmark is present in the HBM\n Editing this landmark is not possible"
                        }

                    }
                }

                function initialize() {
                    if (!isInited)
                    {
                        landmarkBrowser.treeModel.updateEntityList();
                        landmarkBrowser.treeView.selection.selectAll();
                        isInited = true
                    }
                }

                Connections {
                    target: context
                    onVisDataLoaded: {
                        landmarkBrowser.treeModel.updateEntityList();
                        landmarkBrowser.treeView.selection.selectAll();
                    }
                }


//                Button{
//                    iconSource:  "qrc:///module/metaEditor/icon/information-icon.png"
//                    onClicked: {
//                        if(landmarkName!="")
//                            messageDialog.text = contextMetaManager.getAnatomyDBDescription(mainWindow.landmarkName)
//                        else
//                            messageDialog.text = "Please enter the name of the landmark"
//                        messageDialog.visible = true
//                    }
//                }

                CheckBox {
                        text: qsTr("Description")
                        checked: false
                        onCheckedChanged: {
                            if(mainWindow.landmarkName!="")
                               landmarkDescription.text = contextMetaManager.getAnatomyDBDescription(mainWindow.landmarkName)
                            if(checked==false)
                               landmarkDescription.visible = false;
                            else
                               landmarkDescription.visible = true;
                        }

                }
            }
            Label{
                id: landmarkDescription
                visible: false
                text: "Please enter the name of the landmark"
                color:"blue"
            }

        }


        ColumnLayout{
            Layout.row: 2
            Layout.column : 0
            RowLayout {

                Label
                {
                    text: "Select Type : "
                }
                ComboBox {
                    id: landmarkType
                    width: parent.width
                    model: [ "Sphere", "Barycentre", "Point","Centroid of points","Centroid of section"]
                    currentIndex: -1
                    onCurrentIndexChanged: {
                        switch(currentIndex){
                            case 0: {
                                mainWindow.lmrkType = "sphere"
                                typeDescription.text = "This is Sphere";
                                pickers.visible = true
                                centroidOfSectionParameters.visible = false
                                break;
                            }
                            case 1: {
                                mainWindow.lmrkType = "barycentre"
                                typeDescription.text = "This is Barycentre";
                                pickers.visible = true
                                centroidOfSectionParameters.visible = false
                                break;
                            }
                            case 2: {
                                mainWindow.lmrkType = "point"
                                typeDescription.text = "This is Point";
                                pickers.visible = true
                                centroidOfSectionParameters.visible = false
                                break;
                            }
                            case 3: {
                                mainWindow.lmrkType = "centroid_points"
                                typeDescription.text = "This is Centroid of points";
                                pickers.visible = true
                                centroidOfSectionParameters.visible = false
                                break;
                            }
                            case 4: {
                                mainWindow.lmrkType = "centroid_section"
                                typeDescription.text = "Centroid of section";
                                pickers.visible = false
                                centroidOfSectionParameters.visible = true
                                break;
                            }

                        }
                    }
                }
                CheckBox {
                        text: qsTr("Description")
                        checked: false
                        onCheckedChanged: {

                            if(checked==false)
                               typeDescription.visible = false;
                            else
                               typeDescription.visible = true;
                        }

                }
            }
            Label{
                id: typeDescription
                visible: false
                text: "This is Sphere"
                color:"blue"
            }

        }

//        Rectangle{
//            Layout.row: 3
//            Layout.column : 0
            ColumnLayout{
                Layout.row: 3
                Layout.column : 0

                RowLayout
                {
                    id:pickers
                    width: parent.width
                    ModuleToolWindowButton
                    {
                        id: pickButton
                        text:"\&Select Points"
                        toolWindow: pickingWindow
                        shortcutChar: "P"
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
                                            iconSource: "qrc:///module/metaEditor/icon/picker-entity.png"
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
                                       iconSource: "qrc:///module/metaEditor/icon/picker-node.png"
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
                                                    iconSource: "qrc:///module/metaEditor/icon/picker-landmark.png"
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
                                                    iconSource: "qrc:///module/metaEditor/icon/picker-landmark.png"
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
                                                       iconSource: "qrc:///module/metaEditor/icon/picker-entity.png"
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
            Layout.row: 4
            Layout.column :0
            width: parent.width
            Button
            {
                text: "Preview Centroid"
                tooltip: "Preview Centroid"
                checkable: true
                onClicked:
                {
                    myMetaEditor.getCentroid("centroid");
//                    switch(landmarkType.currentIndex){
//                        case 0: {
//                            break;
//                        }
//                        case 1: {
//                            break;
//                        }
//                        case 2: {
//                            break;
//                        }
//                        case 3: {
//                            myMetaEditor.getCentroid();
//                            break;
//                        }
//                        case 4: {
//                            break;
//                        }

//                    }
                }
            }
        }
        RowLayout
        {
            Layout.row: 5
            Layout.column : 0
            Button
            {
                id: addPointSet
                text: "Add"
                tooltip: "Add"
                onClicked:
                {                    
                    myMetaEditor.addLandmark(mainWindow.landmarkName, mainWindow.lmrkType);
                    pointSetList.append({role: mainWindow.landmarkName});
                }
            }
            Button
            {
                id: removePointSet
                text: "Remove"
                tooltip: "Remove"
                onClicked:
                {
//                    myMetaEditor.addElementSet_LegacyForLandmarkEditor(addPointSetName.text);
//                    pointSetView.getList();
                }
            }
        }
        RowLayout
        {
            Layout.row: 6
            Layout.column : 0
            ListModel
            {
                id:pointSetList
            }

            TableView
            {
                id: pointSetView
                Layout.minimumHeight: 100
                Layout.fillHeight: true
                Layout.fillWidth: true
                clip: true
                focus: false
                headerVisible:true
                selectionMode:SelectionMode.MultiSelection
                model: pointSetList
                property variant vals;

                function getList()
                {
                    pointSetList.clear();
                    vals = myMetaEditor.getElementSetList();
                    for(var i =0; i<vals.length; i++)
                    {
                        pointSetList.append({landmark: vals[i]});
                    }
                }

                function processClickedItem(index)
                {
                    myMetaEditor.elementSetDisplay(index)
                }

                TableViewColumn
                {
                    role: "landmark"
                    title: "New Landmarks"
                }
                onClicked:processClickedItem(row)
                Component.onCompleted:
                {
                    getList()
                }
            }
        }


    }
}
