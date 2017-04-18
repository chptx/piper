import QtQuick 2.5
import QtQuick.Controls 1.4

Label {
    id: root
    anchors.top: parent.top
    anchors.horizontalCenter: parent.horizontalCenter
    anchors.margins: 12

    rotation: -30
    text: "<b>&beta;eta</b>"
    color: "orangered"
    textFormat: Text.RichText
    Rectangle {
        anchors.centerIn: parent
        width: parent.width+5
        height: parent.height+5
        radius: 5
        color: "gray"
        opacity: 0.5
        z: -1
    }
}
