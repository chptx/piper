import QtQuick 2.0
import QtQuick.Layouts 1.0
import Qt.labs.settings 1.0
import QtQuick.Controls 1.4
import QtQuick.Dialogs 1.1

import Piper 1.0
import AnatomicTreeModel 1.0
import AnatomyDB 1.0

ModuleToolWindow
{
    title: "Entity Editor"
    id: entityEditor

    minimumHeight : 350
    minimumWidth : 250

    property int nb: 0;
    property string selectedNode
    property variant selectedList
    property  variant map
    property variant selectedObject
    property string newName //: entityBrowser.searchTree.searchText

    property string create: ""

    onCreateChanged: {
            entityName.text = create
    }

    
    ListModel{
        id:anatomyEntityList
    }

//    SplitView {
//        id : splitView
//        anchors.fill: parent
//        orientation: Qt.Horizontal

        GroupBox{
            title: "Create A New Entity"

            ColumnLayout{
                width: parent.width
                Layout.fillHeight: true


                TextField
                {
                    id:entityName;
                    placeholderText: qsTr("Entity Name")
                    Layout.row: 0
                    Layout.column : 0
                }


//                RowLayout{
//                    Label
//                    {
//                        text: "Select Database : "
//                    }
//                    ComboBox {
//                        width: parent.width
//                        model: [ "None", "Anatomy DB",  "Ansur"]
//                        onCurrentTextChanged:  {
//                            switch(currentText){
//                                case "Anatomy DB":
//                                    dbDescription.message = "Use Anatomy DB for seraching a name for a new landmark";
//                                    entityBrowser.database = "AnatomyDB"
//                                    entityBrowser.treeViewTitle = "Anatomy DB Entities"
//                                    entityBrowser.treeView.visible = false
//                                    break;

//                                case "Ansur":
//                                    dbDescription.message = "Use Ansur DB for seraching a name for a new landmark";
//                                    entityBrowser.database = "Ansur"
//                                    entityBrowser.treeViewTitle = "Ansur DB Entities"
//                                    entityBrowser.treeView.visible = false
//                                    break;

//                               case "None":
//                                    dbDescription.message = "Disable searching";
//                                    entityBrowser.database = "none"
//                                    entityBrowser.treeView.visible = false
//                                    break;

//                            }
//                        }
//                    }

//                    Button{
//                        id:dbDescription
//                        property string message: ""
//                        iconSource:  "qrc:///icon/information-icon.png"
//                        onClicked: {
//                             messageDialog.text =  dbDescription.message
//                             messageDialog.visible = true
//                        }
//                    }


//                }



//                             EntityTreeBrowser{
//                                 id: entityBrowser
//                                 visualizeSelected:false
//                                 display:false
//                             }







           GroupBox{
               title: "Pickers"
//               z:-1
               ColumnLayout{                   
                   RowLayout{
                      visible: false
                      ExclusiveGroup { id: radio2 }
                              RadioButton {
                                  text: "Select elements interactively"
                                  checked: true
                                  exclusiveGroup: radio2
                                  onClicked: {
                                      entitiesByGroup.visible = false
                                      entitySelectionArea.visible = false
                                      entityByElements.visible = true
                                  }
                              }
                              RadioButton {
                                  visible: false
                                  id:addGroupOfEntities
                                  text: "Form a Group of entities"
                                  exclusiveGroup: radio2
                                   property int count

                                  function buildTree(){
                                       objModel.clear()
                                       count = 0
                                       var node =  entityEditor.map["Root"]
                                       if (entityEditor.map[node] != null) {
                                           var mapdata = '';
                                           for (var prop  in entityEditor.map) {
                                             mapdata += prop + ' : ' + entityEditor.map[prop]+' No of Children = '+entityEditor.map[prop].length+';\n';
                                             console.log( mapdata )
                                             mapdata= ''
                                           }
                                           console.log("\n##########################################\n")
                                           objModel.append({role: qsTr(node), "level": 0, "subNode": [], "childCount": entityEditor.map[node].length, "selected":false, "id":0, "parent_id":0})
                                           var parentNode = objModel.get(0)
                                           //console.log(parentNode.role+"\t Level = "+parentNode.level+"\t child count = "+parentNode.childCount)
                                           var i=0
                                           for(i; i<entityEditor.map[node].length ; i++) {
                                               console.log(entityEditor.map[node][i])
                                               addNode( parentNode , qsTr(entityEditor.map[node][i]) , 1, i )
                                           }
                                       }
                                   }

                                  function addNode( parentNode , node , level , position ){
                                      //console.log(node)
                                      var childCount
                                      //console.log("Leaf Node")
                                      if(map[node]==null){
                                          //console.log("Leaf Node")
                                          childCount = 0
                                      }
                                      else
                                          childCount = map[node].length
                                      parentNode.subNode.append({role: qsTr(node), "level": level, "subNode": [], "childCount":childCount , "selected":false, "id":++count, "parent_id":parentNode.id})
                                      var current = parentNode.subNode.get(position)
                                      //console.log(current.role+"\t Level = "+current.level+"\t child count = "+current.childCount)
                                      var i=0
                                      for(i; i<childCount ; i++) {
                                          //console.log(map[node][i])
                                          addNode( current , qsTr(map[node][i]) , level+1 ,i )
                                      }

                                  }


                                  onClicked: {
                                      entityByElements.visible = false
                                      entitiesByGroup.visible = true
                                      entitySelectionArea.visible = true
                                      entityEditor.selectedList= []
                                      displaySelectedList.text = ""
                                      entityEditor.map = {"Root":"Entities", "Entities":["Predefined","Group of entities"]}
                                      entityEditor.map["Predefined"] = contextMetaManager.getEntityList();
                                      entityEditor.map["Group of entities"] = []
                                      buildTree()
                                      adjustWindowSizeToContent(20, 20)
                                  }
                              }

                   }
                   ColumnLayout{
                       id: entityByElements
                       GridLayout
                       {
                           id: pickerButtons
                           Label
                           {
                               Layout.alignment: Qt.AlignVCenter | Qt.AlignHCenter
                               text: "Entity"
                               Layout.row: 0
                               Layout.column: 1

                           }
                           Label
                           {
                               Layout.alignment: Qt.AlignVCenter | Qt.AlignHCenter
                               text: "Element"
                               Layout.row: 0
                               Layout.column: 2

                           }
                           Label
                           {
                               Layout.alignment: Qt.AlignVCenter | Qt.AlignHCenter
                               text: "Single Pick"
                               Layout.row: 1
                               Layout.column: 0
                           }
                           Label
                           {
                               Layout.alignment: Qt.AlignVCenter | Qt.AlignHCenter
                               text: "Rubber Band"
                               Layout.row: 2
                               Layout.column: 0
                           }
                           Label
                           {
                               Layout.alignment: Qt.AlignVCenter | Qt.AlignHCenter
                               text: "Box"
                               Layout.row: 3
                               Layout.column: 0
                           }
                           Button
                           {
                               Layout.alignment: Qt.AlignVCenter | Qt.AlignHCenter
                               Layout.row: 1
                               Layout.column : 1
                               tooltip: "Entity Picker"
                               checkable: true
                               iconSource: "qrc:///icon/picker-entity.png"
                               onClicked:
                               {
                                   if (checked)
                                   {
                                       pickerButtons.uncheckPickerButtons();
                                       checked = true;
                                       hintLabel.text = contextVtkDisplay.SetPickingType(3);
                                   }
                                   else hintLabel.text = contextVtkDisplay.SetPickingType(-1);
                               }
                           }
                           Button
                           {
                               Layout.alignment: Qt.AlignVCenter | Qt.AlignHCenter
                               Layout.row: 1
                               Layout.column : 2
                               tooltip: "Element Picker"
                               checkable: true
                               iconSource: "qrc:///icon/picker-element.png"
                               onClicked:
                               {
                                   if (checked)
                                   {
                                       pickerButtons.uncheckPickerButtons();
                                       checked = true;
                                       hintLabel.text = contextVtkDisplay.SetPickingType(2);
                                   }
                                   else hintLabel.text = contextVtkDisplay.SetPickingType(-1);
                               }
                           }
                           Button
                           {
                               Layout.alignment: Qt.AlignVCenter | Qt.AlignHCenter
                               Layout.row: 2
                               Layout.column : 2
                               tooltip: "Rubberband Element Picker"
                               checkable: true
                               iconSource: "qrc:///icon/rubberband-element.png"
                               onClicked:
                               {
                                   if (checked)
                                   {
                                       pickerButtons.uncheckPickerButtons();
                                       checked = true;
                                       hintLabel.text = contextVtkDisplay.SetPickingType(5);
                                   }
                                   else hintLabel.text = contextVtkDisplay.SetPickingType(-1);
                               }
                           }
                           Button
                           {
                               Layout.alignment: Qt.AlignVCenter | Qt.AlignHCenter
                               Layout.row: 3
                               Layout.column : 2
                               tooltip: "Box Element Picker"
                               checkable: true
                               iconSource: "qrc:///icon/box-element.png"
                               onClicked:
                               {
                                   if (checked)
                                   {
                                       pickerButtons.uncheckPickerButtons();
                                       checked = true;
                                       hintLabel.text = contextVtkDisplay.SetPickingType(8);
                                   }
                                   else hintLabel.text = contextVtkDisplay.SetPickingType(-1);
                               }
                           }						   
                           // uncheck all the buttons in the pickerButtons panel
                           function uncheckPickerButtons()
                           {
                               for (var i = 0; i < pickerButtons.children.length; i++)
                               {
                                   if (pickerButtons.children[i].checkable)
                                       pickerButtons.children[i].checked = false;
                               }
                           }
                       }
                       ColumnLayout
                       {
                           CheckBox
                           {
                               id: checkboxSeeHint
                               checked: false
                               text: "See hints"
                               onCheckedChanged:
                               {
                                   hintLabel.visible = checked
                                   if (checked)
                                   {
                                       hintLabel.text = hintLabel.text // to refresh the label if it was invisible...don't ask me why, but this way it works
                                       adjustWindowSizeToContent(20, 20)
                                   }
                               }
                           }
                           Label
                           {
                               id: hintLabel
                               text : "No picker is active."
                               visible: checkboxSeeHint.checked
                               Layout.fillWidth: true
                               onContentWidthChanged :
                               {
                                   adjustWindowSizeToContent(20, 20)
                               }
                           }
                       }
//                       RowLayout{
//                           Button
//                           {
//                               id: addElementSet
//                               text: "Create entity using selected elements"
//                               tooltip: "Create Entity"
//                               onClicked:{
//                                   if(entityBrowser.searchTree.searchText != ""){
//                                          myMetaEditor.addEntity(entityBrowser.searchTree.searchText);
//                                          listModel.append({role: entityBrowser.searchTree.searchText});
//                                   }
//                               }
//                           }


//                       }
                    }
                   ColumnLayout{
                       id: entitiesByGroup
                       visible: false
                       Label{
                           id:groupOfEntitiesLabel
                           text:"Select the entities on the right to create a new group\nSingle click for multiple selection\nDouble click for single selection"
                           color: "blue"
                       }
                       GroupBox{
                           id:displaySelectedListBox
                           title: "Selected entities"
                           Label{
                                id: displaySelectedList
                           }

                       }
                       RowLayout
                       {
                           id:groupButtons
                           Button
                           {
                               id: addGroupOfEntites
                               text: "Create Group Of Selected Entities"
                               tooltip: "Add Entity"

                               function deselectAllNodes(current){
                                   current.selected = false

                                       var i=1
                                       var child
                                       var node
                                       for (i; i <= current.childCount; i++) {
                                            child = current.subNode.get(i-1)
                                            node = deselectAllNodes(child)
                                       }

                                   return null
                               }



                               onClicked:
                               {

                                     if( entityEditor.newName != "" )  {
                                         entityEditor.map["Group of entities"].push(entityEditor.newName)
                                         entityEditor.map[entityEditor.newName] = entityEditor.selectedList
                                         entityEditor.selectedList = []
                                         addGroupOfEntities.buildTree()
                                         deselectAllNodes(objModel.get(0))
                                         displaySelectedList.text = ""


                                     }else{
                                         displaySelectedList.text = "Select a name for the new entity!\n"+displaySelectedList.text
                                         displaySelectedList.color = "red"
                                     }
                               }
                           }

                           Button
                           {
                               id: removeGroupOfElements
                               text: "Remove selected entity"
                               tooltip: "Remove selected entity from the parent Group / Remove the group from the list"
                               onClicked:
                               {
                                     var name = entityEditor.selectedNode
                                     var parent_name = selectNode(entityEditor.selectedObject.parent_id , objModel.get(0)).role
                                     selectNode(entityEditor.selectedObject.parent_id , objModel.get(0))
                                     var index = entityEditor.map[parent_name].indexOf(name)
                                     if(entityEditor.selectedList.length == 1){
                                         if(parent_name !== "Predefined"){
                                               if (index > -1)
                                                   entityEditor.map[parent_name].splice(index, 1)
                                                   addGroupOfEntities.buildTree()
                                                   entityEditor.selectedList = []
                                                   displaySelectedList.text = ""
                                         }else{
                                             displaySelectedList.text = "Cannot remove a predefined entity"
                                             displaySelectedList.color = "red"
                                         }
                                     }else{
                                         displaySelectedList.text = "Select a single entity\nwhich needs to be removed"
                                         displaySelectedList.color = "red"
                                     }


                               }

                               function selectNode(id,current){
                                   if (current.id==id){
                                       current.selected = !current.selected
                                       return current
                                   }
                                   else if (current.childCount == 0)
                                           return null
                                   else  {
                                       var i=1
                                       var child
                                       var node
                                       for (i; i <= current.childCount; i++) {
                                            child = current.subNode.get(i-1)
                                            node = selectNode(id,child)
                                            if (node == null){
                                                continue
                                            }
                                            if (node.id == id ){
                                                return node
                                            }
                                       }
                                   }
                                   return null
                               }
                           }
                       }
                   }
           }           
        }

       RowLayout{
           Button
           {
               id: addElementSet
               text: "Add"
               tooltip: "Create Entity"
               onClicked:{
                   if(entityName.text != ""){
                       myMetaEditor.getSelectedElementIDsBusyIndicator(entityName.text, 0);
                       listModel.append({role: entityName.text});

                   }
               }
           }
           Button
           {
               id: updateEntity
               text: "Update"
               tooltip: "Update Entity"
               onClicked:{
                    for(var i=0; i<listModel.count; i++){
                       if(tableView.selection.contains(i))
                       {
                           myMetaEditor.getSelectedElementIDsBusyIndicator( listModel.get(i).role, 0, 1);
                       }
                    }
               }
           }
           Button{
               id: removeElementSet
               text: "Remove"
               tooltip: "Remove Entity"
               onClicked:{
                    for(var i=0; i<listModel.count; i++){
                       if(tableView.selection.contains(i))
                       {
                           myMetaEditor.removeEntity(listModel.get(i).role);
                       }
                    }
               }
           }
       }

        RowLayout
        {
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
                selectionMode:SelectionMode.SingleSelection
                model: listModel
                property variant vals;

                function processClickedItem(index)
                {
                    if(tableView.selection.contains(index))
                    {
                        myMetaEditor.selectActor(1, listModel.get(index).role);
                    }
                    else
                    {
                        myMetaEditor.selectActor(0, listModel.get(index).role);
                    }
                }
                function getList()
                {
                    listModel.clear();
                    nb = 0;
                    vals = contextMetaManager.getEntityList();
                    for(var i =0; i<vals.length; i++)
                    {
                        listModel.append({role: vals[i]});
                        nb++;
                    }
                }
                Connections {
                    target: context
                    onMetadataUpdated:  {
                        tableView.getList()
                    }
                }
                Component.onCompleted:
                {
                    getList();
                }


                TableViewColumn
                {
                    role: "role"
                    title: "New Entities"
                }
                onClicked:processClickedItem(row)
            }
        }

    }
    }
}

