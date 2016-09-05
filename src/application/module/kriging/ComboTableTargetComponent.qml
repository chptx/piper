import QtQuick 2.3
import QtQuick.Controls 1.2
import QtQuick.Layouts 1.0
import QtQuick.Dialogs 1.0




ColumnLayout {
    width:parent.width
    id: myComboTable
    property variant internalComboList
    property variant internalTableModel
    property variant internalComboSourceListModel
    property int tableHeight
    property int totalWidth

    signal addInTable(string  comboItem)
    signal setCurrentItem(string tableItem)
    signal removeCurrentItem(string tableItem)

    property real indexTable

    onIndexTableChanged: {
        myTable.selection.clear()
        console.log("onIndexTableChanged table target " + indexTable)
        if (indexTable>-1) {
            myTable.selection.select(indexTable, indexTable)
        }
        myTable.currentRow = indexTable
    }

    function clear() {
        myTable.selection.clear()
        myTable.currentRow=-1
        setCurrentItem("")
    }


    height: parent.height

    ComboBox {
        id: myCombo
        Layout.preferredWidth: totalWidth
        Layout.fillWidth : true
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
        Layout.preferredHeight: tableHeight
        Layout.preferredWidth: totalWidth
        Layout.fillWidth : true
        Layout.fillHeight : true
        anchors.top: myCombo.bottom
        anchors.bottom: myComboTable.bottom
        model: parent.internalTableModel
        headerVisible: true
        selectionMode: SelectionMode.SingleSelection
        TableViewColumn {
            role: "NameRole"
            title: "Name"
            movable: false
            resizable: true
        }
        TableViewColumn {
            role: "NbRole"
            title: "Nb"
            movable: false
            resizable: false
        }
        TableViewColumn {
            role: "AssocRole"
            title: "Source"
            movable: false
            resizable: true
            delegate: Item {
                ComboBox {
                    id: sourceCombo
                    enabled: false
                    anchors.fill:parent
                    model: internalComboSourceListModel
                    Component.onCompleted: {
                        currentIndex= find(myTable.model.getSource(styleData.row))
                        if (myTable.currentRow > -1 && myTable.currentRow === styleData.row)
                            sourceCombo.enabled=true
                    }
//                    onActivated: {
//                        console.log("onActivated : " + bodydimTableView.currentRow)
//                        if (bodydimTableView.currentRow > -1) {
//                            myBodySectionPersonalizing.setBodydimType(bodydimTableView.model.getName(bodydimTableView.currentRow),  typeCombo.textAt(index))
////                                                    bodydimTableView.selection.select(bodydimTableView.currentRow, bodydimTableView.currentRow)
//                        }
//                    }
                    Connections {
                        target: myTable
                        onCurrentRowChanged: {
                            if (myTable.currentRow > -1 && myTable.currentRow === styleData.row)
                                sourceCombo.enabled=true
                            else
                                sourceCombo.enabled=false
                        }
                    }
                }
            }
        }
        onCurrentRowChanged:  {
            if (currentRow > -1)
                myComboTable.setCurrentItem(model.get(currentRow))
        }

        //        //workaround https://bugreports.qt.io/browse/QTBUG-49787
        //        Connections {
        //            target: myTable.selection
        //            onSelectionChanged: {
        //                if (currentRow > -1 && active == true)
        //                    myComboTable.setCurrentItem(model.get(currentRow))
        //            }
        //       }


        Menu { id: contextMenu
            MenuItem {
                action: removeAction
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
                        if (typeof styleData.row === 'number') {
                            myTable.currentRow = styleData.row
                            if (mouse.button === Qt.RightButton) { // never true
                                contextMenu.popup()
                            }//if
                        }//if
                        mouse.accepted = false
                    }//onReleased
                }//MouseArea
            }//Rectangle
        }//rowDelegate
    }
    Action {
        id: removeAction
        text: qsTr("Remove")
        onTriggered: {
            myComboTable.removeCurrentItem(myTable.model.get(myTable.currentRow))
            myTable.selection.clear()
        }
    }
}

