import QtQuick 2.3
import QtQuick.Controls 1.2
import QtQuick.Layouts 1.0
import QtQuick.Dialogs 1.0




ColumnLayout {
    width:parent.width
    id: myComboSpinTable
    property variant internalComboList
    property variant internalTableModel
    property int implicitTableHeight

    signal addInTable(string  comboItem)
    signal setCurrentItem(string tableItem)
    signal removeCurrentItem(string tableItem)
    signal setWeight(string tableItem, real weight)

    function clear() {
        myTable.selection.clear()
        myTable.currentRow=-1
        //setCurrentItem("")
    }

    function setCurrent( name) {
        myTable.selection.clear()
        myTable.currentRow = internalTableModel.get( name)
        if (myTable.currentRow > -1)
            myTable.selection.select(myTable.currentRow, myTable.currentRow)
    }

    height: parent.height

    ComboBox {
        id: myCombo
        Layout.fillWidth : true
        Layout.fillHeight : true
        model: parent.internalComboList
        onCurrentIndexChanged: {
            if (currentIndex >0) {
                myComboSpinTable.addInTable(myCombo.currentText)
            }
            myCombo.currentIndex=0
        }
    }

    TableView {
        id: myTable
        Layout.fillWidth : true
        Layout.fillHeight : true

        Layout.preferredHeight: implicitTableHeight
        model: parent.internalTableModel
        headerVisible: false
        selectionMode: SelectionMode.SingleSelection
        TableViewColumn {
            role: "NameRole"
            title: "Name"
            resizable: false
        }


        TableViewColumn {
            role:"WeightRole"
            title: "Weight"
            resizable: true
            movable: false
            delegate: Item {
                SpinBox {
                    id: weightspin
                    enabled: false
                    Layout.fillWidth : true
                    Layout.fillHeight : true
                    stepSize: 0.1
                    maximumValue: 1.0
                    minimumValue: 0.0
                    decimals: 2
                    onValueChanged: {
                        myComboSpinTable.setWeight(styleData.row, weightspin.value)
                    }
                    Component.onCompleted: {
                        value = myTable.model.getWeight(styleData.row)
                    }
                }
                Connections {
                    target: myTable
                    onCurrentRowChanged: {
                        if (myTable.currentRow > -1 && myTable.currentRow === styleData.row)
                            weightspin.enabled=true
                        else
                            weightspin.enabled=false
                    }
                }
//                Connections {
//                    target: myTable
//                    onModelChanged: {
//                        value = myTable.model.getWeight(styleData.row)
//                        if (myTable.currentRow > -1 && myTable.currentRow === styleData.row)
//                            weightspin.enabled=true
//                        else
//                            weightspin.enabled=false
//                    }
//                }
            }
        }


        onCurrentRowChanged:  {
            if (currentRow > -1)
                myComboSpinTable.setCurrentItem(model.getName(currentRow))
        }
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
        onModelChanged: {
            resizeColumnsToContents()
        }
    }
    Action {
        id: removeAction
        text: qsTr("Remove")
        onTriggered: {
            myComboSpinTable.removeCurrentItem(myTable.model.getName(myTable.currentRow))
            myTable.currentRow = -1
        }
    }
}

