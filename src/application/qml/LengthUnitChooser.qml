import QtQuick 2.0
import QtQuick.Layouts 1.1
import QtQuick.Controls 1.3
import QtQuick.Dialogs 1.2

ComboBox {
    id: lengthUnitCombo
    currentIndex: 3
    model: ListModel {
        ListElement {text: "m"}
        ListElement {text: "dm"}
        ListElement {text: "cm"}
        ListElement {text: "mm"}
    }
}