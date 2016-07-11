import QtQuick 2.0
import QtQuick.Layouts 1.0
import Qt.labs.settings 1.0
import QtQuick.Controls 1.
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
        anchors.top: editorHeading.bottom
        Layout.fillHeight: true
        RowLayout
        {
            width: parent.width
            Button
            {
                text: "Select Elements"
                tooltip: "Select Elements"
                checkable: true
                exclusiveGroup: group
                onClicked:
                {
                    if (checked)
                        myMetaEditor.SetPickingType(2);
                    else myMetaEditor.SetPickingType(-1); // turn off when we turn it off
                }
            }
        }
        RowLayout
        {
            Label
            {
                text: "Name"
            }
            TextField
            {
                id:addElementSetName;
                placeholderText: qsTr("Name")
            }
            Button
            {
                id: addElementSet
                text: "Add"
                tooltip: "Add"
                onClicked:
                {
                    myMetaEditor.addElementSet(addElementSetName.text);
                    editorListView.getList();
                }
            }
        }
        RowLayout
        {
            ListModel
            {
                id:elementSetList
            }

            TableView
            {
                id: editorListView
                Layout.minimumHeight: 100
                Layout.fillHeight: true
                Layout.fillWidth: true
                clip: true
                focus: false
                headerVisible:true
                selectionMode:SelectionMode.MultiSelection
                model: elementSetList
                property variant vals;

                function getList()
                {
                    elementSetList.clear();
                    vals = myMetaEditor.getElementSetList();
                    for(var i =0; i<vals.length; i++)
                    {
                        elementSetList.append({elementSets: vals[i]});
                    }
                }

                function processClickedItem(index)
                {
                    myMetaEditor.elementSetDisplay(index)
                }

                TableViewColumn
                {
                    role: "elementSets"
                    title: "GenericMetadatas"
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
