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

    ColumnLayout
    {
        anchors.fill: parent
        RowLayout
        {
            Layout.fillWidth: true
            Button
            {
                id: clearSelectionBtn
                text: "None"
                tooltip: "Clear Selection"
                onClicked: treeView.selection.clear()
            }
            Button
            {
                id: selectAllBtn
                text: "All"
                tooltip: "select all"
                onClicked: treeView.selection.selectAll()
            }
            Button
            {
                id: invertSelectionBtn
                text: "Invert"
                tooltip: "Invert Selection"
                onClicked: treeView.selection.invertSelection()
            }
            Button
            {
                id: refreshBtn
                text: "Refresh"
                tooltip: "Refresh List"
                onClicked: {
                    listModel.clear();
                    tableView.getList();
                }
            }
        }

        AnatomicTreeModel {
            id: entityTreeModel

            function  updateEntityList() {
                var regions = ["Head","Body_proper", "Right_upper_limb", "Left_upper_limb", "Right_lower_limb", "Left_lower_limb"]
                var entities = contextMetaManager.getEntityList();
                qdataList = regions.concat(entities);
            }       
        }
        TreeView {
            id: treeView

            Layout.fillWidth: true
            Layout.fillHeight: true

            model: entityTreeModel.model

            selectionMode: SelectionMode.MultiSelection
            selection: ItemSelectionModel {
                model: entityTreeModel.model

                function selectAll() {
                    var allIndexes=model.getAllIndexes();
                    for (var i=0; i<allIndexes.length; ++i)
                        select(allIndexes[i], ItemSelectionModel.Select);
                }

                function invertSelection() {
                    var allIndexes = model.getLeafIndexes(); // only toggle if it is a leaf - toggling parents will select/deselect all children making the button useless
                    for (var i=0; i<allIndexes.length; ++i) {
                        select(allIndexes[i], ItemSelectionModel.Toggle);
                    }
                }

                onSelectionChanged: {
                    for (var i=0; i<selected.length; ++i) {
                        contextMetaManager.entityDisplay(1, model.data(selected[i].topLeft));
                        // select children if any
                        var childrenIndexes = model.getChildrenIndexes(selected[i].topLeft, false);
                        for (var j=0; j<childrenIndexes.length; ++j)
                            select(childrenIndexes[j], ItemSelectionModel.Select);
                    }
                    for (var i=0; i<deselected.length; ++i) {
                        contextMetaManager.entityDisplay(0, model.data(deselected[i].topLeft));
                        var childrenIndexes = model.getChildrenIndexes(deselected[i].topLeft, false);
                        for (var j=0; j<childrenIndexes.length; ++j)
                            select(childrenIndexes[j], ItemSelectionModel.Deselect);
                    }
                }
            }

            TableViewColumn {
                 role: "Name"
                 title: "Name"
            }

        }
    }

    Component.onCompleted: {
        entityTreeModel.updateEntityList();
        treeView.selection.selectAll();
    }
    Connections {
        target: context
        onEntityVisLoaded: {
            entityTreeModel.updateEntityList();
            treeView.selection.selectAll();
        }
    }
}
