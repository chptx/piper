import QtQuick 2.3
import QtQuick.Controls 1.2
import QtQuick.Layouts 1.0
import QtQuick.Dialogs 1.2

import VtkQuick 1.0
import piper.VtkDisplay 1.0

import piper.AnsurPersonalizing 1.0
import "qrc:///qml"

Item {

    AnsurPersonalizing {
        id: myAnsurPersonalizing
    }

    Component.onCompleted: {
        console.log(" onCompleted ")
        visible = true;
    }

    property int margin: 10
    SplitView {
        anchors.fill: parent
        orientation: Qt.Horizontal
        Rectangle{
            id: visDisplay
            Layout.minimumWidth : 400
            Layout.fillHeight : true
            Layout.fillWidth : true
            color : "black"
            Component.onCompleted : {
                visible = true;
            }
            VtkRenderWindow{
                id: ansurRenderWindow
                objectName : "ansurRenderWindow"
                anchors.fill : parent
                Component.onCompleted : {
                    ansurDisplay.frameBuffer = Qt.binding(function(){ return ansurRenderWindow })
                    ansurDisplay.initialize()
                    ansurDisplay.loadContextData()
                    ansurDisplay.display()
                }
            }

        }

        ColumnLayout {
            Layout.minimumWidth: 200
            Layout.fillHeight: true
            anchors.top: parent.top
            anchors.right: parent.right


            Label {
                id: bodySectionTitle
                Layout.fillWidth: true
                anchors.top: parent.top
                text: "Body Section"
                font.bold: true
                horizontalAlignment: TextInput.AlignHCenter
            }

            Button {
                id: loadButton
                Layout.fillWidth: true
                anchors.top: bodySectionTitle.bottom
                anchors.topMargin: margin
                action: importAnsurSection
            }


            Button {
                id: newBodySectionButton
                Layout.fillWidth: true
                anchors.top: loadButton.bottom
                anchors.topMargin: margin
                action: newSection
            }

            TableView {
                id: bodysectionTableView
                Layout.fillWidth: true
                Layout.minimumHeight: 150
                anchors.top: newBodySectionButton.bottom
                anchors.topMargin: margin
                anchors.left: parent.left
                anchors.rightMargin: margin
                model: myAnsurPersonalizing.getModel()
                headerVisible: false
                selectionMode: SelectionMode.SingleSelection
                TableViewColumn {
                    role: "NameRole"
                    title: "Name"
                    resizable: false
                }
                onCurrentRowChanged: myAnsurPersonalizing.setCurrent(model.get(currentRow))

                Label {
                    id: controlpointsTitle
                    Layout.fillWidth: true
                    anchors.top: bodysectionTableView.bottom
                    text: "Control Points"
                    font.bold: true
                    horizontalAlignment: TextInput.AlignHCenter
                }
                CheckBox {
                    id: optionCenter
                    anchors.top: controlpointsTitle.bottom
                    anchors.topMargin: margin
                    anchors.left: parent.left
                    anchors.rightMargin: margin
                    text: qsTr("at Center")
                    onClicked: myAnsurPersonalizing.optionCenter=checked
                    Component.onCompleted: checked = myAnsurPersonalizing.optionCenter
                    Connections {
                        target: myAnsurPersonalizing
                        onOptionCenterChanged: optionCenter.checked = myAnsurPersonalizing.optionCenter
                    }
                }



//                Menu { id: contextMenu
//                    MenuItem {
//                        text: qsTr('Delete')
//                        action: deleteAction
//                    }
//                }
//                rowDelegate: Item {
//                    Rectangle {
//                        anchors {
//                            left: parent.left
//                            right: parent.right
//                            verticalCenter: parent.verticalCenter
//                        }//anchors
//                        height: parent.height
//                        color: styleData.selected ? 'lightblue' : 'white'
//                        MouseArea {
//                            anchors.fill: parent
//                            acceptedButtons: Qt.RightButton
//                            propagateComposedEvents: true
//                            onReleased: {
//                                if (typeof styleData.row === 'number') {
//                                    bodysectionTableView.currentRow = styleData.row
//                                    if (mouse.button === Qt.RightButton) { // never true
//                                        contextMenu.popup()
//                                    }//if
//                                }//if
//                                mouse.accepted = false
//                            }//onReleased
//                        }//MouseArea
//                    }//Rectangle
//                }//rowDelegate
        }

        }
    }

    Action {
        id: importAnsurSection
        text: qsTr("Load Body Sections")
        shortcut: StandardKey.Refresh
        onTriggered:
            openBodySectionDialog.open()
    }

    Action {
        id: newSection
        text: qsTr("Add New Body Section")
        shortcut: StandardKey.Refresh
//        onTriggered:
//            openBodySectionDialog.open()
    }

    FileDialog {
        id: openBodySectionDialog
        title: qsTr("open Body Section file")
        onAccepted: {
            myAnsurPersonalizing.importAnsurSection(openBodySectionDialog.fileUrl)
            myAnsurPersonalizing.update();
        }
    }

}
