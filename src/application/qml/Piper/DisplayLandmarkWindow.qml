import QtQuick 2.0
import QtQuick.Layouts 1.0
import Qt.labs.settings 1.0
import QtQuick 2.0
import QtQuick.Layouts 1.0
import Qt.labs.settings 1.0
import QtQuick.Controls 1.4
import QtQuick.Dialogs 1.1
import QtQml.Models 2.2

import AnatomicTreeModel 1.0
import Piper 1.0

ModuleToolWindow 
{
    title: "Landmark Display Options"
    property bool isInited: false

    ColumnLayout
    {
        anchors.fill: parent
        LandmarksTreeBrowser
        {
            anchors.fill: parent
            id: landmarkBrowser
            visualizeSelected : true
        } 
    }

    function initialize() {
        if (!isInited)
        {
            landmarkBrowser.treeModel.updateLandmarksList();
            landmarkBrowser.treeView.selection.selectAll();
            isInited = true
        }
    }

    Connections {
        target: context
        onVisDataLoaded: {
            landmarkBrowser.treeModel.updateLandmarksList();
            landmarkBrowser.treeView.selection.selectAll();
            isInited = true
        }
    }
}
