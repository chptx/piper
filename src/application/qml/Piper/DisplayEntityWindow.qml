import QtQuick 2.0
import QtQuick.Layouts 1.0
import Qt.labs.settings 1.0
import QtQuick.Controls 1.4
import QtQuick.Dialogs 1.1

import Piper 1.0

ModuleToolWindow 
{
    title: "Entity Display Options"
    
    property int nb: 0;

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
            onRowCountChanged:          //Every time the nb of elements in the list change
            {
                allSelection();
            }
            function getList()
            {
                vals = contextMetaManager.getEntityList();
                for(var i =0; i<vals.length; i++)
                {
                    listModel.append({role: vals[i]});
                    nb++;
                }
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
            }
            Connections
            {
                target: context
                onEntityVisLoaded: 
                {
                    tableView.getList();
                }
            }
        }

        /*
         * START anatomical tree
         */

        AnatomicTreeModel {
            id: entityTreeModel
        }
        TreeView {
            id: treeView
//                title: "treeView"

            anchors.fill : parent

            TableViewColumn {
                 role: "Name"
                 title: "Name"
                 width: 300
             }


            model: entityTreeModel.model

            //replace with a list of indexes that match the search component
            itemDelegate: Component {
                             Text{
                                  id: delText
                                  text: styleData.value
                                  verticalAlignment: Text.AlignVCenter
                                  font.pointSize: 10
                                  //We choosed to bolden the words matching the searchComponent text
                                  font.bold: searchComponent.matchIndex(styleData.index)
                                 }
                         }

            function expandAncestors(index) {
                var parent = this.model.parent(index)
//                    console.log("item ", anatomicTree.getListValue(index), " has parent ", anatomicTree.getListValue(parent) )
                if((parent) && (modelTree.getListValue(parent) !== "")){ //if index has a parent
                    this.expandAncestors(parent) //expansion of the parent
                    this.expand(parent) //expansion of the parent
                }
            }

            function scrollTo(index){
                expandAncestors(index)

                var child = index
                var parent = model.parent(child)
                var i = 0

                while((parent) && (modelTree.getListValue(parent) !== "")){
                    child = parent
                    parent = model.parent(child)
                    i ++
                }
                var row = model.rowInParent(child)
                this.positionViewAtRow(row,ListView.Beginning)
            }

            function positionViewAtRow(row, mode) {
                __listView.positionViewAtIndex(row, mode)
            }
        }
    }

    /*
     * END anatomical tree
     */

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
        tableView.focus = true;
        for(var i=0;i<nb;i++)
        {
            contextMetaManager.entityDisplay(1, listModel.get(i).role);
        }
    }
}
