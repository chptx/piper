import QtQuick 2.0
import QtQuick.Layouts 1.0
import Qt.labs.settings 1.0
import QtQuick.Controls 1.4
import QtQuick.Dialogs 1.1
import QtQml.Models 2.2

import AnatomicTreeModel 1.0
import AnatomyDB 1.0
import Piper 1.0

ColumnLayout
{
    property int selectMode : SelectionMode.MultiSelection
    property bool visualizeSelected : false // setting this to true will make the treeview toggle visibility of selected entities in the contextMetaManager
    property string defaultLandmark : "" // entity that will be selected upon (re)loading the data if single selection is turned on (selectMode == SelectionMode.SingleSelection
    property string treeViewTitle : "Name"
    property alias treeView : treeView
    property alias treeModel : landmarksTreeModel

    RowLayout
    {
        Layout.fillWidth: true
        visible: (selectMode != SelectionMode.SingleSelection && selectMode != SelectionMode.NoSelection) // make it visible only if it is possible to select more than one item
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
    }

    AnatomicTreeModel {
        id: landmarksTreeModel

        function  updateLandmarksList() {
            var regions = ["Head","Body_proper", "Right_upper_limb", "Left_upper_limb", "Right_lower_limb", "Left_lower_limb"]
            var ladnmarks = contextMetaManager.getLandmarkList();
            qdataList = regions.concat(ladnmarks);
        }       
    }
    SearchTree {
                id: searchTree

                Layout.fillWidth: true

                height: 30
                radius: 5

                treeModel: landmarksTreeModel
                treeView: treeView

                Component.onCompleted: this.forceActiveFocus()
            }
    TreeView {
        id: treeView

        Layout.fillWidth: true
        Layout.fillHeight : true

        model: landmarksTreeModel.model

        selectionMode: selectMode
        selection: ItemSelectionModel
        {
            model: landmarksTreeModel.model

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

            function selectSingleLandmark(landmarkName) {
                var list = model.getLeafIndexes()
                for (var i = 0; i < list.length; i++)
                {
                    if (model.data(list[i]) == qsTr(landmarkName))
                    {
                        setCurrentIndex(list[i], ItemSelectionModel.Select);
                        treeView.focus = true;
                        break;
                    }
                }
            }

            onSelectionChanged: {
                for (var i=0; i<selected.length; ++i) {
                    if (visualizeSelected)
                        contextMetaManager.landmarkDisplay(1, model.data(selected[i].topLeft), false);
                    // select children if any
                    var childrenIndexes = model.getChildrenIndexes(selected[i].topLeft, false);
                    for (var j=0; j<childrenIndexes.length; ++j)
                        select(childrenIndexes[j], ItemSelectionModel.Select);
                }
                for (var i=0; i<deselected.length; ++i) {
                    if (visualizeSelected)
                        contextMetaManager.landmarkDisplay(0, model.data(deselected[i].topLeft), false);
                    var childrenIndexes = model.getChildrenIndexes(deselected[i].topLeft, false);
                    for (var j=0; j<childrenIndexes.length; ++j)
                        select(childrenIndexes[j], ItemSelectionModel.Deselect);
                }
            }
        }
            
//        Connections
//        {
//            target: context
//            onVisDataLoaded : {
//                landmarksTreeModel.updateLandmarksList();
//                if (selectMode != SelectionMode.SingleSelection && selectMode != SelectionMode.NoSelection)
//                    treeView.selection.selectAll();
//                else if (selectMode == SelectionMode.SingleSelection)
//                    treeView.selection.selectSingleLandmark(defaultLandmark);
//            }
//        }

        itemDelegate: Label {
            font.bold: searchTree.matchIndex(styleData.index)
            text: styleData.value
        }

        TableViewColumn {
                role: "Name"
                title: treeViewTitle
        }
    }
}
