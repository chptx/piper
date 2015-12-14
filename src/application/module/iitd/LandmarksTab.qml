import QtQuick 2.0
import QtQuick.Layouts 1.0
import Qt.labs.settings 1.0
import QtQuick.Controls 1.2
import QtQuick.Dialogs 1.1

import piper.LandmarksTable 1.0

ScrollView {
    id: myLandmarksTab
    horizontalScrollBarPolicy: Qt.ScrollBarAlwaysOff
    Layout.fillWidth: true


    Rectangle {
        LandmarksTable {
           id: myLandmarksTable
        }
        Layout.fillWidth: true
        height:childrenRect.height

        RowLayout{
            ColumnLayout {
                Layout.fillWidth: true
                Layout.alignment: Qt.AlignTop
                RowLayout {
                    id: displayTools
                    Layout.alignment: Qt.AlignTop
                    Layout.fillWidth: true

                    TableView {
                        objectName: "Landmarks"
                        id: listparamnames
                        Layout.minimumHeight: 100
                        Layout.fillHeight: true
                        Layout.fillWidth: true
                        clip: true
                        focus: false
                        headerVisible:true
                        selectionMode:SelectionMode.MultiSelection
                        model: myLandmarksTable.getModel()

                        function processClickedItem(index) {

                        }

                        TableViewColumn {
                            id: valueColumn
                            role: "ValueRole"
                            title: "Landmarks"
                            movable: false
                            resizable: false
                        }
                        onClicked:processClickedItem(row)
                    }
                }
            }
            ColumnLayout{
                GroupBox{
                    title:"Add Landmark"
                    ColumnLayout{
                        RowLayout{
                            Label {
                                text: "Name"
                            }
                            TextField { id:landmarkName;
                                placeholderText: qsTr("Landmark Name")
                            }
                        }
                        Button {
                            id: addLandmark
                            text: "Add Landmark"
                            tooltip: "Add Landmark"
                            onClicked: {
                                myIitd.addLandmark(landmarkName.text);
                            }
                        }
                    }
                }
            }
        }
    }
}
