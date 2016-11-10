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
    id:root
    property int selectMode : SelectionMode.SingleSelection
    property int nbSelected : 0
    property var itemSelected : []
    property var indexNewList: 0
    property bool visualizeSelected : false // setting this to true will make the treeview toggle visibility of selected entities in the contextMetaManager
    property string defaultEntity : "" // entity that will be selected upon (re)loading the data if single selection is turned on (selectMode == SelectionMode.SingleSelection
    property string treeViewTitle : "Name"
    property alias treeView : treeView
    property alias searchTree : searchTree
    property alias selectionButtons : selectionButtons
    property alias treeModel : entityTreeModel

    property bool display:true

    property string database : ""

    property var anatomyDBEntities : []
    property var ansurEntities : []

    onSelectModeChanged: {
        //if(selectMode==SelectionMode.MultiSelection)
            //itemSelectionModel.model = entityTreeModel.model
    }


    onDatabaseChanged: {
        if(root.database=="AnatomyDB"){
            //itemSelectionModel.model = NULL
            if(anatomyDBEntities.length===0)
                entityTreeModel.updateEntityList()
            //treeModel = entityTreeModel
            treeView.model = entityTreeModel.model
            itemSelectionModel.model = entityTreeModel.model
            searchTree.treeModel = entityTreeModel
        }else if(root.database=="Ansur" || root.database=="None" ){
            if(ansurEntities.length===0)
                entityTreeModel2.updateEntityList()
            //treeModel = entityTreeModel2
            treeView.model = entityTreeModel2.model
            itemSelectionModel.model = entityTreeModel2.model
            searchTree.treeModel = entityTreeModel2
        }

    }




    RowLayout
    {
        id : selectionButtons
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

        function  updateEntityList(entities)
        {
            var regions = []
            var entities
            if(root.display==true){
                regions = ["Head","Body_proper", "Right_upper_limb", "Left_upper_limb", "Right_lower_limb", "Left_lower_limb"]
                entities = contextMetaManager.getEntityList()

            }
            else{
                regions = []
                if(root.database=="AnatomyDB"){
                    busyIndicator.running = true
                    if(root.anatomyDBEntities.length === 0){

                        root.anatomyDBEntities = contextMetaManager.getAnatomyDBEntityList()

                    }
                    entities = root.anatomyDBEntities
                    busyIndicator.running = false
                }
                if(root.database=="Ansur")
                    entities = [ ];
                if(root.database=="none")
                    entities = [ ];
            }
            qdataList = regions.concat(entities);


        } 

        function  updateTreeWithCustomList(dataList) 
        {
            qdataList = dataList;
        } 
        
     
    }

    ItemSelectionModel{
                id:itemSelectionModel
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
                    //DESELECTION
                    for (var i=0; i<deselected.length; ++i)
                    {
                        if (visualizeSelected)
                            contextMetaManager.entityDisplay(0, model.data(deselected[i].topLeft));
                        var childrenIndexes = model.getChildrenIndexes(deselected[i].topLeft, false);
                        for (var j=0; j<childrenIndexes.length; ++j)
                            select(childrenIndexes[j], ItemSelectionModel.Deselect);

                        for(var u =0; u<nbSelected; ++u)
                        {
                            if(model.data(deselected[i].topLeft) == itemSelected[u])
                                    itemSelected[u] = "";
                        }
                    }
                }
            }

        AnatomicTreeModel {
            id: entityTreeModel2

            function  updateEntityList(entities)
            {
                var regions = []
                var entities
                if(display==true){
                    regions = ["Head","Body_proper", "Right_upper_limb", "Left_upper_limb", "Right_lower_limb", "Left_lower_limb"]
                    entities = contextMetaManager.getEntityList()

                }
                else{
                    regions = []
                    if(root.database=="AnatomyDB"){
                        busyIndicator.running = true
                        if(root.anatomyDBEntities.length === 0){

                            root.anatomyDBEntities = contextMetaManager.getAnatomyDBEntityList()

                        }
                        entities = root.anatomyDBEntities
                        busyIndicator.running = false
                    }
                    if(root.database=="Ansur")
                        entities = [ ];
                    if(root.database=="none")
                        entities = [ ];
                }
                qdataList = regions.concat(entities);


            }

            function  updateTreeWithCustomList(dataList)
            {
                qdataList = dataList;
            }


        }



    SearchTree 
    {
        id: searchTree

        Layout.fillWidth: true

        treeModel: entityTreeModel
        treeView: treeView

        displayNavigationArrows : false
        useButtonForSearching: true

        Component.onCompleted: this.forceActiveFocus()
    }

    TreeView 
    {
        id: treeView

        Layout.fillWidth: true
        Layout.fillHeight : true

        model: entityTreeModel.model


        selectionMode: selectMode

        selection:itemSelectionModel


        Connections
        {
            target: context
            onModelChanged : {
                // reset selection
                nbSelected = 0;
                itemSelected = [];
                entityTreeModel.updateEntityList();
                if (selectMode === SelectionMode.SingleSelection || defaultEntity !== "")
                    treeView.selection.selectSingleEntity(defaultEntity);
                else if (selectMode !== SelectionMode.SingleSelection && selectMode !== SelectionMode.NoSelection)
                    treeView.selection.selectAll();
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
        entityTreeModel.updateTreeWithCustomList(dataList);
    }

    function getSelectedItems()
    {
        return itemSelected;
    }

    AnatomicTreeModel 
    {
        id:myAnatomicTreeModel
    }
}
