import QtQuick 2.4
import QtQuick.Controls 1.4
import QtQml.Models 2.2

import AnatomicTreeModel 1.0
import AnatomyDB 1.0


ApplicationWindow {
    id: mainWindow
    visible: true
    width: 640
    height: 480

    SearchTree {
        id: searchTree

        anchors.right: parent.right
        anchors.left: parent.left
        anchors.top: parent.top
        anchors.margins: 5

        height: 30
        radius: 5
        color: "transparent"

        treeModel: entityTreeModel
        treeView: treeView

        Component.onCompleted: this.forceActiveFocus()

        onGotoCurrent: console.log(this.getCurrent().name , " is current index")
    }

    AnatomicTreeModel {
        id: entityTreeModel

        function  updateEntityList() {
            var regions = ["Head","Body_proper", "Neck", "Trunk", "Right_upper_limb", "Left_upper_limb", "Right_lower_limb", "Left_lower_limb"]
//            var entities = ["Left_femur", "Left_tibia", "Pelvis"] // crash on unknown entity
            var entities = ["Skull", "Atlas","Left_fibula","Right_fibula", "Left_clavicle","Left_femur", "Left_tibia","Right_femur", "Right_tibia",
                            "Pelvic_skeleton","C2","C3","C4","C5","C6","T6","L3"];
            qdataList = regions.concat(entities);
        }

        Component.onCompleted: { updateEntityList(); }
    }

    TreeView {
        id: treeView

        anchors.top:searchTree.bottom
        anchors.right: parent.right
        anchors.left: parent.left
        anchors.bottom: parent.bottom

        z:-1

        model: entityTreeModel.model

        selectionMode: SelectionMode.MultiSelection
        selection: ItemSelectionModel {
            model: entityTreeModel.model

            function selectAll() {
                var allIndexes=model.getAllIndexes();
                for (var i=0; i<allIndexes.length; ++i)
                    select(allIndexes[i], ItemSelectionModel.Select);
            }

            onSelectionChanged: {
                for (var i=0; i<selected.length; ++i) {
                    // select children if any
                    var childrenIndexes = model.getChildrenIndexes(selected[i].topLeft, false);
                    for (var j=0; j<childrenIndexes.length; ++j)
                        select(childrenIndexes[j], ItemSelectionModel.Select);
                }

                for (var i=0; i<deselected.length; ++i) {
                    // deselect children if any
                    var childrenIndexes = model.getChildrenIndexes(deselected[i].topLeft, false);
                    for (var j=0; j<childrenIndexes.length; ++j)
                        select(childrenIndexes[j], ItemSelectionModel.Deselect);
                }
            }
        }

//        rowDelegate: Rectangle {
// how to get row index without the parent ??
// same pb as in https://forum.qt.io/topic/60609/get-qmodelindex-from-treeview-rowdelegate/2
// no solution...
//            id: highlightMatch
//            width: parent.width
//            height: parent.height
//            border.width: styleData.selected && searchTree.matchIndex(styleData.row) ? 2 : 0
//            border.color: styleData.selected && searchTree.matchIndex(styleData.row) ? "yellow" : "transparent"
//            color: styleData.selected ? "steelblue" : (searchTree.matchIndex(styleData.row) ? "yellow" : "transparent")
//        }

         itemDelegate: Label {
             font.bold: searchTree.matchIndex(styleData.index)
             text: styleData.value
         }

        TableViewColumn {
             role: "Name"
             title: "Name"
        }
    }

    Component.onCompleted: {
        treeView.selection.selectAll();
    }

}
