import QtQuick 2.0
import QtQuick.Layouts 1.0
import Qt.labs.settings 1.0
import QtQuick.Controls 1.2
import QtQuick.Dialogs 1.1

import Piper 1.0

ModuleToolWindow
{
    title: "GenericMetadata Display Options"

    minimumHeight : 200
    minimumWidth : 250
    //Component.onCompleted: setCurrentWindowSizeFixed()
    property int nb: 0;
    //When the window is closed make sure to set the display mode back to normal
    onClosing: contextMetaManager.setDisplayModeActive(5, false); // turn off genericMetadata display
    ColumnLayout
    {
        Layout.fillWidth: true
        Layout.alignment: Qt.AlignTop
        anchors.centerIn: parent
        RowLayout
        {
            width:childrenRect.width
            Button
            {
                id: clearSelectionBtn
                text: "None"
                tooltip: "Clear Selection"
                onClicked: noneSelection();
            }

            Button
            {
                id: selectAllBtn
                text: "All"
                tooltip: "select all"
                onClicked: allSelection();
            }
            Button
            {
                id: invertSelectionBtn
                text: "Invert"
                tooltip: "Invert Selection"
                onClicked: invertSelection();
            }
        }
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
            function getList()
            {
                vals = contextMetaManager.getGenericMetadataList();
                for(var i =0; i<vals.length; i++)
                {
                    listModel.append({role: vals[i]});
                    nb++;
                }
                tableView.selection.selectAll();
            }
            function toggleDisplay(index)
            {
                if(tableView.selection.contains(index))
                {
                    contextMetaManager.gerenicMetadataDisplay(1, listModel.get(index).role);
                }
                else
                {
                    contextMetaManager.gerenicMetadataDisplay(0, listModel.get(index).role);
                }
            }
            TableViewColumn
            {
                role: "role"
                title: "GenericMetadatas"
            }
            onClicked:toggleDisplay(row);

            Component.onCompleted:
            {
                getList();
                tableView.selection.selectAll();
            }
            Connections{
                target: context
                onModelChanged : {
                    tableView.getList();
                    tableView.selection.selectAll();
                }
            }
        }
    }

    function invertSelection()
    {
        for(var i=0;i<nb;i++)
        {
            if(tableView.selection.contains(i))
            {
                tableView.selection.deselect(i)
                contextMetaManager.gerenicMetadataDisplay(0, listModel.get(i).role);
            }
            else
            {
                tableView.selection.select(i)
                contextMetaManager.gerenicMetadataDisplay(1, listModel.get(i).role);
            }
        }
    }

    function noneSelection()
    {
        tableView.selection.clear();
        for(var i=0;i<nb;i++)
        {
            contextMetaManager.gerenicMetadataDisplay(0, listModel.get(i).role);
        }
    }

    function allSelection()
    {
        tableView.selection.selectAll();
        for(var i=0;i<nb;i++)
        {
            contextMetaManager.gerenicMetadataDisplay(1, listModel.get(i).role);
        }
    }
}
