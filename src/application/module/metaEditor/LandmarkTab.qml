import QtQuick 2.0
import QtQuick.Layouts 1.0
import Qt.labs.settings 1.0
import QtQuick.Controls 1.2
import QtQuick.Dialogs 1.1

SplitView {
    id: myLandmarkTab
    anchors.fill: parent
    orientation: Qt.Horizontal
    Rectangle {
        Layout.fillWidth: true
        height:childrenRect.height

        ColumnLayout {

            Layout.fillWidth: true
            Layout.alignment: Qt.AlignTop
            RowLayout {
                id: displayTools
                Layout.alignment: Qt.AlignTop
                Layout.fillWidth: true

                ColumnLayout {
                    id: buttonsColumn
                    width:childrenRect.width
                    ColumnLayout {
                        id: landmarksButtonsColumn
                        width:childrenRect.width

                        Button {
                            id: clearSelectionBtn
                            text: "none"
                            tooltip: "clear selection"

                            onClicked: {
                                landmarksTableView.selection.clear();
                                myMetaEditor.landmarkDisplay(0, 'none');
                            }
                        }

                        Button {
                            id: selectAllBtn
                            text: "all"
                            tooltip: "select all"

                            onClicked: {
                                landmarksTableView.selection.selectAll();
                                myMetaEditor.landmarkDisplay(1, 'all');
                            }
                        }

                        function invertNSetSelectedLandmarksActivated(){
                            for(var i=0;i<landmarksTableView.model.length;i++){ // ou voir listView.selection.forEach(callback)
                                if(landmarksTableView.selection.contains(i)){
                                        landmarksTableView.selection.deselect(i)
                                        myMetaEditor.landmarkDisplay(0, landmarksList.get(i).landmark);
                                    }
                                else{
                                    landmarksTableView.selection.select(i)
                                    myMetaEditor.landmarkDisplay(1, landmarksList.get(i).landmark);
                                }
                            }
                        }

                        Button {
                            id: invertSelectionBtn
                            text: "invert"
                            tooltip: "invert selection"

                            onClicked: {
                                invertNSetSelectedLandmarksActivated()
                            }
                        }

                    }

                }

                ListModel{
                    id:landmarksList
                }

                TableView {
                    id: landmarksTableView
                    Layout.minimumHeight: 100
                    Layout.fillHeight: true
                    Layout.fillWidth: true
                    clip: true
                    focus: false
                    headerVisible:true
                    selectionMode:SelectionMode.MultiSelection
                    model: landmarksList
                    property variant vals;

                    function getList() {
                        vals = myMetaEditor.getLandmarkList();
                        for(var i =0; i<vals.length; i++){
                            landmarksList.append({landmark: vals[i]});
                        }
                        landmarksTableView.selection.selectAll();
                    }

                    function togglelandmarkDisplay(index) {
                        if(landmarksTableView.selection.contains(index)){
                           myMetaEditor.landmarkDisplay(1, landmarksList.get(index).landmark);
                        }
                        else {
                           myMetaEditor.landmarkDisplay(0, landmarksList.get(index).landmark);
                        }
                    }

                    TableViewColumn {
                        role: "landmark"
                        title: "Landmarks"
                    }

                    onClicked:togglelandmarkDisplay(row);

                    Component.onCompleted: {
                        getList();
                        landmarksTableView.selection.selectAll();
                    }
                }

                Button {
                    text: "Edit Landmarks"
                    tooltip: "Edit Landmarks"
                    checkable: true
                    onClicked: {
                        if(editSection.visible == true){
                            editSection.visible = false
                        }else{
                            editSection.visible = true
                        }
                    }
                }

            }
        }
    }
    Rectangle {
        id:editSection
        visible: false
        width: 250
        Text {
            id:editorHeading
            text: "LANDMARK EDITOR"
            anchors.left: parent.left
            anchors.top: parent.top
            width: parent.width
            horizontalAlignment : Text.AlignHCenter
        }
        ColumnLayout{
            width: parent.width
            anchors.top: editorHeading.bottom
            Layout.fillHeight: true
            RowLayout{
                width: parent.width
                Button{
                    text: "Node Picker"
                    tooltip: "Node Picker"
                    checkable: true
                    exclusiveGroup: group
                    iconSource: "qrc:///module/iitd/icon/cursor.png"
                    onClicked:{
                        myMetaEditor.setPickingType(0);
                    }
                }
            }
            RowLayout{
                Label {
                    text: "Name"
                }
                TextField {
                    id:addElementSetName;
                    placeholderText: qsTr("Name")
                }
                Button {
                    id: addElementSet
                    text: "Add"
                    tooltip: "Add"
                    onClicked: {
                        myMetaEditor.addElementSet(addElementSetName.text);
                        listView2.getList();
                    }
                }
            }
            RowLayout{
                ListModel{
                    id:elementSetList
                }

                TableView {
                    id: listView2
                    Layout.minimumHeight: 100
                    Layout.fillHeight: true
                    Layout.fillWidth: true
                    clip: true
                    focus: false
                    headerVisible:true
                    selectionMode:SelectionMode.MultiSelection
                    model: elementSetList
                    property variant vals;

                    function getList() {
                        elementSetList.clear();
                        vals = myMetaEditor.getElementSetList();
                        for(var i =0; i<vals.length; i++){
                            elementSetList.append({landmark: vals[i]});
                        }
                    }

                    function processClickedItem(index) {
                        myMetaEditor.elementSetDisplay(index)
                    }

                    TableViewColumn {
                        role: "landmark"
                        title: "Landmarks"
                    }
                    onClicked:processClickedItem(row)
                    Component.onCompleted: {
                        getList()
                    }
                }
            }
        }
    }
}
