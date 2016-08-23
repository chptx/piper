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

    SplitView {
        anchors.fill: parent
        orientation: Qt.Horizontal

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
                        onClicked: {
                           for(var i = 1; i < parent.children.length - 1; ++i) {
                              parent.children[i].visible = !parent.children[i].visible
                           }
                        }
                        onDoubleClicked:{
                            console.log(model.role)
                            console.log(model.level )
                            console.log(model.subNode )
                            row.color = "steelblue"
                        }
                        Component.onCompleted: {
                            for(var i = 1; i < parent.children.length - 1; ++i) {
                               parent.children[i].visible = !parent.children[i].visible
                            }
                        }
                        Rectangle{
                            id:row
                            color:"transparent"
                            height: 1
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

                  Button {
                     text: "Display Contour Hierarchy"

                     onClicked: {
                         objModel.clear()
                         objModel.append({role: qsTr("Pelvis Root"), "level": 0, "subNode": []})
                         var current = objModel.get(0)
                         var parent = current

                         current.subNode.append({role: qsTr("Hip Left"), "level": 1, "subNode": []})
                         current = current.subNode.get(0)
                         current.subNode.append({role: qsTr("Thigh left"), "level": 2, "subNode": []})
                         current = current.subNode.get(0)
                         current.subNode.append({role: qsTr("Knee left"), "level": 3, "subNode": []})
                         current = current.subNode.get(0)
                         current.subNode.append({role: qsTr("Calf left"), "level": 4, "subNode": []})
                         current = current.subNode.get(0)
                         current.subNode.append({role: qsTr("Ankle left"), "level": 5, "subNode": []})
                         current = current.subNode.get(0)
                         current.subNode.append({role: qsTr("Foot left"), "level": 6, "subNode": []})

                         current = parent
                         current.subNode.append({role: qsTr("Hip Right"), "level": 1, "subNode": []})
                         current = current.subNode.get(1)
                         current.subNode.append({role: qsTr("Thigh right"), "level": 2, "subNode": []})
                         current = current.subNode.get(0)
                         current.subNode.append({role: qsTr("Knee right"), "level": 3, "subNode": []})
                         current = current.subNode.get(0)
                         current.subNode.append({role: qsTr("Calf right"), "level": 4, "subNode": []})
                         current = current.subNode.get(0)
                         current.subNode.append({role: qsTr("Ankle right"), "level": 5, "subNode": []})
                         current = current.subNode.get(0)
                         current.subNode.append({role: qsTr("Foot right"), "level": 6, "subNode": []})

                         current = parent
                         current.subNode.append({role: qsTr("Pelvis Joint"), "level": 1, "subNode": []})
                         current = current.subNode.get(2)
                         current.subNode.append({role: qsTr("Lumbar "), "level": 2, "subNode": []})
                         current = current.subNode.get(0)
                         current.subNode.append({role: qsTr(" T Joint "), "level": 3, "subNode": []})
                         current = current.subNode.get(0)
                         current.subNode.append({role: qsTr("Thorax"), "level": 4, "subNode": []})
                         current = current.subNode.get(0)
                         parent = current

                         current.subNode.append({role: qsTr("Shoulder left"), "level": 5, "subNode": []})
                         current = current.subNode.get(0)
                         current.subNode.append({role: qsTr("Humorous left"), "level": 6, "subNode": []})
                         current = current.subNode.get(0)
                         current.subNode.append({role: qsTr("Elbow left"), "level": 7, "subNode": []})
                         current = current.subNode.get(0)
                         current.subNode.append({role: qsTr("Forearm left"), "level": 8, "subNode": []})
                         current = current.subNode.get(0)
                         current.subNode.append({role: qsTr("Wrist left"), "level": 9, "subNode": []})
                         current = current.subNode.get(0)
                         current.subNode.append({role: qsTr("Hand left"), "level": 10, "subNode": []})

                         current = parent
                         current.subNode.append({role: qsTr("Shoulder right"), "level": 5, "subNode": []})
                         current = current.subNode.get(1)
                         current.subNode.append({role: qsTr("Humorous right"), "level": 6, "subNode": []})
                         current = current.subNode.get(0)
                         current.subNode.append({role: qsTr("Elbow right"), "level": 7, "subNode": []})
                         current = current.subNode.get(0)
                         current.subNode.append({role: qsTr("Forearm right"), "level": 8, "subNode": []})
                         current = current.subNode.get(0)
                         current.subNode.append({role: qsTr("Wrist right"), "level": 9, "subNode": []})
                         current = current.subNode.get(0)
                         current.subNode.append({role: qsTr("Hand right"), "level": 10, "subNode": []})

                         current = parent
                         current.subNode.append({role: qsTr("Cervical "), "level": 5, "subNode": []})
                         current = current.subNode.get(2)
                         current.subNode.append({role: qsTr("Neck"), "level": 6, "subNode": []})
                         current = current.subNode.get(0)
                         current.subNode.append({role: qsTr("Head Joint"), "level": 7, "subNode": []})
                         current = current.subNode.get(0)
                         current.subNode.append({role: qsTr("Head"), "level": 8, "subNode": []})
                     }
                  }
                  Row{
                      Button{
                          text: "Add Attribute"
                          onClicked: {
                                box.visible = true
                          }
                      }
                      Button{
                          text: "Edit Attribute"
                          onClicked: {

                          }
                      }
                      Button {
                          text: "Remove Attribute"
                          onClicked: {

                          }
                      }
                  }
                  Dialog {
                      id : box
                      visible: false
                      title: "Add Atrribute"

                      contentItem: Rectangle {
                          implicitWidth: 350
                          implicitHeight: 100
                          Column{
                              Row{
                                  Text {
                                          text: qsTr("Enter attribute name")
                                  }
                                  TextField {
                                          placeholderText: qsTr("Enter attribute name ")
                                  }
                              }
                              Row{
                                  Text {
                                          text: qsTr("Enter attribute value")
                                  }
                                  TextField {
                                          placeholderText: qsTr("Enter attribute value ")
                                  }
                              }
                              Button {
                                text: "OK"
                                onClicked:{}
                              }
                          }
                      }
                  }
               }

            }

            ColumnLayout{
                anchors.top: main.top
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
                                Layout.minimumHeight: 100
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
                        Rectangle{
                            color:"blue"
                            height:50
                            width:100
                        }
                    }
                }
                CollapsibleGroupBox{
                    Layout.fillWidth: true
                    title: "Special Landmarks"
                    ColumnLayout{
                        Rectangle{
                            color:"green"
                            height:50
                            width:100
                        }
                    }
                }
                CollapsibleGroupBox{
                    Layout.fillWidth: true
                    title: "Circumference"
                    ColumnLayout{
                        Rectangle{
                            color:"yellow"
                            height:50
                            width:100
                        }
                    }
                }
            }
    }
}
