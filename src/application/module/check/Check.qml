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

    anchors.fill: parent
    TextArea {
        id: display
        anchors.fill: parent
        textFormat: TextEdit.RichText
        readOnly: true
        text:myCheck.info
        Button {
            anchors.top: parent.top
            anchors.topMargin: itemMargin
            anchors.right: parent.right
            anchors.rightMargin: itemMargin
            action: refreshAction
        }
    }

    Action {
        id: refreshAction
        text: qsTr("Refresh")
        shortcut: StandardKey.Refresh
        onTriggered: {
            myCheck.setDirty();
            myCheck.check();
        }
    }

}
