import QtQuick 2.0
import QtQuick.Layouts 1.0
import Qt.labs.settings 1.0
import QtQuick.Controls 1.2
import QtQuick.Dialogs 1.1

ScrollView {
    id: myToolsTab
    Layout.fillWidth: true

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
                    id:framesList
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
                    model: framesList
                    property variant vals;

                    function getList() {
                        vals = myMetaEditor.getFrameList();
                        for(var i =0; i<vals.length; i++){
                            framesList.append({contour: vals[i]});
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
                        role: "frames"
                        title: "Frames"
                    }
                    onClicked:processClickedItem(row)
                    Component.onCompleted: {
                        getList()
                    }
                }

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
                            elementSetList.append({elementSets: vals[i]});
                        }
                    }

                    function processClickedItem(index) {
                        myMetaEditor.elementSetDisplay(index)
                    }

                    TableViewColumn {
                        role: "elementSets"
                        title: "Element Sets"
                    }
                    onClicked:processClickedItem(row)
                    Component.onCompleted: {
                        getList()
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


                /*
                GroupBox{
                    title:"Frame Line Options"
                    RowLayout{
                        Label{ text:"Width"}
                        SpinBox { id: lineWidth;
                            decimals: 2
                            minimumValue: 0
                            maximumValue: 999
                            stepSize: 1
                            value: 3.00
                            onValueChanged: {
                                updateLine()
                            }
                        }
                    }
                }*/

            }
        }        
    }
}
