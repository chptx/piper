import QtQuick 2.0
import QtQml 2.2
import QtQuick.Controls 1.2
import QtQuick.Layouts 1.0
import SofaBasics 1.0
import SofaScene 1.0

import piper.QTargetLoader 1.0

Button {

    property QTargetLoader targetLoader

    Layout.alignment: Qt.AlignRight
    text: "Load"
    tooltip: "Load target list"
    onClicked: targetLoader.process("Default")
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
