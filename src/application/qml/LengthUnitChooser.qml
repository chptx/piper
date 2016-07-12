import QtQuick 2.0
import QtQuick.Controls 1.3

ComboBox {
    id: root
    currentIndex: 3
    model: ListModel {
        ListElement {text: "m"}
        ListElement {text: "dm"}
        ListElement {text: "cm"}
        ListElement {text: "mm"}
    }
}
