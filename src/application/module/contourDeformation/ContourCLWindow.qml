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
    minimumWidth : 550
    property string selectedNode

    SplitView {
        anchors.fill: parent
        orientation: Qt.Horizontal


        ColumnLayout{

            Button {
               text: "Display ContourCL Hierarchy"
               property  variant map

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
                           main.selectedNode = name
                           if(model.level%2==0){
                               circumference.visible = true
                               ctrlPtLandmarks.visible = true
                               splineInfo.visible = false
                               splLandmark.visible= false
                               pointSetView.getList()
                           }

                           else{
                               circumference.visible = true
                               ctrlPtLandmarks.visible = false
                               splineInfo.visible = true
                               splLandmark.visible= true
                           }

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



                    }

                }
            }

            ColumnLayout{

                anchors.top: main.top
                width:300

                CollapsibleGroupBox{
                    Layout.fillWidth: true
                    id:ctrlPtLandmarks
                    title: "Control Point Landmarks"
                    visible:false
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
                                    console.log("Removing "+pointSetList.get(pointSetView.currentRow).landmark)
                                    myContourDeformation.ui_removeCtrlPtLandmark( main.selectedNode, pointSetList.get(pointSetView.currentRow).landmark  )
                                    pointSetView.getList()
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
                                    //pointSetList.append({landmark: addPointSetName.text});
                                    if(addPointSetName.text!="")
                                        myContourDeformation.ui_addCtrlPtLandmark(main.selectedNode,addPointSetName.text)
                                    pointSetView.getList()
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
                                    console.log("Editing "+pointSetList.get(pointSetView.currentRow).landmark)
                                    if(editPointSetName.text!=""  )
                                        myContourDeformation.ui_editCtrlPtLandmark( main.selectedNode, pointSetList.get(pointSetView.currentRow).landmark ,editPointSetName.text)
                                    pointSetView.getList()
                                    //pointSetList.set(pointSetView.index,{landmark: editPointSetName.text});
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
                                property  int  index : -1

                                function getList()
                                {
                                    pointSetList.clear();
                                    vals = myContourDeformation.ui_getCtrlPtLandmarks(main.selectedNode);
                                    //vals = ["A","B","C","D"]
                                    for(var i =0; i<vals.length; i++)
                                    {
                                        pointSetList.append({landmark: vals[i]});
                                    }
                                }

                                function processClickedItem(row)
                                {
                                     index = row
                                     console.log(pointSetList.get(index).landmark)
                                }

                                TableViewColumn
                                {
                                    role: "landmark"
                                    title: "Landmarks"
                                }

                                onClicked:processClickedItem(row)

                                Component.onCompleted:
                                {

                                }
                            }
                        }

                    }
                }

                CollapsibleGroupBox{
                    Layout.fillWidth: true
                    id:splineInfo
                    title: "Spline information"
                    visible:false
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
                CollapsibleGroupBox{
                    Layout.fillWidth: true
                    id:splLandmark
                    visible:false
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
                    id:circumference
                    title: "Circumference"
                    visible:false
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
