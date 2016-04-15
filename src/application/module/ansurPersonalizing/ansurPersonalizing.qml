import QtQuick 2.3
import QtQuick.Controls 1.2
import QtQuick.Layouts 1.0
import QtQuick.Dialogs 1.2

import piper.AnsurPersonalizing 1.0
import "qrc:///qml"

Item {

    AnsurPersonalizing {
        id: myAnsurPersonalizing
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
        text:myAnsurPersonalizing.info
        Button {
            anchors.top: buttonapply.bottom
            anchors.topMargin: margin
            anchors.right: parent.right
            anchors.rightMargin: margin
            action: importAnsurSection
        }
    }


    Action {
        id: importAnsurSection
        text: qsTr("ANSUR_controlpoints")
        shortcut: StandardKey.Refresh
        onTriggered:
            openANSURDialog.open()
    }

    FileDialog {
        id: openANSURDialog
        title: qsTr("open ANSUR_Section file")
        onAccepted: {
            myAnsurPersonalizing.importAnsurSection(openANSURDialog.fileUrl)
        }
    }

}
