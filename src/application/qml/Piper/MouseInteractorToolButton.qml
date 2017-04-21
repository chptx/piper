import QtQuick 2.0
import QtQuick.Controls 1.4

ToolButton {
    id: root
    checkable: true
    iconSource: "qrc:/icon/cursor.png"
    /// set the default interactor to come back to when this one is clicked again
    property bool isCurrentInteractor: false
    Label {
        anchors.fill: parent
        anchors.margins: 2
        horizontalAlignment: Text.AlighLeft
        verticalAlignment: Text.AlignBottom
        text: parent.text
        font.pixelSize: 10
    }
}
