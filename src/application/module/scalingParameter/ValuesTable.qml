import Qt.labs.settings 1.0
import QtQuick.Dialogs 1.2
import QtQuick 2.3
import QtQuick.Window 2.2
import QtQuick.Controls 1.4
import QtQuick.Layouts 1.2
import QtQml.Models 2.2

import Piper 1.0
import piper.ScalingParameter 1.0

ModuleToolWindow
{
    title: "Scale factors values"
    //width : childrenRect.width + 20
    height : childrenRect.height + 20
    id: window

    property ScalingParameter _myScalingParameter


    TableView {
        id: listparamnames
        anchors.fill: parent
        selectionMode:SelectionMode.SingleSelection
        model: _myScalingParameter.getModel()

        TableViewColumn {
            id: nameColumn
            role: "NameRole"
            title: "Parameter Name"
            movable: false
            resizable: true
        } // TableViewColumn
        TableViewColumn {
            id: valueColumn
            role: "ValueRole"
            title: "Target Scaling Factor"
            movable: false
            resizable: false
            itemDelegate: editableDelegate
        } // TableViewColumn
    } // TableView

    Item {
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
                            if (styleData.role === "ValueRole")
                                _myScalingParameter.m_tablemodel.setData(styleData.row, styleData.column, loaderEditor.item.text)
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
    }

    Component.onCompleted: {
        adjustWindowSizeToContent(20, 20)
        height += 150;
        width += 200;
    }
}
