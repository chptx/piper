import QtQuick 2.0
import QtQuick.Layouts 1.1
import QtQuick.Controls 1.3
import QtQuick.Dialogs 1.2
import QtQuick.Controls.Styles 1.4

Dialog {
    id: root

    title: "Model name"
    standardButtons: StandardButton.Ok | StandardButton.Cancel
    Component.onCompleted: {
        width=500;
    }

    onVisibleChanged: {
        if (visible)
            text=context.getValidHistoryName(text);
    }

    property alias text: modelname.text

    GridLayout {
        columns: 2
        rows: 2
        anchors.left: parent.left
        anchors.right: parent.right

        Label {
            id: label
            Layout.alignment: Qt.AlignLeft
            text: "Name of model in history:"
        }


        Button {
            id: validButton
            Layout.rowSpan: 2
            height:  parent.height
            anchors.bottom: parent.bottom
            action: validAction
        }

        TextField {
            id: modelname
            Layout.fillWidth: true
            focus: true
        }



        Action {
            id: validAction
            text: qsTr("Check")
            onTriggered: {
                root.text = context.getValidHistoryName(root.text)
            }
        }
    }
}
