import QtQuick 2.3
import QtQuick.Controls 1.3
import QtQuick.Layouts 1.1
import QtQuick.Dialogs 1.2
import QtQuick.Window 2.2
import Qt.labs.settings 1.0
import QtQuick 2.5

import Piper 1.0

ModuleToolWindow
{
    width : childrenRect.width + 20
    height : childrenRect.height + 20
    id: root
    visible: false
    color: "white"
    title: "Dimensions Target"

    property variant modelBodySection
    property variant modelBodyLength
    property bool showtarget
    signal targetValueChanged(int section, double newvalue)
    signal setCurrentItem(int row)

    function deselectAll() {
//        bodysectionTable.currentRow=-1
//        bodysectionTable.selection.clear()
//        bodylengthTable.currentRow=-1
//        bodylengthTable.selection.clear()
    }

    Component {
        id: editableDelegate
        Item {
            Text {
                width: parent.width
                anchors.margins: 4
                anchors.left: parent.left
                anchors.verticalCenter: parent.verticalCenter
                elide: styleData.elideMode
                text: styleData.value !== undefined ? styleData.value : ""
                color: styleData.textColor
                visible: !styleData.selected
            }
            Loader {
                id: loaderEditor
                anchors.fill: parent
                anchors.margins: 4
                Connections {
                    target: loaderEditor.item
                    onEditingFinished: {
                        if (styleData.role === "ValueTargetRole") {
                            tablemodelBodySection.setData(styleData.row, styleData.column, loaderEditor.item.text)
                            root.targetValueChanged(styleData.row, loaderEditor.item.text)
                            bodysectionTable.selection.clear()
                        }
                    }
                }
                sourceComponent: styleData.selected ? editor : null
                Component {
                    id: editor
                    TextInput {
                        id: textinput
                        color: styleData.textColor
                        text: styleData.value
                        MouseArea {
                            id: mouseArea
                            anchors.fill: parent
                            hoverEnabled: true
                            onClicked: textinput.forceActiveFocus()
                        }
                    }
                }
            }
        }
    }

    ColumnLayout {
        anchors.fill: parent
        TabView {
            anchors.fill: parent
            anchors.top: parent.top
            anchors.bottom: closeButton.top
            Tab {
                title: "Body Sections"
                TableView {
                    id: bodysectionTable
                    Layout.fillWidth: true
                    model: root.modelBodySection
                    headerVisible: true
                    selectionMode: SelectionMode.SingleSelection
                    TableViewColumn {
                        role: "NameDimRole"
                        title: "Body Dimension"
                        resizable: true
                        movable: false
                    }
                    TableViewColumn {
                        role: "TypeDimRole"
                        title: "Type"
                        resizable: true
                        movable: false
                    }
                    TableViewColumn {
                        role: "NameSectionRole"
                        title: "Body Section"
                        resizable: true
                        movable: false
                    }
                    TableViewColumn {
                        role: "ValueSourceRole"
                        title: "Value"
                        resizable: true
                        movable: false
                    }
                    TableViewColumn {
                        role: "ValueTargetRole"
                        title: "Target Value"
                        resizable: true
                        visible: root.showtarget
                        delegate: editableDelegate
                        movable: false
                    }
                    onCurrentRowChanged: root.setCurrentItem( currentRow)
                    onModelChanged: bodysectionTable.selection.clear()
                }
            }
            Tab {
                title: "Body Length"
                TableView {
                    id: bodylengthTable
                    Layout.fillWidth: true
                    model: root.modelBodyLength
                    headerVisible: true
                    selectionMode: SelectionMode.SingleSelection
                    TableViewColumn {
                        role: "NameDimRole"
                        title: "Body Dimension"
                        resizable: true
                        movable: false
                    }
                    TableViewColumn {
                        role: "ValueSourceLengthRole"
                        title: "Value"
                        resizable: true
                        movable: false
                    }
                    TableViewColumn {
                        role: "ValueTargetLengthRole"
                        title: "Target Value"
                        resizable: true
                        visible: root.showtarget
                        delegate: editableDelegate
                        movable: false
                    }
                    onCurrentRowChanged: root.setCurrentItem( currentRow)
                    onModelChanged: bodylengthTable.selection.clear()
                }
            }
        }
        Button {
            id: closeButton
            Layout.fillWidth: true
            text: "Close"
            onClicked: root.close()
        }
    }

    Component.onCompleted: {
        adjustWindowSizeToContent(20, 850)
    }

}

