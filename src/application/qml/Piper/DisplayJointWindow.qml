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
            function toggleDisplay(index)
            {
                if(tableView.selection.contains(index))
                {
                    contextMetaManager.jointDisplay(1, listModel.get(index).role);
                }
                else
                {
                    contextMetaManager.jointDisplay(0, listModel.get(index).role);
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
            onClicked:toggleDisplay(row);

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
        for(var i=0;i<nb;i++)
        {
            if(tableView.selection.contains(i))
            {
                tableView.selection.deselect(i)
                contextMetaManager.jointDisplay(0, listModel.get(i).role);
            }
            else
            {
                tableView.selection.select(i)
                contextMetaManager.jointDisplay(1, listModel.get(i).role);
            }
        }
    }

    function noneSelection()
    {
        tableView.selection.clear();
        for(var i=0;i<nb;i++)
        {
            contextMetaManager.jointDisplay(0, listModel.get(i).role);
        }
    }

    function allSelection()
    {
        tableView.selection.selectAll();
        tableView.focus = true;
        for(var i=0;i<nb;i++)
        {
            contextMetaManager.jointDisplay(1, listModel.get(i).role);
        }
    }
}
