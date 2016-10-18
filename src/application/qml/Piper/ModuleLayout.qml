import QtQuick 2.3
import QtQuick.Controls 1.3
import QtQuick.Layouts 1.2

RowLayout {
    property Component content : Label {text:"No content"}
    property Component toolbar : Label {text:"No toolbar"}

    Loader {
        Layout.fillWidth: true
        Layout.fillHeight: true
        sourceComponent: content
    }

    Loader {
        Layout.rightMargin: 5
        Layout.minimumWidth: 80
        Layout.fillHeight: true
        anchors.top: parent.top
        anchors.topMargin: 5
        sourceComponent: toolbar
    }
}


