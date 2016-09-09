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
    property int nbSelected : 0
    property var itemSelected : []
    property var listeFinale: []
    property var indexNewList: 0
    property bool visualizeSelected : false // setting this to true will make the treeview toggle visibility of selected entities in the contextMetaManager
    property string defaultEntity : "" // entity that will be selected upon (re)loading the data if single selection is turned on (selectMode == SelectionMode.SingleSelection
    property string treeViewTitle : "Name"
    property alias treeView : treeView
    property alias treeModel : entityTreeModel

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
        id: entityTreeModel

        function  updateEntityList() 
        {
            var regions = ["Head","Body_proper", "Right_upper_limb", "Left_upper_limb", "Right_lower_limb", "Left_lower_limb"]
            var entities = contextMetaManager.getEntityList();
            qdataList = regions.concat(entities);
        } 

        function  updateListWithCustomList(dataList) 
        {
            qdataList = dataList;
        } 
        
     
    }
    SearchTree {
                id: searchTree

                Layout.fillWidth: true

                height: 30
                radius: 5

                treeModel: entityTreeModel
                treeView: treeView

                Component.onCompleted: this.forceActiveFocus()
            }
    TreeView {
        id: treeView

        Layout.fillWidth: true
        Layout.fillHeight : true

        model: entityTreeModel.model



       

        selectionMode: selectMode
        selection: ItemSelectionModel
        {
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


            function selectSingleEntity(entityName) {
                var list = model.getLeafIndexes()
                for (var i = 0; i < list.length; i++)
                {
                    if (model.data(list[i]) == qsTr(entityName))
                    {
                        setCurrentIndex(list[i], ItemSelectionModel.Select);
                        treeView.focus = true;
                        break;
                    }
                }
            }
            
            onSelectionChanged: 
            {
                
                //property list<string> items;
                //SELECTION
                for (var i=0; i<selected.length; ++i) 
                {
                    if (visualizeSelected)
                        contextMetaManager.entityDisplay(1, model.data(selected[i].topLeft));
                    // select children if any
                    var childrenIndexes = model.getChildrenIndexes(selected[i].topLeft, false);
                    for (var j=0; j<childrenIndexes.length; ++j)
                        select(childrenIndexes[j], ItemSelectionModel.Select);

                    itemSelected[nbSelected] = model.data(selected[i].topLeft);
                    nbSelected++;
                }
                //itemSelected = model.data(selected);
                //DESELECTION
                for (var i=0; i<deselected.length; ++i) 
                {
                                                  


                    //itemSelected[nbSelected] = "";
                    //itemSelected2.removeAt(i);
                    if (visualizeSelected)
                        contextMetaManager.entityDisplay(0, model.data(deselected[i].topLeft));
                    var childrenIndexes = model.getChildrenIndexes(deselected[i].topLeft, false);
                    for (var j=0; j<childrenIndexes.length; ++j)
                        select(childrenIndexes[j], ItemSelectionModel.Deselect);


                    for(var u =0; u<nbSelected; ++u){
                        if(model.data(deselected[i].topLeft) == itemSelected[u])
                                itemSelected[u] = "";
                    }
                    nbSelected--;
                  
                }
            }
        }


            
        Connections
        {
            target: context
            onModelChanged : {
                entityTreeModel.updateEntityList();
                if (selectMode != SelectionMode.SingleSelection && selectMode != SelectionMode.NoSelection)
                    treeView.selection.selectAll();
                else if (selectMode == SelectionMode.SingleSelection)
                    treeView.selection.selectSingleEntity(defaultEntity);
            }
        }



        itemDelegate: Label {
            font.bold: searchTree.matchIndex(styleData.index)
            text: styleData.value
        }

        TableViewColumn {
                role: "Name"
                title: treeViewTitle
            }
        }

    function setDataList(dataList)
    {
        entityTreeModel.updateListWithCustomList(dataList);
    }

    function getSelectedItems()
    {
        /*
        listeFinale = [];
        indexNewList = 0;
        for(var p=0; p<nbSelected; ++p)
        {
            if(itemSelected[p]!= "")
            {
                listeFinale[indexNewList] = itemSelected[p];
                ++indexNewList;
                 if(p == nbSelected-1)
                 {
                    //listeFinale[indexNewList] = itemSelected[p];
                 }
            }
        }
        */
        return itemSelected;
    }
   

    AnatomicTreeModel 
    {
        id:myAnatomicTreeModel
    }
}
