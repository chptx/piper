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

    minimumHeight : 200
    minimumWidth : 250
    //Component.onCompleted: setCurrentWindowSizeFixed()
    property int nb: 0;

    ColumnLayout
    {
        Layout.fillWidth: true
        anchors.fill : parent
        Layout.alignment: Qt.AlignTop
        anchors.centerIn: parent
        RowLayout
        {
            width:childrenRect.width
            Button
            {
                id: clearSelectionBtn
                text: "None"
                tooltip: "Clear Selection"
                onClicked: noneSelection();
            }

            Button
            {
                id: selectAllBtn
                text: "All"
                tooltip: "select all"
                onClicked: allSelection();
            }
            Button
            {
                id: invertSelectionBtn
                text: "Invert"
                tooltip: "Invert Selection"
                onClicked: invertSelection();
            }
            Button
            {
                id: refreshBtn
                text: "Refresh"
                tooltip: "Refreash"
                onClicked: tableView.getList();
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
                vals = contextMetaManager.getEntityList();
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
                    contextMetaManager.entityDisplay(1, listModel.get(index).role);
                }
                else
                {
                    contextMetaManager.entityDisplay(0, listModel.get(index).role);
                }
            }
            TableViewColumn
            {
                role: "role"
                title: "Entities"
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


        RowLayout {
            CheckBox
            {
                id: checkVisEnt
                text: qsTr("Visualize entities -    ")
                checked: contextVtkDisplay.IsDisplayModeActive(2)
                onClicked:
                {
                    if (checked)
                    {
                        contextMetaManager.setEntitiesOpacity(entityOpacity.value);
                        entityOpacity.enabled = true
                        contextMetaManager.setDisplayModeActive(2, true); // turn on entities
                    }
                    else
                    {
                        entityOpacity.enabled = false
                        contextMetaManager.setDisplayModeActive(2, false); // turn off entities
                    }
                }
            }
            Label{text:"opacity:"}
            SpinBox {
                id: entityOpacity
                enabled : contextVtkDisplay.IsDisplayModeActive(2)
                decimals: 2
                minimumValue: 0.00
                maximumValue: 1.00
                stepSize: 0.10
                value: 1.00
                onValueChanged: {
                    contextMetaManager.setEntitiesOpacity(entityOpacity.value);
                }
            }
        }

        RowLayout {
            CheckBox
            {
                id: checkVisFullModel
                text: qsTr("Visualize full Model - ")
                checked: contextVtkDisplay.IsDisplayModeActive(1)
                onClicked:
                {
                    if (checked)
                    {
                        contextMetaManager.setFullModelOpacity(fullModelOpacity.value);
                        fullModelOpacity.enabled = true
                        contextMetaManager.setDisplayModeActive(1, true); // turn on full mesh
                    }
                    else
                    {
                        fullModelOpacity.enabled = false
                        contextMetaManager.setDisplayModeActive(1, false); // turn off full mesh
                    }
                }
            }
            Label{text:"opacity:"}
            SpinBox {
                id: fullModelOpacity
                enabled : contextVtkDisplay.IsDisplayModeActive(1)
                decimals: 2
                minimumValue: 0.00
                maximumValue: 1.00
                stepSize: 0.10
                value: 1.00
                onValueChanged: {
                    contextMetaManager.setFullModelOpacity(fullModelOpacity.value);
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
                contextMetaManager.entityDisplay(0, listModel.get(i).role);
            }
            else
            {
                tableView.selection.select(i)
                contextMetaManager.entityDisplay(1, listModel.get(i).role);
            }
        }
    }

    function noneSelection()
    {
        tableView.selection.clear();
        for(var i=0;i<nb;i++)
        {
            contextMetaManager.entityDisplay(0, listModel.get(i).role);
        }
    }

    function allSelection()
    {
        tableView.selection.selectAll();
        for(var i=0;i<nb;i++)
        {
            contextMetaManager.entityDisplay(1, listModel.get(i).role);
        }
    }
}



//ModuleToolWindow
//{
//    id : root
//    title: "Entity Display Options"
//    property bool isInited: false
//    property int nb: 0;

//    function invertSelection()
//    {
//        for(var i=0;i<nb;i++)
//        {
//            if(tableView.selection.contains(i))
//            {
//                tableView.selection.deselect(i)
//                contextMetaManager.genericMetadataDisplay(0, listModel.get(i).role);
//            }
//            else
//            {
//                tableView.selection.select(i)
//                contextMetaManager.genericMetadataDisplay(1, listModel.get(i).role);
//            }
//        }
//    }

//    function noneSelection()
//    {
//        tableView.selection.clear();
//        for(var i=0;i<nb;i++)
//        {
//            contextMetaManager.genericMetadataDisplay(0, listModel.get(i).role);
//        }
//    }

//    function allSelection()
//    {
//        if (tableView.model.count > 0)
//        {
//            tableView.selection.selectAll();
//            tableView.focus = true;

//            for (var i = 0; i < nb; i++)
//            {
//                contextMetaManager.genericMetadataDisplay(1, listModel.get(i).role);
//            }
//        }
//    }

//    ColumnLayout
//    {
//        anchors.fill: parent

//        RowLayout
//        {
//            width:childrenRect.width
//            Button
//            {
//                id: clearSelectionBtn
//                text: "None"
//                tooltip: "Clear Selection"
//                onClicked: root.noneSelection();
//            }

//            Button
//            {
//                id: selectAllBtn
//                text: "All"
//                tooltip: "select all"
//                onClicked: root.allSelection();
//            }
//            Button
//            {
//                id: invertSelectionBtn
//                text: "Invert"
//                tooltip: "Invert Selection"
//                onClicked: root.invertSelection();
//            }
//            Button
//            {
//                id: refreshBtn
//                text: "Refresh"
//                tooltip: "Refreash"
//                onClicked: tableView.getList();
//            }
//        }
//        ListModel
//        {
//            id:listModel
//        }
//        TableView
//        {
//            id: tableView
//            Layout.minimumHeight: 100
//            Layout.fillHeight: true
//            Layout.fillWidth: true
//            clip: true
//            focus: false
//            headerVisible:true
//            selectionMode:SelectionMode.MultiSelection
//            model: listModel
//            property variant vals;
//            onRowCountChanged:
//            {
//                allSelection()
//            }
//            function getList()
//            {
//                listModel.clear();
//                nb = 0;
//                vals = contextMetaManager.getGenericMetadataList();
//                for(var i =0; i<vals.length; i++)
//                {
//                    listModel.append({role: vals[i]});
//                    nb++;
//                }
//            }
//            function toggleDisplay(index)
//            {
//                if(tableView.selection.contains(index))
//                {
//                    contextMetaManager.genericMetadataDisplay(1, listModel.get(index).role);
//                }
//                else
//                {
//                    contextMetaManager.genericMetadataDisplay(0, listModel.get(index).role);
//                }
//            }
//            TableViewColumn
//            {
//                role: "role"
//                title: "GenericMetadatas"
//            }
//            onClicked:toggleDisplay(row);

//            Component.onCompleted:
//            {
//                getList();
//            }
//            Connections{
//                target: context
//                onVisDataLoaded : {
//                    tableView.getList();
//                }
//            }
//        }


//        RowLayout {
//            CheckBox
//            {
//                id: checkVisEnt
//                text: qsTr("Visualize entities -    ")
//                checked: contextVtkDisplay.IsDisplayModeActive(2)
//                onClicked:
//                {
//                    if (checked)
//                    {
//                        contextMetaManager.setEntitiesOpacity(entityOpacity.value);
//                        entityOpacity.enabled = true
//                        contextMetaManager.setDisplayModeActive(2, true); // turn on entities
//                    }
//                    else
//                    {
//                        entityOpacity.enabled = false
//                        contextMetaManager.setDisplayModeActive(2, false); // turn off entities
//                    }
//                }
//            }
//            Label{text:"opacity:"}
//            SpinBox {
//                id: entityOpacity
//                enabled : contextVtkDisplay.IsDisplayModeActive(2)
//                decimals: 2
//                minimumValue: 0.00
//                maximumValue: 1.00
//                stepSize: 0.10
//                value: 1.00
//                onValueChanged: {
//                    contextMetaManager.setEntitiesOpacity(entityOpacity.value);
//                }
//            }
//        }
//        RowLayout {
//            CheckBox
//            {
//                id: checkVisFullModel
//                text: qsTr("Visualize full Model - ")
//                checked: contextVtkDisplay.IsDisplayModeActive(1)
//                onClicked:
//                {
//                    if (checked)
//                    {
//                        contextMetaManager.setFullModelOpacity(fullModelOpacity.value);
//                        fullModelOpacity.enabled = true
//                        contextMetaManager.setDisplayModeActive(1, true); // turn on full mesh
//                    }
//                    else
//                    {
//                        fullModelOpacity.enabled = false
//                        contextMetaManager.setDisplayModeActive(1, false); // turn off full mesh
//                    }
//                }
//            }
//            Label{text:"opacity:"}
//            SpinBox {
//                id: fullModelOpacity
//                enabled : contextVtkDisplay.IsDisplayModeActive(1)
//                decimals: 2
//                minimumValue: 0.00
//                maximumValue: 1.00
//                stepSize: 0.10
//                value: 1.00
//                onValueChanged: {
//                    contextMetaManager.setFullModelOpacity(fullModelOpacity.value);
//                }
//            }
//        }
//        Connections
//        {
//            target: contextVtkDisplay
//            onDisplayModeChanged:
//            {
//                fullModelOpacity.enabled = contextVtkDisplay.IsDisplayModeActive(1);
//                checkVisFullModel.checked = contextVtkDisplay.IsDisplayModeActive(1);
//                entityOpacity.enabled = contextVtkDisplay.IsDisplayModeActive(2);
//                checkVisEnt.checked = contextVtkDisplay.IsDisplayModeActive(2);
//            }
//        }
//    }

//    Connections {
//        target: context
//        onVisDataLoaded: {
//            entityBrowser.treeModel.updateEntityList();
//            entityBrowser.treeView.selection.selectAll();
//            isInited = true
//        }
//    }
//}
