import QtQuick 2.3
import QtQuick.Controls 1.4
import QtQuick.Layouts 1.2
import QtQuick.Dialogs 1.1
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
            text: "Use history mesh"
        } // Button        
    }

    Action{
        id: loadOriginalMeshAction
        text : qsTr("Load the model before deformation")
        shortcut : StandardKey.Refresh
        onTriggered : openDialog.open()
    }
    FileDialog{
        id: openDialog
        title : qsTr("Load the model before deformation")
        nameFilters : ["Piper model files (*.pmd)"]
        onAccepted : {
            myMeshoptimizingSurfSmooth.loadOriginalMesh(openDialog.fileUrl)
        }
    }
}
























