import QtQuick 2.3
import QtQuick.Controls 1.2
import QtQuick.Layouts 1.0
import QtQuick.Dialogs 1.2

import piper.Kriging 1.0
import "qrc:///qml"

Item {

    Kriging {
        id: myKriging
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
        text:myKriging.info
        Button {
            id: buttonapply
            anchors.top: parent.top
            anchors.topMargin: margin
            anchors.right: parent.right
            anchors.rightMargin: margin
            action: applyKriging
        }
        Button {
            anchors.top: buttonapply.bottom
            anchors.topMargin: margin
            anchors.right: parent.right
            anchors.rightMargin: margin
            action: applyANSUR_controlpoints
        }
    }

    Action {
        id: applyKriging
        text: qsTr("ApplyKriging")
        shortcut: StandardKey.Refresh
        onTriggered: {
            if (myKriging.doKriging()===true) {
                myModelValidator.open()
            }
        }
    }

    Action {
        id: applyANSUR_controlpoints
        text: qsTr("ANSUR_controlpoints")
        shortcut: StandardKey.Refresh
        onTriggered:
            openANSURDialog.open()
    }

    ModelValidationDialog {
        id: myModelValidator
        text: context.getValidHistoryName(qsTr("Model_Kriging"))
        onYes: warningDialog.open()
    }


    MessageDialog {
        id: warningDialog
        title: "WARNING:"
        icon: StandardIcon.Warning
        text: "Kriging module not supports model History. History will be reset. Do you want to continue?"
        standardButtons: StandardButton.Ok | StandardButton.Cancel
        onAccepted: myKriging.setResultinHistory(qsTr("*"+myModelValidator.text))
        onRejected: context.logInfo(qsTr("Model is not saved in history"))
    }

    FileDialog {
        id: openANSURDialog
        title: qsTr("open ANSUR_Section file")
        onAccepted: {
            myKriging.doANSUR_controlpoint(openANSURDialog.fileUrl)
        }
    }

}
