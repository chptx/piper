import QtQuick 2.0
import QtQuick.Layouts 1.0
import Qt.labs.settings 1.0
import QtQuick.Controls 1.2
import QtQuick.Dialogs 1.1

import Piper 1.0

ModuleToolWindow
{
    title: "Landmarks Display Options"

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
                text: "none"
                tooltip: "clear selection"
                onClicked:
                {
                    tableView.selection.clear();
                    contextMetaManager.landmarkDisplay(false, 'all', false);
                }
            }
            Button
            {
                text: "all"
                tooltip: "select all"
                onClicked:
                {
                    allSelection();
                }
            }
            Button
            {
                text: "invert"
                tooltip: "invert selection"
                onClicked:
                {
                    invertSelection()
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
                allSelection()
            }
            function getList()
            {
                vals = contextMetaManager.getLandmarkList();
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
                    contextMetaManager.landmarkDisplay(true, listModel.get(index).role, false);
                }
                else
                {
                    contextMetaManager.landmarkDisplay(false, listModel.get(index).role, false);
                }
            }
            TableViewColumn
            {
                role: "role"
                title: "Landmarks"
            }
            onClicked:toggleDisplay(row);

            Component.onCompleted:
            {
                getList();
            }
            Connections
            {
                target: context
                onModelChanged : 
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
                contextMetaManager.landmarkDisplay(false, listModel.get(i).role, false);
            }
            else
            {
                tableView.selection.select(i)
                contextMetaManager.landmarkDisplay(true, listModel.get(i).role, false);
            }
        }
    }

    function allSelection()
    {
        tableView.selection.selectAll();
        tableView.focus = true;
        
        for(var i=0;i<nb;i++)
        {
             contextMetaManager.landmarkDisplay(true, 'all', false);
        }
    }
}
