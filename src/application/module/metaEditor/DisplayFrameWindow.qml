import QtQuick 2.0
import QtQuick.Layouts 1.0
import Qt.labs.settings 1.0
import QtQuick.Controls 1.2
import QtQuick.Dialogs 1.1

import Piper 1.0

ModuleToolWindow
{
    title: "Frame Display Options"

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
                    noneSelection();
                }
            }
            Button
            {
                text: "all"
                tooltip: "select all"
                onClicked:
                {
                    tableView.selection.selectAll()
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
            function getList()
            {
                vals = contextMetaManager.getFrameList();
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
                    contextMetaManager.frameDisplay(1, listModel.get(index).role);
                }
                else
                {
                    contextMetaManager.frameDisplay(0, listModel.get(index).role);
                }
            }
            TableViewColumn
            {
                role: "role"
                title: "Frames"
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
                contextMetaManager.frameDisplay(0, listModel.get(i).role);
            }
            else
            {
                tableView.selection.select(i)
                contextMetaManager.frameDisplay(1, listModel.get(i).role);
            }
        }
    }

    function noneSelection()
    {
        tableView.selection.clear();
        for(var i=0;i<nb;i++)
        {
            contextMetaManager.frameDisplay(0, listModel.get(i).role);
        }
    }

    function allSelection()
    {
        tableView.selection.selectAll();
        for(var i=0;i<nb;i++)
        {
            contextMetaManager.frameDisplay(1, listModel.get(i).role);
        }
    }
}
