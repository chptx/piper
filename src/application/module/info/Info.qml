import QtQuick 2.3
import QtQuick.Controls 1.2
import QtQuick.Layouts 1.0
import piper.Info 1.0

Item {

    Info {
        id: myInfo
    }

    Component.onCompleted: {
        visible = true;
    }

    RowLayout {
        anchors.fill: parent
        TextArea {
            anchors.fill: parent
            textFormat: TextEdit.RichText
            readOnly: true
            text:myInfo.info
        }
        Action {
            id: refreshAction
            text: qsTr("Refresh")
            shortcut: StandardKey.Refresh
            onTriggered: myInfo.updateInfo()
        }
        Button {
            Layout.alignment: Qt.AlignRight | Qt.AlignTop
            action: refreshAction
        }
    }
}
