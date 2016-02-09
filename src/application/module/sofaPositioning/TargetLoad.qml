import QtQml 2.2
import QtQuick 2.0
import QtQuick.Controls 1.2
import QtQuick.Layouts 1.0
import SofaBasics 1.0
import SofaScene 1.0

GroupBox {
    title: "Load"

    property var targetLoader

    ListModel {
        id: targetListModel
        ListElement {
            name: "Default"
        }
    }

    GridLayout {
        width: parent.width
        columns: 2
        ComboBox {
            model: targetListModel
        }

        Button {
            text: "Load"
            tooltip: "Load target list"
            onClicked: targetLoader.process("Default") // TODO: selection of a target list by name
        }
    }
}
