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

    SearchTree{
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

        onGotoCurrent: console.log(this.current().name , " is current index")
    }


    AnatomicTreeModel {
        id: entityTreeModel

        function  updateEntityList() {
            var regions = ["Head","Body_proper", "Neck", "Trunk", "Right_upper_limb", "Left_upper_limb", "Right_lower_limb", "Left_lower_limb"]
//            var entities = ["Left_femur", "Left_tibia", "Pelvis"] // crash on unknown entity
            var entities = ["Skull","Left_fibula","Right_fibula", "Left_clavicle","Left_femur", "Left_tibia","Right_femur", "Right_tibia",
                            "Pelvic_skeleton","C1","C2","C3","C4","C5","C6","T6","L3"];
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
                    select(allIndexes[i], 2); // could not find SelectionFlags enum defined in qml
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

        TableViewColumn {
             role: "Name"
             title: "Name"
        }

        function positionViewAtRow(row, mode) {
            __listView.positionViewAtIndex(row, mode)
        }

    }

    Component.onCompleted: {
        treeView.selection.selectAll();
    }

}
