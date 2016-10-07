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

    minimumHeight : 200
    minimumWidth : 350

    property int nb: 0;
    property string selectedNode
    property variant selectedList
    property  variant map
    property variant selectedObject
    property string newName : entityBrowser.searchTree.searchText

    onNewNameChanged: {
        console.log(newName)
    }

    ListModel{
        id:anatomyEntityList
    }

    SplitView {
        id : splitView
        anchors.fill: parent
        orientation: Qt.Horizontal

            ColumnLayout{
                width: parent.width
                Layout.fillHeight: true
                GroupBox{
                    title:"Create a new entity"
                    width: parent.width
                    ColumnLayout{
                    width: parent.width


                    EntityTreeBrowser
                    {
                        id: entityBrowser
                        visualizeSelected : true
                        width: 300
                        treeView.visible : true
                        treeView.enabled : true
                        selectMode : SelectionMode.NoSelection
                        selectionButtons.visible : false
                        anatomyDB : true
                    }

//                     RowLayout{
//                            visible: false
//                            ExclusiveGroup { id: radio }
//                           RadioButton {
//                               text: "Assign a custom name : "
//                               checked: true
//                               exclusiveGroup: radio
//                               onCheckedChanged:
//                               {
//                                    customName.visible = true
//                                    addNewEntityFromAnatomyDB.visible = false

//                               }
//                           }
//                           RadioButton {
//                               text: "Assign a name from Anatomy DB"
//                               exclusiveGroup: radio
//                               onClicked: {
//                                       customName.visible =  false
//                                       addNewEntityFromAnatomyDB.visible = true
//                                       if(anatomyEntityList.count==0){
//                                           var vals = contextMetaManager.getAnatomyDBEntityList()
//                                           for(var i=0; i<vals.length; i++)
//                                                anatomyEntityList.append({role: vals[i]});
//                                       }
//                              }
//                           }
//                    }
//                    RowLayout{
//                        id: customName
//                        visible: false
//                        Label
//                        {
//                            text: "Name : "
//                        }
//                        TextField
//                        {
//                            id:addElementSetName;
//                            placeholderText: qsTr("Name")
//                            onTextChanged: {
//                                //entityEditor.newName = text
//                            }
//                        }

//                    }

//                    RowLayout{
//                        visible: false
//                        id : addNewEntityFromAnatomyDB

//                        Label{
//                            text: " Select an entity : "
//                        }
//                        ComboBox{
//                            visible: true
//                            id:anatomyEntitiyNames
//                            model: anatomyEntityList
//                            property string landmark
//                            currentIndex: -1
//                            onCurrentTextChanged: {
//                                //entityEditor.newName = currentText
//                            }
//                        }
//                    }
                }
           }


           GroupBox{
               ColumnLayout{                   
                   RowLayout{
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
                               text: "Single pick"
                               Layout.row: 0
                               Layout.column: 0

                           }
                           Label
                           {
                               Layout.alignment: Qt.AlignVCenter | Qt.AlignHCenter
                               text: "Rubber band"
                               Layout.row: 0
                               Layout.column: 1

                           }
                           Label
                           {
                               Layout.alignment: Qt.AlignVCenter | Qt.AlignHCenter
                               text: "Box"
                               Layout.row: 0
                               Layout.column: 2
                           }
                           Button
                           {
                               Layout.alignment: Qt.AlignVCenter | Qt.AlignHCenter
                               Layout.row: 1
                               Layout.column : 0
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
                               Layout.row: 1
                               Layout.column : 1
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
                               Layout.row: 1
                               Layout.column : 2
                               tooltip: "Box Element Picker"
                               checkable: true
                               iconSource: "qrc:///icon/rubberband-element.png"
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
                       RowLayout{
                           Button
                           {
                               id: addElementSet
                               text: "Create entity using selected elements"
                               tooltip: "Create Entity"
                               onClicked:
                               {
                                   myMetaEditor.addEntity(entityEditor.newName);
                                   newEntityList.append({role: entityEditor.newName});
                               }
                           }

                           Button
                           {
                               id: removeElementSet
                               text: "Remove"
                               tooltip: "Remove entity"
                               onClicked:
                               {}
                           }
                       }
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
        RowLayout
        {
            ListModel
            {
                id:newEntityList
            }

            TableView
            {
                id: editorListView
                Layout.minimumHeight: 100
                Layout.fillHeight: true
                Layout.fillWidth: true
                clip: true
                focus: false
                headerVisible:true
                selectionMode:SelectionMode.MultiSelection
                model: newEntityList
                property variant vals;

                function processClickedItem(index)
                {
                    if(editorListView.selection.contains(index))
                    {
                        contextMetaManager.entityDisplay(1, newEntityList.get(index).role);
                    }
                    else
                    {
                        contextMetaManager.entityDisplay(0, newEntityList.get(index).role);
                    }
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


    ColumnLayout{
        id: entitySelectionArea
        visible: false
        GroupBox{

            title: " Select entities : \n Single click for multiple selection \n Double click for single selection)"

            Rectangle {
               width: 300
               height: entityEditor.height
               color: "white"



               ListModel {
                  id: objModel
               }

               Component {
                  id: objRecursiveDelegate
                  Column {
                     id: objRecursiveColumn
                     clip: true
                     MouseArea {
                        id: treeRow
                        width: objRow.implicitWidth
                        height: objRow.implicitHeight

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

                        function updateDisplayListText(){
                            displaySelectedList.text = ""
                            if(entityEditor.selectedList.length>0){
                                 displaySelectedList.color = "black"
                                 displaySelectedList.text += entityEditor.selectedList[0]
                                 for(var i=1 ; i<entityEditor.selectedList.length ; i++){
                                     displaySelectedList.text += " , "+entityEditor.selectedList[i]
                                     if(i%2!=0)
                                          displaySelectedList.text += "\n"
                                 }
                            }
                        }

                        onClicked: {
                           for(var i = 1; i < parent.children.length - 1; ++i) {
                              parent.children[i].visible = !parent.children[i].visible
                           }
                           entityEditor.selectedObject = model
                           var name = model.role
                           var id = model.id
                           console.log(model.role+" selected with id = "+model.id+" & parent_id = "+model.parent_id)
                           if( !( name == "Entities" || name == "Predefined" || name == "Group of entities") ){
                               entityEditor.selectedNode = name
                               var current = objModel.get(0)
                               var root = objModel.get(0)
                               //deselectAllNodes(root)
                               var index = entityEditor.selectedList.indexOf(name)
                               if (index > -1)
                                   entityEditor.selectedList.splice(index, 1)
                               else
                                   entityEditor.selectedList.push(name)
                               updateDisplayListText()
                               console.log(selectNode(id,current).role)
                               console.log(entityEditor.selectedList)
                           }
                        }

                        onDoubleClicked:{
                            entityEditor.selectedList= []
                            entityEditor.selectedNode = model.role
                            entityEditor.selectedList.push(model.role)
                            entityEditor.selectedObject = model
                            deselectAllNodes(objModel.get(0))
                            selectNode(model.id,objModel.get(0))
                            updateDisplayListText()
                            console.log(entityEditor.selectedNode)
                        }
                        Component.onCompleted: {
                            for(var i = 1; i < parent.children.length - 1; ++i) {
                               parent.children[i].visible = !parent.children[i].visible
                            }
                        }
                        Rectangle{
                            id:row
                            color: model.selected == true ? "#b3ccff"  : "transparent"
                            height: 14
                            width:300
                            Row {
                               id: objRow
                               Item {
                                  height: 1
                                  width: model.level * 20
                               }
                               Text {
                                  text:{
                                      (objRecursiveColumn.children.length > 2 ?
                                           objRecursiveColumn.children[1].visible ?
                                           qsTr("-  ") : qsTr("+ ") : qsTr("   ")) + model.role}
                                  color: model.level % 2  == 0 ? "black" : "blue"
                                  //font { bold: true; pixelSize: 14 }
                               }
                            }
                        }
                     }
                     Repeater {
                        model: subNode
                        delegate: objRecursiveDelegate
                     }
                  }
               }

               ColumnLayout {
                  anchors.fill: parent
                  ListView {
                     Layout.fillHeight: true
                     Layout.fillWidth: true
                     model: objModel
                     delegate: objRecursiveDelegate
                  }
                }


            }
        }
    }



    }
}

