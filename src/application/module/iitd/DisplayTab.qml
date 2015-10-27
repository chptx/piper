import QtQuick 2.0
import QtQuick.Layouts 1.0
import Qt.labs.settings 1.0
import QtQuick.Controls 1.2
import QtQuick.Dialogs 1.1
import piper.Web 1.0
ScrollView {
    id: myDisplayTab

	
    horizontalScrollBarPolicy: Qt.ScrollBarAlwaysOff
    Layout.fillWidth: true

//    Component.onCompleted: {
//        sofaScene.statusChanged.connect(updateListViewModelNSelection)
//        sofaScene.statusChanged.connect(resetDisplayOptionsMenus)
//    }

    Rectangle {
        Web {
       id: myWebDisplay
    }

        Layout.fillWidth: true
        height:childrenRect.height

        ColumnLayout {
            Layout.fillWidth: true
            Layout.alignment: Qt.AlignTop
            Rectangle {

                Layout.fillWidth: true
                height:childrenRect.height

                GroupBox {
                    Layout.fillWidth: true
                    RowLayout {
                        ExclusiveGroup { id: radioGroup }

                        RadioButton {id: entitiesBtn; text: "Entities"; exclusiveGroup: radioGroup ;
                            onClicked:{
                                //myIitd.entityModelDisplay()
				myIitd.setEntityDisplayActivated(true)
                            }
                        }
                        RadioButton {id: fullModelBtn; text: "FullModel"; exclusiveGroup: radioGroup; checked: true ;
                            onClicked:{
                                //myIitd.setEntitiesActivated(sofaScene,false)
				myIitd.setEntityDisplayActivated(false)
                                myIitd.setFullModelActivated(sofaScene,true)
                                listView.enabled = false
                                entitiesButtonsColumn.enabled = false
                            }
                        }
                    }
                }
            }
            RowLayout {
                id: displayTools
                Layout.alignment: Qt.AlignTop
                Layout.fillWidth: true

                ColumnLayout {
                    id: buttonsColumn
                    width:childrenRect.width
                    ColumnLayout {
                        id: entitiesButtonsColumn
                        enabled:false
                        width:childrenRect.width

                        Button {
                            id: clearSelectionBtn
                            text: "none"
                            tooltip: "clear selection"

                            onClicked: {
                                listView.selection.clear()
                                myIitd.setEntitiesActivated(sofaScene,false)
                            }
                        }

                        Button {
                            id: selectAllBtn
                            text: "all"
                            tooltip: "select all"

                            onClicked: {
                                listView.selection.selectAll()
                                myIitd.setEntitiesActivated(sofaScene,true)
                            }
                        }

                        Button {
                            id: invertSelectionBtn
                            text: "invert"
                            tooltip: "invert selection"

                            onClicked: {
                                invertNSetSelectedEntitiesActivated()
                            }
                        }
                    }

                }
				TableView {
					id: listparamnames
					Layout.minimumHeight: 100
                    Layout.fillHeight: true
                    Layout.fillWidth: true
					clip: true
					focus: false
					headerVisible:true
                    selectionMode:SelectionMode.MultiSelection
                    model: myWebDisplay.getModel()

					function processClickedItem(index) {
						if(listparamnames.selection.contains(index)) {
							myIitd.selectiveEntityDisplay(index,true)
						}
						else {
							myIitd.selectiveEntityDisplay(index,false)
						}
					}

					TableViewColumn {
						id: valueColumn
						role: "ValueRole"
						title: "Entities"
						movable: false
						resizable: false
					} // TableViewColumn
                    onClicked:processClickedItem(row)
				} //
                /*TableView  {
                    id : listView

                    Layout.minimumHeight: 100
                    Layout.fillHeight: true
                    Layout.fillWidth: true
                    enabled: false
                    clip: true
                    //model: myIitd.SofaEntities(sofaScene)
                    focus: false
                    function activateItem(index) {
                        myIitd.setItemActivated(sofaScene,listView.model[index],true)
                    }
                    function processClickedItem(index) {
                        if(listView.selection.contains(index)){
                            myIitd.setItemActivated(sofaScene,listView.model[index],true)
                        }
                        else {
                           myIitd.setItemActivated(sofaScene,listView.model[index],false)
                        }
                    }

                    Component.onCompleted: {
                        listView.selection.selectAll()
                    }
                    TableViewColumn {
                        role: "text"
                        title: "Entities"
                    }
                    headerVisible:true
                    selectionMode:SelectionMode.MultiSelection
                    selection.onSelectionChanged :{
                    }
                    onClicked:processClickedItem(row)
                    onDoubleClicked:processClickedItem(row)
                }*/

                GroupBox {
                    id:elementBox
                    title: "Element"

                    ColumnLayout {
                        CheckBox {id: barsChkBx;  text: "1d Bars"; checked: true;
                            onClicked:
                            {
                                myIitd.setElementTypeActivated("bars",checked)
                            }
                        }
                        CheckBox {id: trianglesChkBx;  text: "2d Triangles"; checked: true;
                            onClicked:
                            {
                                myIitd.setElementTypeActivated("triangles",checked)
                            }
                        }
                        CheckBox {id: quadsChkBx;  text: "2d Quads"; checked: true;
                            onClicked:
                            {
                                myIitd.setElementTypeActivated("quads",checked)
                            }
                        }
                        CheckBox {id: tetraChkBx;  text: "3d Tetrahedra"; checked: true;
                            onClicked:
                            {
                                myIitd.setElementTypeActivated("tetrahedra",checked)
                            }
                        }
                        CheckBox {id: hexaChkBx; text: "3d Hexahedra"; checked: true;
                            onClicked:
                            {
                                myIitd.setElementTypeActivated("hexahedra",checked)
                            }
                        }
                        CheckBox {id: pentaChkBx; text: "3d Pentahedra"; checked: true;
                            onClicked:
                            {
                                myIitd.setElementTypeActivated("pentahedra",checked)
                            }
                        }
                        CheckBox { id: pyramidsChkBx; text: "3d Pyramids"; checked: true;
                            onClicked:
                            {
                                myIitd.setElementTypeActivated("pyramids",checked)
                            }
                        }
                    }
                }
            }
        }
    }





}
