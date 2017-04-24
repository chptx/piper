import QtQuick 2.0
import QtQml 2.2
import QtQuick.Controls 1.2
import QtQuick.Layouts 1.0
import SofaBasics 1.0
import SofaScene 1.0

import Piper 1.0
import piper.QTargetLoader 1.0

GroupBox {
    title: "Load"

    Layout.minimumWidth: 300

    property QTargetLoader targetLoader

    GridLayout {
        width: parent.width
        columns: 2
        Button {
            action: importTargetAction
            text: "Import targets..."
        }
        TargetInfo {
            Layout.row: 1
        }
        Button {
            id: loadButton
            Layout.alignment: Qt.AlignRight
            text: "Load"
            tooltip: "Load the current target list into the simulation"
            enabled: (0 !== project.targetSize())
            onClicked: targetLoader.process("Default")
            Connections {
                target: context
                onTargetChanged: {
                    loadButton.enabled = (0 !== project.targetSize());
                }
            }
        }
    }
}

//GroupBox {
//    title: "Load"

//    property QTargetLoader targetLoader

//    ListModel {
//        id: targetListModel
//        ListElement {
//            text: "Default"
//        }
//    }

//    GridLayout {
//        width: parent.width
//        columns: 2
//        ComboBox {
//            model: targetListModel
//        }

//        Button {
//            Layout.alignment: Qt.AlignRight
//            text: "Load"
//            tooltip: "Load target list"
//            onClicked: targetLoader.process("Default") // TODO: selection of a target list by name
//        }
//    }
//}
