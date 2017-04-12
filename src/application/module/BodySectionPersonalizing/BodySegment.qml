import Qt.labs.settings 1.0
import QtQuick.Dialogs 1.2
import QtQuick 2.3
import QtQuick.Window 2.2
import QtQuick.Controls 1.4
import QtQuick.Layouts 1.2
import Piper 1.0

Item {
    id: viapointProp
    property int currentviapoint: -1
    property string currentsegment: ""
    Layout.fillWidth : true
    ColumnLayout {
        Layout.fillWidth : true
        width: 340
        anchors.margins : itemMargin

        Button {
            id: newViaPointButton
            Layout.fillWidth : true
            anchors.margins : itemMargin
            action: newViaPointAction
        }
        TableView {
            id: viapointTable
            Layout.fillWidth : true
            Layout.fillHeight : true
            Layout.preferredHeight: 110
            model: _myBodySectionPersonalizing.viapoint
            headerVisible: true
            selectionMode: SelectionMode.SingleSelection
            currentRow: -1

            TableViewColumn {
                id: col_name
                role: "NameRole"
                title: "Name"
                movable: false
                resizable: false
                width: 115
            }
            TableViewColumn {
                id: col_cpviapoint
                role:"cpViaPointRole"
                title: "C.P. on viapoint"
                resizable: true
                movable: false
                width: 110
                delegate: Item {
                    CheckBox {
                        id: checkCpViaPoint
                        enabled: viapointTable.currentRow === styleData.row
                        anchors.centerIn:parent
                        Component.onCompleted: {
                            checked= viapointTable.model.get(styleData.row).cpViaPointRole                            
                        }
                        onClicked: {
                            _myBodySectionPersonalizing.setViapointCP(viapointTable.currentRow, checked)
                        }
                    }
                }
            }

            TableViewColumn {
                id: col_cplandmark
                role:"cpLandmarkRole"
                title: "C.P. on landmarks"
                resizable: false
                movable: false
                width: 110
                delegate: Item {
                    CheckBox {
                        id: checkCpLandmark
                        enabled: viapointTable.currentRow === styleData.row
                        anchors.centerIn:parent
                        Component.onCompleted: {
                            checked= viapointTable.model.get(styleData.row).cpLandmarkRole
                        }
                        onClicked: {
                            _myBodySectionPersonalizing.setLandmarkCP(viapointTable.currentRow, checked)
                        }
                    }
                }
            }
            onCurrentRowChanged: {
                viapointProp.currentviapoint = currentRow
            }
//            onModelChanged: {
//                if (currentsegment !== _myBodySectionPersonalizing.currentComponent) {
//                    currentsegment = _myBodySectionPersonalizing.currentComponent
//                    viapointTable.selection.clear()
//                    viapointTable.currentRow = -1
//                    viapointProp.currentviapoint = -1
//                }
//                if (viapointProp.currentviapoint > -1) {
//                    viapointTable.selection.select(viapointProp.currentviapoint, viapointProp.currentviapoint)
//                     _myAnthropoModelDisplay.highlightSourceSegmentViaPoint(_myBodySectionPersonalizing.currentComponent, viapointProp.currentviapoint, true, true)
//                    landamrksComboTable.internalTableModel = viapointTable.model.getLandmarksModel(viapointProp.currentviapoint)
//                }
//            }

            Menu { id: contextMenuViaPoint
//                MenuItem {
//                    action: newViaPointAction
//                }
                MenuItem {
                    action: deleteViaPointAction
                }
            }
            rowDelegate: Item {
                Rectangle {
                    anchors {
                        left: parent.left
                        right: parent.right
                        verticalCenter: parent.verticalCenter
                    }
                    height: parent.height
                    color: styleData.selected ? 'lightblue' : 'white'
                    MouseArea {
                        anchors.fill: parent
                        acceptedButtons: Qt.RightButton
                        propagateComposedEvents: true
                        onReleased: {
                            if (typeof styleData.row === 'number') {
                                viapointTable.currentRow = styleData.row
                                if (mouse.button === Qt.RightButton) {
                                   contextMenuViaPoint.popup()
                                }//if
                            }//if
                            mouse.accepted = false
                        }//onReleased
                    }//MouseArea
                }//Rectangle
            }//rowDelegate
        }

        ComboTableComponent {
            id: landamrksComboTable
            Layout.fillWidth : true
            implicitTableHeight: 90
            enabled: viapointProp.currentviapoint!= -1

            internalComboList: _myBodySectionPersonalizing.hbmlandmarks
            internalTableModel: _myBodySectionPersonalizing.viapoint.getLandmarksModel(viapointProp.currentviapoint)
            onAddInTable: {
                _myBodySectionPersonalizing.addLandmarks(viapointTable.currentRow, comboItem)
                _myAnthropoModelDisplay.highlightSourceSegmentViaPoint(_myBodySectionPersonalizing.currentComponent, viapointProp.currentviapoint, true, true)
            }
            onRemoveCurrentItem: {
                _myBodySectionPersonalizing.removeLandmarks(viapointTable.currentRow, tableItem)
                _myAnthropoModelDisplay.highlightSourceSegmentViaPoint(_myBodySectionPersonalizing.currentComponent, viapointProp.currentviapoint, true, true)
            }

        }
    }

    onCurrentviapointChanged: {
        if (viapointProp.currentviapoint >-1) {
            _myAnthropoModelDisplay.highlightSourceSegmentViaPoint(_myBodySectionPersonalizing.currentComponent, viapointProp.currentviapoint, true, true)
            landamrksComboTable.internalTableModel = viapointTable.model.getLandmarksModel(viapointProp.currentviapoint)
            viapointTable.selection.clear()
            viapointTable.selection.select(viapointProp.currentviapoint, viapointProp.currentviapoint)
            viapointTable.currentRow = viapointProp.currentviapoint
        }
    }

    Connections {
        target: _myBodySectionPersonalizing
        onCurrentComponentChanged: {
            if (currentsegment !== _myBodySectionPersonalizing.currentComponent) {
                currentsegment = _myBodySectionPersonalizing.currentComponent
                viapointTable.selection.clear()
                viapointTable.currentRow = -1
                viapointProp.currentviapoint = -1
            }
            if (viapointProp.currentviapoint > -1) {
                viapointTable.selection.select(viapointProp.currentviapoint, viapointProp.currentviapoint)
                 _myAnthropoModelDisplay.highlightSourceSegmentViaPoint(_myBodySectionPersonalizing.currentComponent, viapointProp.currentviapoint, true, true)
                landamrksComboTable.internalTableModel = viapointTable.model.getLandmarksModel(viapointProp.currentviapoint)
            }
        }
    }

    Action {
        id: newViaPointAction
        text: qsTr("Add New Via-point")
        onTriggered: {
            _myBodySectionPersonalizing.insertViapoint(viapointProp.currentviapoint+1)
            viapointProp.currentviapoint = viapointProp.currentviapoint + 1
        }
    }
    Action {
        id: deleteViaPointAction
        text: qsTr("delete current Via-point")
        onTriggered: {
            console.log("deleteViaPointAction " + viapointProp.currentviapoint + " - " + viapointTable.rowCount)
//            if (viapointProp.currentviapoint === 0 && viapointTable.rowCount > 1) {
//                viapointProp.currentviapoint = -1
//                viapointProp.currentviapoint = 0
//            }
//            else if (viapointProp.currentviapoint === 0 && viapointTable.rowCount === 1) {
//                viapointProp.currentviapoint = -1
//            }
//            else
            viapointProp.currentviapoint = viapointProp.currentviapoint - 1
            _myBodySectionPersonalizing.removeViapoint(viapointProp.currentviapoint+1)
        }
    }


}
