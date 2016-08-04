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
    title: "Entity Display Options"
    property bool isInited: false
    EntityTreeBrowser
    {
        anchors.fill: parent
        id: entityBrowser
        visualizeSelected : true
    }

    function initialize() {
        if (!isInited)
        {
            entityBrowser.treeModel.updateEntityList();
            entityBrowser.treeView.selection.selectAll();
            isInited = true
        }
    }

    Connections {
        target: context
        onEntityVisLoaded: {
            entityBrowser.treeModel.updateEntityList();
            entityBrowser.treeView.selection.selectAll();
        }
    }
}
