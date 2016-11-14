import QtQuick 2.0
import QtQuick.Layouts 1.0
import Qt.labs.settings 1.0
import QtQuick.Controls 1.2
import QtQuick.Dialogs 1.1

import Piper 1.0

ModuleToolWindow
{
    title: "GenericMetadata Editor"

    property string create: ""
    minimumHeight : 200
    minimumWidth : 250
    //Component.onCompleted: setCurrentWindowSizeFixed()
    property int nb: 0;

    onCreateChanged: {
        addElementSetName.text = create
    }

    ExclusiveGroup
    {
        id: group
    }

    GroupBox{
        title: "Create A New Generic Meta Data"


    ColumnLayout
    {
        width: parent.width
        Layout.fillHeight: true


            RowLayout
            {
//                Label
//                {
//                    text: "Name : "
//                }
                TextField
                {
                    id:addElementSetName;
                    placeholderText: qsTr("Generic Metadata Name")
                }

            }


        RowLayout {
            GroupBox{
                title: "Pickers"
                ColumnLayout{
                    id: entityByElements
                    GridLayout
                    {
                        id: pickerButtons
                        Label
                        {
                            Layout.alignment: Qt.AlignVCenter | Qt.AlignHCenter
                            text: "Entity"
                            Layout.row: 0
                            Layout.column: 1

                        }
                        Label
                        {
                            Layout.alignment: Qt.AlignVCenter | Qt.AlignHCenter
                            text: "Node"
                            Layout.row: 0
                            Layout.column: 2

                        }
                        Label
                        {
                            Layout.alignment: Qt.AlignVCenter | Qt.AlignHCenter
                            text: "Element"
                            Layout.row: 0
                            Layout.column: 3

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
                            tooltip: "Entity Picker"
                            checkable: true
                            iconSource: "qrc:///icon/picker-entity.png"
                            onClicked:
                            {
                                if (checked)
                                {
                                    pickerButtons.uncheckPickerButtons();
                                    checked = true;
                                    hintLabel.text = contextVtkDisplay.SetPickingType(3);
                                }
                                else hintLabel.text = contextVtkDisplay.SetPickingType(-1);
                            }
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
                        Button
                        {
                            Layout.alignment: Qt.AlignVCenter | Qt.AlignHCenter
                            Layout.row: 3
                            Layout.column : 2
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
                            Layout.row: 1
                            Layout.column : 3
                            tooltip: "Element Picker"
                            checkable: true
                            iconSource: "qrc:///icon/picker-element.png"
                            onClicked:
                            {
                                if (checked)
                                {
                                    pickerButtons.uncheckPickerButtons();
                                    checked = true;
                                    hintLabel.text = contextVtkDisplay.SetPickingType(2);
                                }
                                else hintLabel.text = contextVtkDisplay.SetPickingType(-1);
                            }
                        }
                        Button
                        {
                            Layout.alignment: Qt.AlignVCenter | Qt.AlignHCenter
                            Layout.row: 2
                            Layout.column : 3
                            tooltip: "Rubberband Element Picker"
                            checkable: true
                            iconSource: "qrc:///icon/rubberband-element.png"
                            onClicked:
                            {
                                if (checked)
                                {
                                    pickerButtons.uncheckPickerButtons();
                                    checked = true;
                                    hintLabel.text = contextVtkDisplay.SetPickingType(5);
                                }
                                else hintLabel.text = contextVtkDisplay.SetPickingType(-1);
                            }
                        }
                        Button
                        {
                            Layout.alignment: Qt.AlignVCenter | Qt.AlignHCenter
                            Layout.row: 3
                            Layout.column : 3
                            tooltip: "Box Element Picker"
                            checkable: true
                            iconSource: "qrc:///icon/box-element.png"
                            onClicked:
                            {
                                if (checked)
                                {
                                    pickerButtons.uncheckPickerButtons();
                                    checked = true;
                                    hintLabel.text = contextVtkDisplay.SetPickingType(8);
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





        GroupBox{
            visible: false
            title: "Select entities "

            ColumnLayout{


                RowLayout{
                    visible: true
                    ExclusiveGroup { id: radio }
                       RadioButton {
                           text: "Select entities interactively "
                           checked: false
                           exclusiveGroup: radio
                           onCheckedChanged:{
                                pickers.visible = true
                                tableView.visible = false
                           }
                       }
                       RadioButton {
                           text: "Select entities from a list"
                           exclusiveGroup: radio
                           onClicked: {
                                pickers.visible = false
                                tableView.visible = true
                          }
                       }
                }

                ListModel
                {
                    id:listModel
                }
                TableView
                {
                    id: tableView
                    visible: false
                    Layout.minimumHeight: 100
                    Layout.fillHeight: true
                    Layout.fillWidth: true
                    clip: true
                    focus: false
                    headerVisible:true
                    selectionMode:SelectionMode.MultiSelection
                    model: listModel
                    property variant vals;

                    function getList()
                    {
                        listModel.clear();
                        nb = 0;
                        vals = contextMetaManager.getEntityList();
                        for(var i =0; i<vals.length; i++)
                        {
                            listModel.append({role: vals[i]});
                            nb++;
                        }
                    }
                    function toggleDisplay(index)
                    {

                    }
                    TableViewColumn
                    {
                        role: "role"
                        title: "Entities"
                    }
                    onClicked: {}

                    Component.onCompleted:
                    {
                        getList();
                    }
                    Connections
                    {
                        target: context
                        onVisDataLoaded:
                        {
                            tableView.getList();
                        }
                    }
                }






            RowLayout{
                id : pickers
                visible: false
                Label{
                    text: "Single entity picker : "
                }
                Button
                {
                    Layout.alignment: Qt.AlignVCenter | Qt.AlignHCenter
                    Layout.row: 1
                    Layout.column: 1
                    iconSource: "qrc:///icon/picker-entity.png"
                    tooltip: "Entity Picker"
                    checkable: true
                    exclusiveGroup: group
                    onClicked:
                    {
                        if (checked)
                        {
                            //pickerButtons.uncheckPickerButtons();
                            checked = true;
                            hintLabel.text = contextVtkDisplay.SetPickingType(3)
                        }
                        else hintLabel.text = contextVtkDisplay.SetPickingType(-1);
                    }
                }
            }

            }
        }

        RowLayout{

            Button
            {
                id: addElements
                text: "Add"
                tooltip: "Add"
                onClicked:
                {
                    myMetaEditor.getSelectedElementIDs(addElementSetName.text, 1);
                    newGMDModel.append({role: addElementSetName.text});
                }
            }

            Button{
                id: remove
                text: "Remove"
                tooltip: "Remove landmark"
                onClicked:{

                    for(var i=0; i<newGMDModel.count; i++){
                        if(newGMDModel.get(i).role == newGMBView.currentRow.elementSets){
                             newGMDModel.remove(i)

                              //myMetaEditor.removeEntity(newGMBView.currentRow.elementSets);
                        }
                    }
                }
            }


        }



        RowLayout
        {
            ListModel
            {
                id:newGMDModel
            }

            TableView
            {
                id: newGMBView
                Layout.minimumHeight: 100
                Layout.fillHeight: true
                Layout.fillWidth: true
                clip: true
                focus: false
                headerVisible:true
                selectionMode:SelectionMode.MultiSelection
                model: newGMDModel
                property variant vals;

                function toggleDisplay(index)
                {
                    if(newGMBView.selection.contains(index))
                    {
                        contextMetaManager.genericMetadataDisplay(1, newGMDModel.get(index).role);
                    }
                    else
                    {
                        contextMetaManager.genericMetadataDisplay(0, newGMDModel.get(index).role);
                    }
                }

                TableViewColumn
                {
                    role: "elementSets"
                    title: "GenericMetadatas"
                }
                onClicked: toggleDisplay(row)
            }
        }
        ColumnLayout
        {
            CheckBox
            {
                id: checkboxSeeHint
                checked: false
                text: "See hints"
                onCheckedChanged:
                {
                    hintLabel.visible = checked
                    if (checked)
                    {
                        hintLabel.text = hintLabel.text // to refresh the label if it was invisible...don't ask me why, but this way it works
                        adjustWindowSizeToContent(20, 20)
                    }
                }
            }
        }
        GroupBox{
            title : "Hints for pickers"
            Label{
                id:hintLabel
                text : "No picker selected"
            }
        }

    }
   }
}
