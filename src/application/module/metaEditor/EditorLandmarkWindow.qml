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
    property int nb: 0;

    property string lmrkType : ""

    property string create : ""

    onCreateChanged: {
        landmarkName.text = create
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
        title: "Create A New Landmark"
    GridLayout
    {
        width: parent.width
        Layout.fillHeight: true
        anchors.leftMargin: 5

        TextField
        {
            id:landmarkName;
            placeholderText: qsTr("Landmark Name")
            Layout.row: 0
            Layout.column : 0
        }

        ColumnLayout{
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
                    model: [ "Sphere", "Barycentre", "Point"]
                    currentIndex: -1
                    onCurrentIndexChanged: {
                        switch(currentIndex){
                            case 0:
                                mainWindow.lmrkType = "sphere"
                                typeDescription.message = "A sphere type landmark ";
                                landmarkTypeHint.text = "Select atleast 5 nodes."
                                break;

                            case 1:
                                mainWindow.lmrkType = "barycentre"
                                typeDescription.message = "A bary centre type landmark ";
                                landmarkTypeHint.text = "Select atleast 1 node."
                                break;

                            case 2:
                                mainWindow.lmrkType = "point"
                                typeDescription.message = "A point type landmark ";
                                landmarkTypeHint.text = "Select only 1 node."
                                break;

                            case 3:
                                mainWindow.lmrkType = "centroid_points"
                                typeDescription.message = "A centroid of points type landmark ";
                                break;

                            case 4:
                                mainWindow.lmrkType = "centroid_section"
                                typeDescription.message = "A Centroid of section";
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
                            Label
                            {
                                Layout.alignment: Qt.AlignVCenter | Qt.AlignHCenter
                                text: "Move"
                                Layout.row: 4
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
                            Button
                            {
                                Layout.alignment: Qt.AlignVCenter | Qt.AlignHCenter
                                Layout.row: 4
                                Layout.column: 1
                                iconSource: "qrc:///icon/drag-landmark.png"
                                tooltip: "Move Landmark"
                                checkable: true
                                onClicked:
                                {
                                    if (checked)
                                    {
                                        pickerButtons.uncheckPickerButtons();
                                        hintLabel.text = contextVtkDisplay.SetPickingType(9)
                                        checked = true;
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
          }

        RowLayout
        {
            Layout.row: 4
            Layout.column : 0
            Button
            {
                id: addPointSet
                text: "Add"
                tooltip: "Add"
                onClicked:
                {
                    myMetaEditor.getSelectedNodeIDsBusyIndicator(landmarkName.text, mainWindow.lmrkType, 0);
                    listModel.append({role: landmarkName.text});
                }
            }
            Button
            {
                id: updateLandmark
                enabled: false
                text: "Update"
                tooltip: "Update Landmark"
                onClicked:{
                     for(var i=0; i<listModel.count; i++){
                        if(tableView.selection.contains(i))
                        {
                            myMetaEditor.getSelectedNodeIDsBusyIndicator(listModel.get(i).role, mainWindow.lmrkType, 0, 1);
                            tableView.selection.clear();
                        }
                     }
                }
            }
            Button{
                id: removeLandmark
                enabled: false
                text: "Remove"
                tooltip: "Remove Landmark"
                onClicked:{
                     for(var i=0; i<listModel.count; i++){
                        if(tableView.selection.contains(i))
                        {
                            myMetaEditor.removeLandmark(listModel.get(i).role);
                        }
                     }
                }
            }
        }

        RowLayout
        {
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
                selectionMode:SelectionMode.SingleSelection
                model: listModel
                property variant vals;

                function processClickedItem(index)
                {
                    if(tableView.selection.contains(index))
                    {
                        myMetaEditor.selectLandmarkActors(true, listModel.get(index).role);
                        updateLandmark.enabled = true
                        removeLandmark.enabled = true
                    }
                    else
                    {
                        myMetaEditor.selectLandmarkActors(false, listModel.get(index).role);
                    }
                }

                TableViewColumn
                {
                    role: "landmark"
                    title: "New Landmarks"
                }
                onClicked:processClickedItem(row)

                function getList()
                {
                    listModel.clear();
                    nb = 0;
                    vals = contextMetaManager.getLandmarkList();
                    for(var i =0; i<vals.length; i++)
                    {
                        listModel.append({role: vals[i]});
                        nb++;
                    }
                }
                Connections {
                    target: context
                    onMetadataUpdated:  {
                        tableView.getList()
                    }
                }
                Component.onCompleted:
                {
                    getList();
                }
            }
        }
    }
   }
}
