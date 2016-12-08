import QtQuick 2.0
import QtQuick.Layouts 1.1
import QtQuick.Controls 1.3
import QtQuick.Dialogs 1.2
import QtQuick.Controls.Styles 1.4

Dialog {
    id: root

    title: "Save Control points source and target"
    standardButtons: StandardButton.Ok | StandardButton.Cancel
    Component.onCompleted: {
        width=500;
    }

    property alias text: name.text

    GridLayout {
        columns: 2
        rows: 2
        anchors.left: parent.left
        anchors.right: parent.right

        Label {
            id: label
            Layout.alignment: Qt.AlignLeft
            text: "Name :"
        }
        TextField {
            id: name
            Layout.fillWidth: true
            focus: true
        }
    }
}
