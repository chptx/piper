import QtQuick 2.0
import QtQuick.Layouts 1.0
import Qt.labs.settings 1.0
import QtQuick.Controls 1.2
import QtQuick.Dialogs 1.1

import Piper 1.0

ModuleToolWindow
{
    title: "GenericMetadata Editor"

    minimumHeight : 200
    minimumWidth : 250
    //Component.onCompleted: setCurrentWindowSizeFixed()
    property int nb: 0;

    ExclusiveGroup
    {
        id: group
    }

    ColumnLayout
    {
        width: parent.width
        Layout.fillHeight: true

        GroupBox{
            title: "Create a new Generic Meta Data"
            RowLayout
            {
                Label
                {
                    text: "Name : "
                }
                TextField
                {
                    id:addElementSetName;
                    placeholderText: qsTr("Name")
                }
                Button
                {
                    id: addElements
                    text: "Add Elements"
                    tooltip: "Add Elements"
                    onClicked:
                    {
                        myMetaEditor.addGenericMetadataElements(addElementSetName.text);
                        newGMDModel.append({role: addElementSetName.text});
                    }
                }
                Button
                {
                    id: addNodes
                    text: "Add Nodes"
                    tooltip: "Add Nodes"
                    onClicked:
                    {
                        myMetaEditor.addGenericMetadataNodes(addElementSetName.text);
                        newGMDModel.append({role: addElementSetName.text});
                    }
                }
            }
        }

        RowLayout {
            GroupBox{
                title: "Select elements interactively"
                ColumnLayout{
                Row{
                    Label{
                        text:"Single Element Picker : "
                    }

                    Button
                    {

                        tooltip: "Element Picker"
                        checkable: true
                        iconSource: "qrc:///icon/picker-element.png"
                        onClicked:
                        {
                            if (checked)
                            {
                               // pickerButtons.uncheckPickerButtons();
                                checked = true;
                                hintLabel.text = contextVtkDisplay.SetPickingType(2);
                            }
                            else hintLabel.text = contextVtkDisplay.SetPickingType(-1);
                        }
                    }
                }
                Row{
                    Label{
                        text:"Rubberband Element Picker : "
                    }
                    Button
                    {

                        tooltip: "Rubberband Element Picker"
                        checkable: true
                        iconSource: "qrc:///icon/rubberband-element.png"
                        onClicked:
                        {
                            if (checked)
                            {
                                //pickerButtons.uncheckPickerButtons();
                                checked = true;
                                hintLabel.text = contextVtkDisplay.SetPickingType(5);
                            }
                            else hintLabel.text = contextVtkDisplay.SetPickingType(-1);
                        }
                    }
                }
                Row{
                    Label{
                        text:"Box Element Picker : "
                    }
                    Button
                    {
                        tooltip: "Box Element Picker"
                        checkable: true
                        iconSource: "qrc:///icon/box-element.png"
                        onClicked:
                        {
                            if (checked)
                            {
                               // pickerButtons.uncheckPickerButtons();
                                checked = true;
                                hintLabel.text = contextVtkDisplay.SetPickingType(8);
                               // boxesManagement.enabled = true
                            }
                            else hintLabel.text = contextVtkDisplay.SetPickingType(-1);
                        }
                    }
                }
            }
            }

            GroupBox{
                anchors.top: parent.top
                title: "Select nodes interactively"
                ColumnLayout{
                RowLayout{
                    Label{
                        text: "Single node picker : "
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
                               // pickerButtons.uncheckPickerButtons();
                                checked = true;
                                hintLabel.text = contextVtkDisplay.SetPickingType(0);
                            }
                            else hintLabel.text = contextVtkDisplay.SetPickingType(-1);
                        }
                    }
                }
                RowLayout{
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
                        iconSource: "qrc:///icon/rubberband-element.png"
                        onClicked:
                        {
                            if (checked)
                            {
                               // pickerButtons.uncheckPickerButtons();
                                checked = true;
                                hintLabel.text = contextVtkDisplay.SetPickingType(7);
                               // boxesManagement.enabled = true
                            }
                            else hintLabel.text = contextVtkDisplay.SetPickingType(-1);
                        }
                    }
                }
            }
            }

        }





        GroupBox{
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

        GroupBox{
            title : "Description"
            Label{
                id:hintLabel
                text : ""
            }
        }

    }
}
