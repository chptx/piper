import QtQuick 2.0
import QtQuick.Layouts 1.0
import Qt.labs.settings 1.0
import QtQuick.Controls 1.2
import QtQuick.Dialogs 1.2

//import Piper 1.0

import SofaBasics 1.0
import SofaWidgets 1.0

import piper.MetaEditor 1.0
import VtkQuick 1.0
import piper.VtkDisplay 1.0
import piper.MetaViewManager 1.0
import "../check"
import Piper 1.0

ModuleToolWindow 
{
    id:main
    title: "Contour CL Window"
    minimumHeight : 500
    minimumWidth : 900

    SplitView {
        anchors.fill: parent
        orientation: Qt.Horizontal


        ColumnLayout{

            Button {
               text: "Display ContourCL Hierarchy"
               property  variant map


//               function dummyData(){
//                   objModel.clear()
//                   var current
//                   objModel.append({role:qsTr("Pelvic Root"), "level": 0, "subNode": [], "childCount":3 , "selected":false})
//                   current = objModel.get(0)
//                   var parent = current

//                   current.subNode.append({role: qsTr("Hip Left"), "level": 1, "subNode": [],  "childCount":1 , "selected":false})
//                   current = current.subNode.get(0)
//                   current.subNode.append({role: qsTr("Thigh left"), "level": 2, "subNode": [],  "childCount":1 , "selected":false})
//                   current = current.subNode.get(0)
//                   current.subNode.append({role: qsTr("Knee left"), "level": 3, "subNode": [] ,  "childCount":1 , "selected":false })
//                   current = current.subNode.get(0)
//                   current.subNode.append({role: qsTr("Calf left"), "level": 4, "subNode": [] ,  "childCount":1 , "selected":false})
//                   current = current.subNode.get(0)
//                   current.subNode.append({role: qsTr("Ankle left"), "level": 5, "subNode": [],  "childCount":1 , "selected":false})
//                   current = current.subNode.get(0)
//                   current.subNode.append({role: qsTr("Foot left"), "level": 6, "subNode": [],  "childCount":0 , "selected":false})

//                   current = parent
//                   current.subNode.append({role: qsTr("Hip Right"), "level": 1, "subNode": [],  "childCount":1 , "selected":false})
//                   current = current.subNode.get(1)
//                   current.subNode.append({role: qsTr("Thigh right"), "level": 2, "subNode": [],  "childCount":1 , "selected":false})
//                   current = current.subNode.get(0)
//                   current.subNode.append({role: qsTr("Knee right"), "level": 3, "subNode": [],  "childCount":1 , "selected":false})
//                   current = current.subNode.get(0)
//                   current.subNode.append({role: qsTr("Calf right"), "level": 4, "subNode": [],  "childCount":1 , "selected":false})
//                   current = current.subNode.get(0)
//                   current.subNode.append({role: qsTr("Ankle right"), "level": 5, "subNode": [],  "childCount":1 , "selected":false})
//                   current = current.subNode.get(0)
//                   current.subNode.append({role: qsTr("Foot right"), "level": 6, "subNode": [],  "childCount":0 , "selected":false})

//                   current = parent
//                   current.subNode.append({role: qsTr("Pelvis Joint"), "level": 1, "subNode": [],  "childCount":1 , "selected":false})
//                   current = current.subNode.get(2)
//                   current.subNode.append({role: qsTr("Lumbar "), "level": 2, "subNode": [],  "childCount":1 , "selected":false})
//                   current = current.subNode.get(0)
//                   current.subNode.append({role: qsTr(" __joint__name__"), "level": 3, "subNode": [],  "childCount":1 , "selected":false})
//                   current = current.subNode.get(0)
//                   current.subNode.append({role: qsTr("Thorax"), "level": 4, "subNode": [],  "childCount":3 , "selected":false})
//                   current = current.subNode.get(0)
//                   parent = current

//                   current.subNode.append({role: qsTr("Shoulder left"), "level": 5, "subNode": [],  "childCount":1 , "selected":false})
//                   current = current.subNode.get(0)
//                   current.subNode.append({role: qsTr("Humorous left"), "level": 6, "subNode": [],  "childCount":1 , "selected":false})
//                   current = current.subNode.get(0)
//                   current.subNode.append({role: qsTr("Elbow left"), "level": 7, "subNode": [],  "childCount":1 , "selected":false})
//                   current = current.subNode.get(0)
//                   current.subNode.append({role: qsTr("Forearm left"), "level": 8, "subNode": [],  "childCount":1 , "selected":false})
//                   current = current.subNode.get(0)
//                   current.subNode.append({role: qsTr("Wrist left"), "level": 9, "subNode": [],  "childCount":1 , "selected":false})
//                   current = current.subNode.get(0)
//                   current.subNode.append({role: qsTr("Hand left"), "level": 10, "subNode": [],  "childCount":0 , "selected":false})

//                   current = parent
//                   current.subNode.append({role: qsTr("Shoulder right"), "level": 5, "subNode": [],  "childCount":1 , "selected":false})
//                   current = current.subNode.get(1)
//                   current.subNode.append({role: qsTr("Humorous right"), "level": 6, "subNode": [],  "childCount":1 , "selected":false})
//                   current = current.subNode.get(0)
//                   current.subNode.append({role: qsTr("Elbow right"), "level": 7, "subNode": [],  "childCount":1 , "selected":false})
//                   current = current.subNode.get(0)
//                   current.subNode.append({role: qsTr("Forearm right"), "level": 8, "subNode": [],  "childCount":1 , "selected":false})
//                   current = current.subNode.get(0)
//                   current.subNode.append({role: qsTr("Wrist right"), "level": 9, "subNode": [],  "childCount":1 , "selected":false})
//                   current = current.subNode.get(0)
//                   current.subNode.append({role: qsTr("Hand right"), "level": 10, "subNode": [],  "childCount":0 , "selected":false})

//                   current = parent
//                   current.subNode.append({role: qsTr("Cervical "), "level": 5, "subNode": [],  "childCount":1 , "selected":false})
//                   current = current.subNode.get(2)
//                   current.subNode.append({role: qsTr("Neck"), "level": 6, "subNode": [],  "childCount":1 , "selected":false})
//                   current = current.subNode.get(0)
//                   current.subNode.append({role: qsTr("Head Joint"), "level": 7, "subNode": [],  "childCount":1 , "selected":false})
//                   current = current.subNode.get(0)
//                   current.subNode.append({role: qsTr("Head"), "level": 8, "subNode": [],  "childCount":0 , "selected":false})
//               }





               onClicked: {
                   objModel.clear()
                   console.log("ui_getContourCLTree() called")
                   map = myContourDeformation.ui_getContourCLTree();
                   var node =  map["Root"]
                   var mapdata = '';
                   for (var prop  in map) {
                     mapdata += prop + ' : ' + map[prop]+' No of Children = '+map[prop].length+';\n';
                     console.log( mapdata )
                     mapdata= ''
                   }
                   console.log("\n##########################################\n")
                   objModel.append({role: qsTr(node), "level": 0, "subNode": [], "childCount": map[node].length, "selected":false})
                   var parentNode = objModel.get(0)
                   console.log(parentNode.role+"\t Level = "+parentNode.level+"\t child count = "+parentNode.childCount)
                   var i=0
                   for(i; i<map[node].length ; i++) {
                       console.log(map[node][i])
                       addNode( parentNode , qsTr(map[node][i]) , 1, i )
                   }

               }

               function addNode( parentNode , node , level , position ){
                   console.log(node)
                   var childCount
                   //console.log("Leaf Node")
                   if(map[node]==null){
                       console.log("Leaf Node")
                       childCount = 0
                   }
                   else
                       childCount = map[node].length
                   parentNode.subNode.append({role: qsTr(node), "level": level, "subNode": [], "childCount":childCount , "selected":false})
                   var current = parentNode.subNode.get(position)
                   console.log(current.role+"\t Level = "+current.level+"\t child count = "+current.childCount)
                   var i=0
                   for(i; i<childCount ; i++) {
                       console.log(map[node][i])
                       addNode( current , qsTr(map[node][i]) , level+1 ,i )
                   }

               }


            }

            Rectangle {
               width: 300
               height: 500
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
                        width: objRow.implicitWidth
                        height: objRow.implicitHeight

                        function selectNode(name,current){
                            if (current.role==name){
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
                                     node = selectNode(name,child)
                                     if (node == null){
                                         continue
                                     }
                                     if (node.role == name ){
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

                        onClicked: {
                           for(var i = 1; i < parent.children.length - 1; ++i) {
                              parent.children[i].visible = !parent.children[i].visible
                           }
                           var name = model.role
                           var current = objModel.get(0)
                           var root = objModel.get(0)
                           deselectAllNodes(root)
                           console.log(selectNode(name,current).role)
                        }
                        onDoubleClicked:{
//                            console.log(model.role)
//                            console.log(model.level )
//                            console.log(model.subNode )
//                            row.color = "steelblue"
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


//                  Row{
//                      Button{
//                          text: "Add Attribute"
//                          onClicked: {
//                                box.visible = true
//                          }
//                      }
//                      Button{
//                          text: "Edit Attribute"
//                          onClicked: {

//                          }
//                      }
//                      Button {
//                          text: "Remove Attribute"
//                          onClicked: {

//                          }
//                      }
//                  }
//                  Dialog {
//                      id : box
//                      visible: false
//                      title: "Add Atrribute"

//                      contentItem: Rectangle {
//                          implicitWidth: 350
//                          implicitHeight: 100
//                          Column{
//                              Row{
//                                  Text {
//                                          text: qsTr("Enter attribute name")
//                                  }
//                                  TextField {
//                                          placeholderText: qsTr("Enter attribute name ")
//                                  }
//                              }
//                              Row{
//                                  Text {
//                                          text: qsTr("Enter attribute value")
//                                  }
//                                  TextField {
//                                          placeholderText: qsTr("Enter attribute value ")
//                                  }
//                              }
//                              Button {
//                                text: "OK"
//                                onClicked:{}
//                              }
//                          }
//                      }
//                  }
                    }

                }
            }

            ColumnLayout{
                //columns:2
                anchors.top: main.top
                width:300

                CollapsibleGroupBox{
                    Layout.fillWidth: true
                    title: "Control Point Landmarks"
                    ColumnLayout{
                        Row{
                            Button{
                                text: "Add  "
                                onClicked: {
                                      addNewCtrlLandmark.visible = true
                                }
                            }
                            Button{
                                text: "Edit "
                                onClicked: {
                                       editCtrlLandmark.visible = true
                                }
                            }
                            Button {
                                text: "Remove "
                                onClicked: {
                                    pointSetList.remove(pointSetView.index);
                                }
                            }
                        }
                        RowLayout
                        {
                            visible: false
                            id : addNewCtrlLandmark
                            Label
                            {
                                text: "Add New Landmark : "
                            }
                            TextField
                            {
                                id:addPointSetName;
                                placeholderText: qsTr(" Name ")
                            }
                            Button
                            {
                                text: "Done"
                                tooltip: "Done"
                                onClicked:
                                {
                                    pointSetList.append({landmark: addPointSetName.text});
                                    addNewCtrlLandmark.visible = false
                                    //pointSetView.getList();
                                }
                            }
                        }
                        RowLayout
                        {
                            visible: false
                            id : editCtrlLandmark
                            Label
                            {
                                text: "Edit Landmark : "
                            }
                            TextField
                            {
                                id:editPointSetName;
                                placeholderText: qsTr(" Name ")
                            }
                            Button
                            {

                                text: "Done"
                                tooltip: "Done"
                                onClicked:
                                {
                                    pointSetList.set(pointSetView.index,{landmark: editPointSetName.text});
                                    editCtrlLandmark.visible = false
                                    //pointSetView.getList();
                                }
                            }
                        }
                        RowLayout
                        {
                            ListModel
                            {
                                id:pointSetList
                            }

                            TableView
                            {
                                id: pointSetView
                                Layout.minimumHeight: 50
                                Layout.fillHeight: true
                                Layout.fillWidth: true
                                clip: true
                                focus: false
                                headerVisible:true
                                selectionMode:SelectionMode.SingleSelection
                                model: pointSetList
                                property variant vals;
                                property  int  index

                                function getList()
                                {
                                    pointSetList.clear();
                                    //vals = myMetaEditor.getElementSetList();
                                    vals = ["A","B","C","D"]
                                    for(var i =0; i<vals.length; i++)
                                    {
                                        pointSetList.append({landmark: vals[i]});
                                    }
                                }

                                function processClickedItem(row)
                                {
                                     index = row
                                }

                                TableViewColumn
                                {
                                    role: "landmark"
                                    title: "Landmarks"
                                }

                                onClicked:processClickedItem(row)

                                Component.onCompleted:
                                {
                                    getList()
                                }
                            }
                        }

                    }
                }

                CollapsibleGroupBox{
                    Layout.fillWidth: true
                    title: "Spline information"
                    ColumnLayout{
                        Row{
                            Button{
                                text: "Add  "
                                onClicked: {
                                      addNewSplineInfo.visible = true
                                }
                            }
                            Button{
                                text: "Edit "
                                onClicked: {
                                       editSplineInfo.visible = true
                                }
                            }
                            Button {
                                text: "Remove "
                                onClicked: {
                                    splineInfoList.remove(splineInfoView.index);
                                }
                            }
                        }
                        RowLayout
                        {
                            visible: false
                            id : addNewSplineInfo
                            Label
                            {
                                text: "Add New Spline Info : "
                            }
                            TextField
                            {
                                id:addSplineInfoName;
                                placeholderText: qsTr(" Name ")
                            }
                            Button
                            {
                                text: "Done"
                                tooltip: "Done"
                                onClicked:
                                {
                                    splineInfoList.append({spline: addSplineInfoName.text});
                                    addNewSplineInfo.visible = false
                                    //pointSetView.getList();
                                }
                            }
                        }
                        RowLayout
                        {
                            visible: false
                            id : editSplineInfo
                            Label
                            {
                                text: "Edit Spline Info : "
                            }
                            TextField
                            {
                                id:editSplineInfoName
                                placeholderText: qsTr(" Name ")
                            }
                            Button
                            {

                                text: "Done"
                                tooltip: "Done"
                                onClicked:
                                {
                                    splineInfoList.set(splineInfoView.index,{spline: editSplineInfoName.text});
                                    editSplineInfo.visible = false
                                    //pointSetView.getList();
                                }
                            }
                        }
                        RowLayout
                        {
                            ListModel
                            {
                                id:splineInfoList
                            }

                            TableView
                            {
                                id: splineInfoView
                                Layout.minimumHeight: 50
                                Layout.fillHeight: true
                                Layout.fillWidth: true
                                clip: true
                                focus: false
                                headerVisible:true
                                selectionMode:SelectionMode.SingleSelection
                                model: splineInfoList
                                property variant vals;
                                property  int  index

                                function getList()
                                {
                                    splineInfoList.clear();
                                    //vals = myMetaEditor.getElementSetList();
                                    vals = ["A","B","C","D"]
                                    for(var i =0; i<vals.length; i++)
                                    {
                                        splineInfoList.append({spline: vals[i]});
                                    }
                                }

                                function processClickedItem(row)
                                {
                                     index = row
                                }

                                TableViewColumn
                                {
                                    role: "spline"
                                    title: "Spline Info"
                                }

                                onClicked:processClickedItem(row)

                                Component.onCompleted:
                                {
                                    getList()
                                }
                            }
                        }

                    }
                }
            }

            ColumnLayout{
                CollapsibleGroupBox{
                    Layout.fillWidth: true
                    title: "Special Landmarks"
                    ColumnLayout{
                        Row{
                            Button{
                                text: "Add  "
                                onClicked: {
                                      addNewSplLandmark.visible = true
                                }
                            }
                            Button{
                                text: "Edit "
                                onClicked: {
                                       editSplLandmark.visible = true
                                }
                            }
                            Button {
                                text: "Remove "
                                onClicked: {
                                    splLandmarkList.remove(splLandmarkListView.index);
                                }
                            }
                        }
                        RowLayout
                        {
                            visible: false
                            id : addNewSplLandmark
                            Label
                            {
                                text: "Add New Landmark : "
                            }
                            TextField
                            {
                                id:addNewSplLandmarkName;
                                placeholderText: qsTr(" Name ")
                            }
                            Button
                            {
                                text: "Done"
                                tooltip: "Done"
                                onClicked:
                                {
                                    splLandmarkList.append({spl_landmark: addNewSplLandmarkName.text});
                                    addNewSplLandmark.visible = false
                                    //pointSetView.getList();
                                }
                            }
                        }
                        RowLayout
                        {
                            visible: false
                            id : editSplLandmark
                            Label
                            {
                                text: "Edit Landmark : "
                            }
                            TextField
                            {
                                id:editSplLandmarkName;
                                placeholderText: qsTr(" Name ")
                            }
                            Button
                            {

                                text: "Done"
                                tooltip: "Done"
                                onClicked:
                                {
                                    splLandmarkList.set(splLandmarkListView.index,{spl_landmark: editSplLandmarkName.text});
                                    editSplLandmark.visible = false
                                    //pointSetView.getList();
                                }
                            }
                        }
                        RowLayout
                        {
                            ListModel
                            {
                                id:splLandmarkList
                            }

                            TableView
                            {
                                id: splLandmarkListView
                                Layout.minimumHeight: 50
                                Layout.fillHeight: true
                                Layout.fillWidth: true
                                clip: true
                                focus: false
                                headerVisible:true
                                selectionMode:SelectionMode.SingleSelection
                                model: splLandmarkList
                                property variant vals;
                                property  int  index

                                function getList()
                                {
                                    splLandmarkList.clear();
                                    //vals = myMetaEditor.getElementSetList();
                                    vals = ["A","B","C","D"]
                                    for(var i =0; i<vals.length; i++)
                                    {
                                        splLandmarkList.append({spl_landmark: vals[i]});
                                    }
                                }

                                function processClickedItem(row)
                                {
                                     index = row
                                }

                                TableViewColumn
                                {
                                    role: "spl_landmark"
                                    title: "SpecialLandmarks"
                                }

                                onClicked:processClickedItem(row)

                                Component.onCompleted:
                                {
                                    getList()
                                }
                            }
                        }

                    }
                }
                CollapsibleGroupBox{
                    Layout.fillWidth: true
                    title: "Circumference"
                    ColumnLayout{
                        Row{
                            Button{
                                text: "Add  "
                                onClicked: {
                                      addNewCirInfo.visible = true
                                }
                            }
                            Button{
                                text: "Edit "
                                onClicked: {
                                       editCirInfo.visible = true
                                }
                            }
                            Button {
                                text: "Remove "
                                onClicked: {
                                    cirInfoList.remove(cirInfoView.index);
                                }
                            }
                        }
                        RowLayout
                        {
                            visible: false
                            id : addNewCirInfo
                            Label
                            {
                                text: "Add New Spline Info : "
                            }
                            TextField
                            {
                                id:addCirInfoName;
                                placeholderText: qsTr(" Name ")
                            }
                            Button
                            {
                                text: "Done"
                                tooltip: "Done"
                                onClicked:
                                {
                                    cirInfoList.append({circumference: addCirInfoName.text});
                                    addNewCirInfo.visible = false
                                    //pointSetView.getList();
                                }
                            }
                        }
                        RowLayout
                        {
                            visible: false
                            id : editCirInfo
                            Label
                            {
                                text: "Edit Spline Info : "
                            }
                            TextField
                            {
                                id:editCirInfoName
                                placeholderText: qsTr(" Name ")
                            }
                            Button
                            {

                                text: "Done"
                                tooltip: "Done"
                                onClicked:
                                {
                                    cirInfoList.set(cirInfoView.index,{circumference: editCirInfoName.text});
                                    editCirInfo.visible = false
                                    //pointSetView.getList();
                                }
                            }
                        }
                        RowLayout
                        {
                            ListModel
                            {
                                id:cirInfoList
                            }

                            TableView
                            {
                                id: cirInfoView
                                Layout.minimumHeight: 50
                                Layout.fillHeight: true
                                Layout.fillWidth: true
                                clip: true
                                focus: false
                                headerVisible:true
                                selectionMode:SelectionMode.SingleSelection
                                model: cirInfoList
                                property variant vals;
                                property  int  index

                                function getList()
                                {
                                    splineInfoList.clear();
                                    //vals = myMetaEditor.getElementSetList();
                                    vals = ["A","B","C","D"]
                                    for(var i =0; i<vals.length; i++)
                                    {
                                        cirInfoList.append({circumference: vals[i]});
                                    }
                                }

                                function processClickedItem(row)
                                {
                                     index = row
                                }

                                TableViewColumn
                                {
                                    role: "circumference"
                                    title: "Circumference Info"
                                }

                                onClicked:processClickedItem(row)

                                Component.onCompleted:
                                {
                                    getList()
                                }
                            }
                        }

                    }
                }
            }
    }
}
