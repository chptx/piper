import QtQuick 2.0
import QtQuick.Layouts 1.0
import Qt.labs.settings 1.0
import QtQuick.Controls 1.2
import QtQuick.Dialogs 1.1

ScrollView {
    id: myDisplayTab
    horizontalScrollBarPolicy: Qt.ScrollBarAlwaysOff
    Layout.fillWidth: true

    Rectangle {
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
                                myMetaEditor.modelDisplay(1)
                                entitiesTableView.enabled = true
                                entitiesButtonsColumn.enabled = true
                            }
                        }
                        RadioButton {id: fullModelBtn; text: "FullModel"; exclusiveGroup: radioGroup; checked: true ;
                            onClicked:{
                                myMetaEditor.modelDisplay(0)
                                entitiesTableView.enabled = false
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
                        width:childrenRect.width
                        enabled: false
                        Button {
                            id: clearSelectionBtn
                            text: "none"
                            tooltip: "clear selection"

                            onClicked: {
                                entitiesTableView.selection.clear();
                                myMetaEditor.entityDisplay(0, 'none');
                            }
                        }

                        Button {
                            id: selectAllBtn
                            text: "all"
                            tooltip: "select all"

                            onClicked: {
                                entitiesTableView.selection.selectAll();
                                myMetaEditor.entityDisplay(1, 'all');
                            }
                        }

                        function invertNSetSelectedEntitiesActivated(){
                            for(var i=0;i<entitiesTableView.model.length;i++){ // ou voir listView.selection.forEach(callback)
                                if(entitiesTableView.selection.contains(i)){
                                        entitiesTableView.selection.deselect(i)
                                        myMetaEditor.entityDisplay(0, entitiesList.get(i).entity);
                                    }
                                else{
                                    entitiesTableView.selection.select(i)
                                    myMetaEditor.entityDisplay(1, entitiesList.get(i).entity);
                                }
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

                ListModel{
                    id:entitiesList
                }

                TableView {
                    id: entitiesTableView
                    enabled:false
                    Layout.minimumHeight: 100
                    Layout.fillHeight: true
                    Layout.fillWidth: true
                    clip: true
                    focus: false
                    headerVisible:true
                    selectionMode:SelectionMode.MultiSelection
                    model: entitiesList
                    property variant vals;

                    function getList() {
                        vals = myMetaEditor.getEntityList();
                        for(var i =0; i<vals.length; i++){
                            entitiesList.append({entity: vals[i]});
                        }
                        entitiesTableView.selection.selectAll();
                    }

                    function toggleEntityDisplay(index) {
                        if(entitiesTableView.selection.contains(index)){
                           myMetaEditor.entityDisplay(1, entitiesList.get(index).entity);
                        }
                        else {
                           myMetaEditor.entityDisplay(0, entitiesList.get(index).entity);
                        }
                    }

                    TableViewColumn {
                        role: "entity"
                        title: "Entities"
                    }

                    onClicked:toggleEntityDisplay(row);

                    Component.onCompleted: {
                        getList();
                        entitiesTableView.selection.selectAll();
                    }
                }

                GroupBox {
                    id:elementBox
                    title: "Element"

                    ColumnLayout {
                        CheckBox {id: barsChkBx;  text: "1d Bars"; checked: true;
                            onClicked:
                            {
                                myMetaEditor.setElementTypeActivated("bars",checked)
                            }
                        }
                        CheckBox {id: trianglesChkBx;  text: "2d Triangles"; checked: true;
                            onClicked:
                            {
                                myMetaEditor.setElementTypeActivated("triangles",checked)
                            }
                        }
                        CheckBox {id: quadsChkBx;  text: "2d Quads"; checked: true;
                            onClicked:
                            {
                                myMetaEditor.setElementTypeActivated("quads",checked)
                            }
                        }
                        CheckBox {id: tetraChkBx;  text: "3d Tetrahedra"; checked: true;
                            onClicked:
                            {
                                myMetaEditor.setElementTypeActivated("tetrahedra",checked)
                            }
                        }
                        CheckBox {id: hexaChkBx; text: "3d Hexahedra"; checked: true;
                            onClicked:
                            {
                                myMetaEditor.setElementTypeActivated("hexahedra",checked)
                            }
                        }
                        CheckBox {id: pentaChkBx; text: "3d Pentahedra"; checked: true;
                            onClicked:
                            {
                                myMetaEditor.setElementTypeActivated("pentahedra",checked)
                            }
                        }
                        CheckBox { id: pyramidsChkBx; text: "3d Pyramids"; checked: true;
                            onClicked:
                            {
                                myMetaEditor.setElementTypeActivated("pyramids",checked)
                            }
                        }
                    }
                }
            }
        }
    }



}
