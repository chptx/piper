import QtQuick 2.3
import QtQuick.Controls 1.2
import QtQuick.Layouts 1.0
import QtQuick.Dialogs 1.0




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

    property int nbobjet: 2
    property int nbsize: 3




    height: parent.height

    ComboBox {
        id: myCombo
        property int occupation:1
        Layout.fillWidth : true
        Layout.fillHeight : true
//        Layout.minimumWidth: 100
//        Layout.preferredWidth: 150
        Layout.minimumHeight: 15/*((bodySectionGroup.Layout.minimumHeight-(parent.nbobjet+1)*myRect.margin)/parent.nbsize*occupation)*/
        Layout.preferredHeight: 17/*((bodySectionGroup.Layout.preferredHeight-(parent.nbobjet+1)*myRect.margin)/parent.nbsize*occupation)*/
        Layout.maximumHeight: 25/*((bodySectionGroup.Layout.preferredHeight-(parent.nbobjet+1)*myRect.margin)/parent.nbsize*occupation)*/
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
        property int occupation:2
        Layout.fillWidth : true
        Layout.fillHeight : true
//        Layout.minimumWidth: 100
//        Layout.preferredWidth: 150
        Layout.minimumHeight: 50/*((bodySectionGroup.Layout.minimumHeight-(parent.nbobjet+1)*myRect.margin)/parent.nbsize*occupation)*/
        Layout.preferredHeight: 60/*((bodySectionGroup.Layout.preferredHeight-(parent.nbobjet+1)*myRect.margin)/parent.nbsize*occupation)*/
        Layout.maximumHeight: 90/*((bodySectionGroup.Layout.preferredHeight-(parent.nbobjet+1)*myRect.margin)/parent.nbsize*occupation)*/
        model: parent.internalTableModel
        headerVisible: false
        selectionMode: SelectionMode.SingleSelection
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

