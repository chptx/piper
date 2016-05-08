import QtQuick 2.3
import QtQuick.Controls 1.2
import QtQuick.Layouts 1.0
import QtQuick.Dialogs 1.2




ColumnLayout {
    width:parent.width
    id: myComboTable
    property variant internalComboList
    property variant internalTableModel
    property int implicitTableHeight
    property string title

    signal addInTable(string  comboItem)
    signal setCurrentItem(string tableItem)
    signal removeCurrentItem(string tableItem)
//    Label {
//        id: bodysegment1Text
//        anchors.left: parent.left
//        anchors.right: parent.right
//        width:parent.width
//        text: title
//        horizontalAlignment: TextInput.AlignHCenter
//    }

    ComboBox {
        id: myCombo
        Layout.fillWidth: true
        anchors.right: parent.right
        anchors.left: parent.left
        width:parent.width
        model: parent.internalComboList
        onCurrentIndexChanged: {
            if (currentIndex >0) {
                myComboTable.addInTable(myCombo.currentText)
            }
            myCombo.currentIndex=0
        }
    }

    TableView {
        id: myTable
        Layout.fillWidth: true
        anchors.right: parent.right
        anchors.left: parent.left
        width:parent.width
        model: parent.internalTableModel
        headerVisible: false
        selectionMode: SelectionMode.SingleSelection
        implicitHeight: myComboTable.implicitTableHeight
        TableViewColumn {
            role: "NameRole"
            title: "Name"
            resizable: false
        }
        onCurrentRowChanged: myComboTable.setCurrentItem(model.get(currentRow))
        Menu { id: contextMenu
            MenuItem {
                text: qsTr('Delete')
                action: deleteAction
            }
        }
        rowDelegate: Item {
            Rectangle {
                anchors {
                    left: parent.left
                    right: parent.right
                    verticalCenter: parent.verticalCenter
                }//anchors
                height: parent.height
                color: styleData.selected ? 'lightblue' : 'white'
                MouseArea {
                    anchors.fill: parent
                    acceptedButtons: Qt.RightButton
                    propagateComposedEvents: true
                    onReleased: {
                        myTable.currentRow = styleData.row
                        if (mouse.button === Qt.RightButton) {
                            contextMenu.popup()
                        }//if
                        mouse.accepted = false
                    }//onReleased
                }//MouseArea
            }//Rectangle
        }//rowDelegate
    }
    Action {
        id: deleteAction
        text: qsTr("Delete")
        onTriggered: {
            conlose.log("delete action")
            myComboTable.removeCurrentItem(model.get(currentRow))
        }
    }
}

