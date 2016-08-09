import QtQuick 2.3
import QtQuick.Controls 1.4
import QtQuick.Layouts 1.2
import QtQuick.Dialogs 1.2
import Piper 1.0
import piper.meshOptimizing 1.0
import QtQml.Models 2.2

GroupBox 
{
    title: "Select baseline model"
    property MeshOptimizing myMeshoptimizing

    ColumnLayout
    {
        anchors.fill: parent
        anchors.margins : 10

        Button
        {
            Layout.fillWidth : true
            id: loadOriginalMesh
            action : loadOriginalMeshAction
        } // Button
        Label
        {
            text: "OR"
            font.bold: true
            anchors.horizontalCenter : parent.horizontalCenter
        }
        Button
        {
            Layout.fillWidth : true
            id: loadHistoryMesh
            action : loadHistoryMeshAction
        } // Button
        Label
        {
            text: "Currently chosen model: "
        }
        Label
        {
            id: baseModelName
            text: "none"
            font.bold: true
        }
    }

    Action{
        id: loadOriginalMeshAction
        text : qsTr("Load the baseline model from file")
        shortcut : StandardKey.Refresh
        onTriggered : openDialog.open()
    }
    FileDialog{
        id: openDialog
        title : qsTr("Load the model before deformation")
        nameFilters : ["Piper model files (*.pmd)"]
        onAccepted : {
            myMeshoptimizing.loadOriginalMesh(openDialog.fileUrl)
            baseModelName.text = openDialog.fileUrl
        }
    }
    Action{
        id: loadHistoryMeshAction
        enabled : !context.isBusy && context.hasModel
        text : qsTr("Choose the baseline model from current Model History")
        shortcut : StandardKey.Refresh
        onTriggered : loadHistoryDialog.open()
    }
    Dialog{
        id: loadHistoryDialog
        title : qsTr("Choose baseline Model History")
        standardButtons: StandardButton.Ok | StandardButton.Cancel
        ListModel
        {
            id:listModel
        }
        TableView
        {
            anchors.right: parent.right
            anchors.left : parent.left
            id: tableView
            selectionMode : SelectionMode.SingleSelection
            model: listModel
            TableViewColumn
            {
                role: "role"
                title: "Model History"
            }
        }
        onVisibleChanged:
        {
            if (visible)
            {
                listModel.clear()
                var historyList = context.historylist;
                for (var i = 0; i < historyList.length; i++)
                {
                    listModel.append({ role: historyList[i] });
                }
            }
        }
        onAccepted : 
        {
            tableView.selection.forEach(function(rowIndex) { baseModelName.text = listModel.get(rowIndex).role })
            // TODO load the model from history based on the baseModelName.text name
        }
    }
}
