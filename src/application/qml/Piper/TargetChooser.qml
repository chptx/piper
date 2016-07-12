import QtQuick 2.0
import QtQuick.Controls 1.3

ComboBox {
    id: root
    currentIndex: -1
    model: targetTableModel
    textRole: "display"
}
