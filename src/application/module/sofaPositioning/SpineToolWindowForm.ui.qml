import QtQuick 2.0
import QtQuick.Controls 1.4
import QtQuick.Layouts 1.0

import Piper 1.0

ColumnLayout {
    property alias vertebraTableView: vertebraTableView
    property alias defaultButton: defaultButton
    property alias addButton: addButton
    property alias removeButton: removeButton
    property alias interactorButton: interactorButton
    RowLayout {
        Layout.fillWidth: true
        Label {text: "Initial control points:"}

        Item {
            id: item1
            Layout.fillWidth: true
        }

        Button {
            id: defaultButton
            text: qsTr("Default")
        }

    }
    TableView {
        id: vertebraTableView
        Layout.fillWidth: true
        Layout.fillHeight: true
        TableViewColumn {
            role: "vertebra"
            title: "Vertebra"
        }
        alternatingRowColors: true
        selectionMode: SelectionMode.MultiSelection
        headerVisible: false
    }

    RowLayout {
        id: rowLayout1
        width: 100
        height: 100
        Layout.fillWidth: true
        MouseInteractorToolButton {
            id: interactorButton
        }
        Item {
            id: item2
            Layout.fillWidth: true
        }

        Button {
            id: addButton
            iconSource: "qrc:///icon/list-add.png"
        }

        Button {
            id: removeButton
            iconSource: "qrc:///icon/list-remove.png"
        }

    }
}
