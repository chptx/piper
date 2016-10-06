import QtQuick 2.0
import QtQuick.Layouts 1.0
import Qt.labs.settings 1.0
import QtQuick.Controls 1.2
import QtQuick.Dialogs 1.1

import Piper 1.0

ModuleToolWindow
{
    title: "Joint Display Options"

    minimumHeight : 200
    minimumWidth : 300
    //Component.onCompleted: setCurrentWindowSizeFixed()
    property int nb: 0;
    ColumnLayout
    {
        Layout.fillWidth: true
        Layout.alignment: Qt.AlignTop
        anchors.centerIn : parent
        anchors.fill : parent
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
            Button
            {
                text: "Refresh"
                tooltip: "Refresh List"
                onClicked:
                {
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
            property variant e1;
            property variant e2;
            property variant e1f;
            property variant e2f;
            onRowCountChanged:          //Every time the nb of elements in the list change
            {
                allSelection()
            }

            function getList()
            {
                listModel.clear();
                nb = 0;
                vals = contextMetaManager.getJointList();
                e1 = contextMetaManager.getJointEntity1List();
                e2 = contextMetaManager.getJointEntity2List();
                e1f = contextMetaManager.getJointEntity1FrameList();
                e2f = contextMetaManager.getJointEntity2FrameList();
                for(var i =0; i<vals.length; i++)
                {
                    listModel.append({role: vals[i], entity1: e1[i], frame1: e1f[i], entity2: e2[i], frame2: e2f[i]});
                    nb++;
                }
            }
            TableViewColumn
            {
                width: 100
                role: "role"
                title: "Joints"
            }
            TableViewColumn
            {
                width: 70
                role: "entity1"
                title: "Entity 1"
            }
            TableViewColumn
            {
                width: 20
                role: "frame1"
                title: "F1"
            }
            TableViewColumn
            {
                width: 70
                role: "entity2"
                title: "Entity 2"
            }
            TableViewColumn
            {
                width: 20
                role: "frame2"
                title: "F2"
            }           
            Connections
            {
                target: tableView.selection
                onSelectionChanged :
                {
                    var listNames = [];
                    var listVisible = [];
                    for (var i = 0; i < tableView.model.count; i++)
                    {
                        listNames.push(tableView.model.get(i).role);
                        listVisible.push(tableView.selection.contains(i));
                    }
                    contextMetaManager.jointDisplayList(listNames, listVisible);
                }
            }

            Component.onCompleted:
            {
                getList();
            }
            Connections{
                target: context
                onModelChanged : {
                    tableView.getList();
                }
            }
        }
    }

    function invertSelection()
    {
        var listNames = [];
        var listVisible = [];
        for (var i = 0; i < tableView.model.count; i++)
        {
            listNames.push(tableView.model.get(i).role);
            if (tableView.selection.contains(i))
            {
                listVisible.push(false);
                tableView.selection.deselect(i)
            }
            else
            {
                listVisible.push(true);
                tableView.selection.select(i)
            }
        }
        contextMetaManager.jointDisplayList(listNames, listVisible);
    }

    function noneSelection()
    {
        tableView.selection.clear();
        var listNames = [];
        var listVisible = [];
        for (var i = 0; i < tableView.model.count; i++)
        {
            listNames.push(tableView.model.get(i).role);
            listVisible.push(false);
        }
        contextMetaManager.jointDisplayList(listNames, listVisible);
    }

    function allSelection()
    {
        tableView.selection.selectAll();
        tableView.focus = true;
        var listNames = [];
        var listVisible = [];
        for (var i = 0; i < tableView.model.count; i++)
        {
            listNames.push(tableView.model.get(i).role);
            listVisible.push(true);
        }
        contextMetaManager.jointDisplayList(listNames, listVisible);
    }
}
