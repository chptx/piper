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

                ListModel{
                    id:landmarksList
                }

                TableView {
                    id: listView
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
                    }

                    function processClickedItem(index) {
                        if(listView.selection.contains(index)) {
                            myMetaEditor.frameDisplay(1,index+1)
                        }
                        else {
                            myMetaEditor.frameDisplay(0,index+1)
                        }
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
