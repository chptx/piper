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
    signal baseModelChanged();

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
            id: baseModelNameLabel
            text : myMeshoptimizing.origModelName
            font.bold: true
        }
    }

    Connections
    {
        target: myMeshoptimizing
        onOrigModelNameChanged:
        {
            baseModelNameLabel.text = myMeshoptimizing.origModelName
            baseModelChanged()
        }
    }

    Action{
        id: loadOriginalMeshAction
        text : qsTr("Load the baseline model from file")
        onTriggered : openDialog.open()
    }
    FileDialog{
        id: openDialog
        title : qsTr("Load the model before deformation")
        nameFilters : ["Piper model files (*.pmd)"]
        onAccepted : {
            myMeshoptimizing.loadBaselineMeshFromFile(openDialog.fileUrl)
        }
    }
    Action{
        id: loadHistoryMeshAction
        enabled : !context.isBusy && context.hasModel
        text : qsTr("Choose the baseline model from current Model History")
        onTriggered :
        {
            loadHistoryDialog.loadList()
            console.log("list loaded")
            loadHistoryDialog.open()
        }
    }
    Dialog
    {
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
                title: "Model History"
                role : "role"
            }
        }
        function loadList()
        {
            tableView.selection.clear()
            listModel.clear()
            var historyList = context.getHistoryList();
            var len = historyList.length;
            for (var i = 0; i < len; i++)
            {
                listModel.append({role: historyList[i]});
            }
        }
        onAccepted : 
        {
            tableView.selection.forEach(function(rowIndex) { myMeshoptimizing.loadBaselineMeshFromHistory(listModel.get(rowIndex).role)  }) 
        }
    }
}
