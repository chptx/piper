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
                    tableView.selection.selectAll();
                    contextMetaManager.landmarkDisplay(true, 'all', false);
                }
            }
            Button
            {
                text: "invert"
                tooltip: "invert selection"
                onClicked:
                {
                    invertLandmarksSelection()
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
                vals = contextMetaManager.getLandmarkList();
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
        for(var i=0;i<nb_landmarks;i++){
            if(landmarksTableView.selection.contains(i)){
                landmarksTableView.selection.deselect(i)
                contextMetaManager.landmarkDisplay(false, landmarksList.get(i).landmark, false);
                }
            else{
                landmarksTableView.selection.select(i)
                contextMetaManager.landmarkDisplay(true, landmarksList.get(i).landmark, false);
            }
        }
    }
}
