import QtQuick 2.3
import QtQuick.Controls 1.3
import QtQuick.Layouts 1.2

RowLayout {
    property Component contentItem : Label {text:"No content"}
    property Component controlItem : Label {text:"No control"}

    Loader {
        Layout.fillWidth: true
        Layout.fillHeight: true
        sourceComponent: contentItem
    }

    Loader {
        Layout.rightMargin: 5
        Layout.minimumWidth: 100
        anchors.top: parent.top
        sourceComponent: controlItem
    }
}


