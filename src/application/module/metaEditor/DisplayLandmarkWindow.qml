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
                    metaDisplay.landmarkDisplay(0, 'all', true);
                }
            }
            Button
            {
                text: "all"
                tooltip: "select all"
                onClicked:
                {
                    tableView.selection.selectAll();
                    metaDisplay.landmarkDisplay(1, 'all', true);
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
                vals = metaDisplay.getLandmarkList();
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
                    metaDisplay.landmarkDisplay(1, listModel.get(index).role);
                }
                else
                {
                    metaDisplay.landmarkDisplay(0, listModel.get(index).role);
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
        }
    }

    function invertSelection()
    {
        for(var i=0;i<nb_landmarks;i++){
            if(landmarksTableView.selection.contains(i)){
                landmarksTableView.selection.deselect(i)
                metaDisplay.landmarkDisplay(0, landmarksList.get(i).landmark, true);
                }
            else{
                landmarksTableView.selection.select(i)
                metaDisplay.landmarkDisplay(1, landmarksList.get(i).landmark, true);
            }
        }
    }
}
