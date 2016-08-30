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
    minimumWidth : 600
    property string selectedNode

    ListModel{
        id: predefinedLandmarksList
    }



    SplitView {
        anchors.fill: parent
        orientation: Qt.Horizontal



        ColumnLayout{

            Button {
               id: getMap
               text: "Display ContourCL Hierarchy"
               property  variant map
               property variant vals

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

                   vals = contextMetaManager.getLandmarkList();

                   predefinedLandmarksList.clear()
                   predefinedLandmarksList.append({role: "__dummy_landmark__"})
                   for(var i =0; i<vals.length; i++){
                     predefinedLandmarksList.append({role: vals[i]});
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
                               circumference.getBRCircumference()
                               ctrlPtLandmarks.visible = true
                               splineInfo.visible = false
                               splLandmark.visible= false
                               pointSetView.getList()
                           }

                           else{
                               circumference.visible = true
                               circumference.getJointCircumference()
                               ctrlPtLandmarks.visible = false
                               splineInfo.visible = true
                               splLandmark.visible= true
                               splineInfoView.getList()
                               splLandmarkListView.getList()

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

                GroupBox{
                    ColumnLayout{
                        RowLayout{
                            Label{text:"Model Opacity"}
                            SpinBox {
                                id: fullModelOpacity;
                                decimals: 2
                                minimumValue: 0.00
                                maximumValue: 1.00
                                stepSize: 0.10
                                value: 1.00
                                onValueChanged: {
                                    myContourDeformation.setOpacity(fullModelOpacity.value);
                                }
                            }
                        }
                        Row{
                            Button{
                                text:"Show Landmarks"
                            }

                            Button{
                                text:"Preview Contours"
                            }
                        }
                    }
                }
            }

            ColumnLayout{

                anchors.top: main.top
                width:375

                CollapsibleGroupBox{
                    Layout.fillWidth: true
                    id:ctrlPtLandmarks
                    title: "Control Point Landmarks"
                    visible:false
                    ColumnLayout{
                        Row{
                            Button{
                                text: "Add a pre-defined landmark "
                                onClicked: {
                                      addNewCtrlLandmark.visible = true
                                }
                            }
                            Button{
                                //id:addSplLandmarkfromAnatomyDB
                                text: "Create a new landmark "
                            }
                            Button{
                                visible: false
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
                            CheckBox {
                                   text: qsTr("Show description")
                                   checked: false
                                   onCheckedChanged: {

                                   }
                            }
                        }
                        Row{
                            Button{
                                text:"Move Up"
                                onClicked:{
                                    if(pointSetView.currentRow != 0){
                                        console.log(pointSetView.currentRow)
                                        myContourDeformation.ui_moveUpCtrlLandmark( main.selectedNode, pointSetList.get(pointSetView.currentRow).landmark  )
                                        pointSetView.selection.deselect(pointSetView.currentRow)
                                        pointSetView.selection.select(pointSetView.currentRow+1)
                                        pointSetView.getList()
                                    }
                                }
                            }
                            Button{
                                text:"Move Down"
                                onClicked:{
                                     if(pointSetView.currentRow != pointSetView.rowCount-1){
                                         console.log(pointSetView.currentRow)
                                         myContourDeformation.ui_moveDownCtrlLandmark( main.selectedNode, pointSetList.get(pointSetView.currentRow).landmark  )
                                         pointSetView.selection.deselect(pointSetView.currentRow)
                                         pointSetView.selection.select(pointSetView.currentRow+1)
                                         pointSetView.getList()
                                     }
                                }
                            }
                        }
                        RowLayout
                        {
                            visible: false
                            id : addNewCtrlLandmark
                            Label{
                                text: " Select a landmark : "
                            }
                            ComboBox{
                                id:addNewCtrlLandmarkName
                                model: predefinedLandmarksList
                                property string landmark
                                currentIndex: -1
                                onCurrentIndexChanged: {
                                    console.log(predefinedLandmarksList.get(currentIndex).role)
                                }
                            }
                            Button
                            {
                                text: "Done"
                                tooltip: "Done"
                                onClicked:
                                {
                                    //pointSetList.append({landmark: addPointSetName.text});
                                    if(addSplineInfoName.currentIndex != -1)
                                        myContourDeformation.ui_addCtrlPtLandmark(main.selectedNode,predefinedLandmarksList.get(addNewCtrlLandmarkName.currentIndex).role)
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
                                    editCtrlLandmark.visible = false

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
                                    for(var i =0; i<vals.length; i++)
                                    {
                                        pointSetList.append({landmark: vals[i] , defined: (getMap.vals.indexOf(vals[i]) != -1) ? "Defined"  : "Undefined" } )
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
                                TableViewColumn
                                {
                                    role: "defined"
                                    title: "Defined"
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
                                id:addSplineInfoButton
                                text: "Add a pre-defined landmark "
                                onClicked: {
                                      addNewSplineInfo.visible = true
                                }
                            }
                            Button{
                                //id:addSplLandmarkfromAnatomyDB
                                text: "Create a new landmark "
                            }
                            Button{
                                visible: false
                                text: "Edit "
                                onClicked: {
                                       editSplineInfo.visible = true
                                }
                            }
                            Button {
                                text: "Remove "
                                onClicked: {
                                    console.log("Removing "+splineInfoList.get(splineInfoView.currentRow).spline)
                                    myContourDeformation.ui_removeSplineInfo( main.selectedNode, splineInfoList.get(splineInfoView.currentRow).spline  )
                                    splineInfoView.getList()
                                }
                            }
                            CheckBox {
                                   text: qsTr("Show description")
                                   checked: false
                                   onCheckedChanged: {

                                   }
                            }
                        }
                        RowLayout
                        {
                            visible: false
                            id : addNewSplineInfo

                            Label{
                                text: " Select a landmark : "
                            }
                            ComboBox{
                                id:addSplineInfoName
                                model: predefinedLandmarksList
                                property string landmark
                                currentIndex: -1
                                onCurrentIndexChanged: {
                                    console.log(predefinedLandmarksList.get(currentIndex).role)
                                }
                            }
                            Button
                            {
                                text: "Done"
                                tooltip: "Done"
                                onClicked:
                                {
                                    if(addSplineInfoName.currentIndex != -1)
                                        myContourDeformation.ui_addSplineInfo(main.selectedNode,predefinedLandmarksList.get(addSplineInfoName.currentIndex).role)
                                    splineInfoView.getList()
                                    addNewSplineInfo.visible = false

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
                                    console.log("Editing "+splineInfoList.get(splineInfoView.currentRow).spline)
                                    if(editSplineInfoName.text!=""  )
                                        myContourDeformation.ui_editSplineInfo( main.selectedNode, splineInfoList.get(splineInfoView.currentRow).spline ,editSplineInfoName.text)
                                    splineInfoView.getList()
                                    editSplineInfo.visible = false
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
                                    vals = myContourDeformation.ui_getSplineInfo(main.selectedNode);
                                    if(vals.length<4)
                                        addSplineInfoButton.enabled = true
                                    else
                                        addSplineInfoButton.enabled = false
                                    for(var i =0; i<vals.length; i++)
                                    {
                                        splineInfoList.append({spline: vals[i] , defined: (getMap.vals.indexOf(vals[i]) != -1) ? "Defined"  : "Undefined" });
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
                                TableViewColumn
                                {
                                    role: "defined"
                                    title: "Defined"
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
                    id:splLandmark
                    visible:false
                    title: "Special Landmarks"
                    ColumnLayout{



                        Row{
                            Button{
                                id:addSplLandmarkButton
                                text: "Add a pre-defined landmark "

                                onClicked: {
                                      addNewSplLandmark.visible = true

                                }
                            }
                            Button{
                                //id:addSplLandmarkfromAnatomyDB
                                text: "Create a new landmark "
                            }

                            Button{
                                text: "Edit "
                                visible:false
                                onClicked: {
                                       editSplLandmark.visible = true
                                }
                            }
                            Button {
                                text: "Remove "
                                onClicked: {
                                    console.log("Removing "+splLandmarkList.get(splLandmarkListView.currentRow).spl_landmark)
                                    myContourDeformation.ui_removeSplLandmark( main.selectedNode, splLandmarkList.get(splLandmarkListView.currentRow).spl_landmark  )
                                    splLandmarkListView.getList()
                                }
                            }
                            CheckBox {
                                   text: qsTr("Show description")
                                   checked: false
                                   onCheckedChanged: {
                                        myContourDeformation.ui_removeSplLandmark( main.selectedNode, splLandmarkList.get(splLandmarkListView.currentRow).spl_landmark  )
                                   }
                            }

                        }


                        RowLayout
                        {
                            visible: false
                            id : addNewSplLandmark

                            Label{
                                text: " Select a landmark : "
                            }
                            ComboBox{
                                id:addNewSplLandmarkName
                                model: predefinedLandmarksList
                                property string landmark
                                currentIndex: -1
                                onCurrentIndexChanged: {
                                    console.log(predefinedLandmarksList.get(currentIndex).role)
                                }
                            }


                            Button
                            {
                                text: "Done"
                                tooltip: "Done"
                                onClicked:
                                {
                                    if(addNewSplLandmarkName.currentIndex != -1 )
                                        myContourDeformation.ui_addSplLandmark(main.selectedNode, predefinedLandmarksList.get(addNewSplLandmarkName.currentIndex).role)
                                    splLandmarkListView.getList()
                                    addNewSplLandmark.visible = false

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

                                    console.log("Editing "+splLandmarkList.get(splLandmarkListView.currentRow).spl_landmark)
                                    if(editSplLandmarkName.text!=""  )
                                        myContourDeformation.ui_editSplLandmark( main.selectedNode, splLandmarkList.get(splLandmarkListView.currentRow).spl_landmark ,editSplLandmarkName.text)
                                    splLandmarkListView.getList()
                                    editCtrlLandmark.visible = false
                                    editSplLandmark.visible = false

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
                                    vals = myContourDeformation.ui_getSplLandmarks(main.selectedNode);
                                    if(vals.length<2)
                                        addSplLandmarkButton.enabled = true
                                    else
                                        addSplLandmarkButton.enabled = false
                                    for(var i =0; i<vals.length; i++)
                                    {
                                        splLandmarkList.append({spl_landmark: vals[i] , defined: (getMap.vals.indexOf(vals[i]) != -1) ? "Defined"  : "Undefined" });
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
                                TableViewColumn
                                {
                                    role: "defined"
                                    title: "Defined"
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
                    id:circumference
                    title: "Circumference Location Landmark"
                    visible:false
                    property string type : "br"

                    function getBRCircumference(){
                        circumValue.text = myContourDeformation.ui_getBRCircumference(main.selectedNode)
                        circumValue.color = "black"
                        if(circumValue.text==""){
                            circumValue.text = " NO VALUE DEFINED "
                            circumValue.color = "red"
                        }
                        circumference.type = "bodyRegion"
                        editCir.visible = false

                    }

                    function getJointCircumference(){
                        circumValue.text = myContourDeformation.ui_getJointCircumference(main.selectedNode)
                        circumValue.color = "black"
                        if(circumValue.text==""){
                            circumValue.text = " NO VALUE DEFINED "
                            circumValue.color = "red"
                        }
                        circumference.type= "joint"
                        editCir.visible = false

                    }

                    ColumnLayout{
                    RowLayout
                    {
                        visible: true
                        id : addNewCirInfo
                        Label
                        {
                            text: " Curcumference : "
                        }
                        Label{
                            id:circumValue
                            text: ""
                        }

                        Button{
                            text:"Change Landmark"
                            onClicked: {
                                editCir.visible = true
                                if(circumference.type=="bodyRegion"){

                                    editBRCir.visible = true
                                    editJCir.visible = false
                                }else{

                                    editBRCir.visible = false
                                    editJCir.visible = true
                                }
                            }
                        }
                        CheckBox {
                               text: qsTr("Show description")
                               checked: false
                               onCheckedChanged: {

                               }
                        }

                    }

                    RowLayout{
                        id:editCir
                        visible: false

                        Label{
                            text: " Select a landmark : "
                        }
                        ComboBox{
                            id:addCirInfoName
                            model: predefinedLandmarksList
                            property string landmark
                            currentIndex: -1
                            onCurrentIndexChanged: {
                                console.log(predefinedLandmarksList.get(currentIndex).role)
                            }
                        }

                        Button{
                            id:editBRCir
                            text: "Done"
                            tooltip: "Done"

                            onClicked:
                            {
                                if(addCirInfoName.currentIndex != -1 ){
                                     myContourDeformation.ui_setBRCircumference(main.selectedNode,predefinedLandmarksList.get(addCirInfoName.currentIndex).role )
                                     circumference.getBRCircumference()

                                }
                                editCir.visible = false
                            }
                        }
                        Button{
                            id:editJCir
                            text: "Done"
                            tooltip: "Done"

                            onClicked:
                            {
                                if(addCirInfoName.currentIndex != -1 ){
                                    myContourDeformation.ui_setJointCircumference(main.selectedNode,predefinedLandmarksList.get(addCirInfoName.currentIndex).role )
                                    circumference.getJointCircumference()
                                }
                                editCir.visible = false
                            }
                        }



                    }

                }
           }
    }

}
}
