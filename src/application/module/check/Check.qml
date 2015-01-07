import QtQuick 2.3
import QtQuick.Controls 1.2
import QtQuick.Layouts 1.0
import piper.Check 1.0

Item {

    Check {
        id: myCheck
    }

    Component.onCompleted: {
        visible = true;
    }

    property int margin: 10

    anchors.fill: parent
    TextArea {
        id: display
        anchors.fill: parent
        textFormat: TextEdit.RichText
        readOnly: true
        text:myCheck.info
        Button {
            anchors.top: parent.top
            anchors.topMargin: margin
            anchors.right: parent.right
            anchors.rightMargin: margin
            action: refreshAction
        }
    }

    Action {
        id: refreshAction
        text: qsTr("Refresh")
        shortcut: StandardKey.Refresh
        onTriggered: myCheck.check()
    }

}
