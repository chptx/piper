import QtQuick 2.0
import QtQuick.Layouts 1.0
import Qt.labs.settings 1.0
import QtQuick.Controls 1.2
import QtQuick.Dialogs 1.1

import Piper 1.0

ModuleToolWindow 
{
    title: "Entity Display Options"
    
    minimumHeight : 200
    minimumWidth : 250
    //Component.onCompleted: setCurrentWindowSizeFixed()
    property int nb: 0;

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
            Button
            {
                id: refreshBtn
                text: "Refresh"
                tooltip: "Refresh List"
                onClicked: {
                    listModel.clear();
                    tableView.getList();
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
            Layout.minimumHeight: 100
            Layout.fillHeight: true
            Layout.fillWidth: true
            clip: true
            focus: false
            headerVisible:true
            selectionMode:SelectionMode.MultiSelection
            model: listModel
            property variant vals;
            onRowCountChanged:          //Every time the nb of elements in the list change
            {
                allSelection();
            }
            function getList()
            {
                vals = contextMetaManager.getEntityList();
                for(var i =0; i<vals.length; i++)
                {
                    listModel.append({role: vals[i]});
                    nb++;
                }
            }
            function toggleDisplay(index)
            {
                if(tableView.selection.contains(index))
                {
                    contextMetaManager.entityDisplay(1, listModel.get(index).role);
                }
                else
                {
                    contextMetaManager.entityDisplay(0, listModel.get(index).role);
                }
            }
            TableViewColumn
            {
                role: "role"
                title: "Entities"
            }
            onClicked:toggleDisplay(row);

            Component.onCompleted:
            {
                getList();
            }
            Connections
            {
                target: context
                onEntityVisLoaded: 
                {
                    tableView.getList();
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
                contextMetaManager.entityDisplay(0, listModel.get(i).role);
            }
            else
            {
                tableView.selection.select(i)
                contextMetaManager.entityDisplay(1, listModel.get(i).role);
            }
        }
    }

    function noneSelection()
    {
        tableView.selection.clear();
        for(var i=0;i<nb;i++)
        {
            contextMetaManager.entityDisplay(0, listModel.get(i).role);
        }
    }

    function allSelection()
    {
        tableView.selection.selectAll();
        tableView.focus = true;
        for(var i=0;i<nb;i++)
        {
            contextMetaManager.entityDisplay(1, listModel.get(i).role);
        }
    }
}
