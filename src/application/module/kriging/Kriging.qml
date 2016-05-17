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
    }

    Action {
        id: applyKriging
        text: "ApplyKriging"
        shortcut: StandardKey.Refresh
        onTriggered: {
            if (myKriging.doKriging()===true) {
                myModelValidator.open()
            }
        }
    }

    ModelValidationDialog {
        id: myModelValidator
        text: context.getValidHistoryName("Model_Kriging")
        onAccepted: warningDialog.open()
    }


    MessageDialog {
        id: warningDialog
        title: "WARNING:"
        icon: StandardIcon.Warning
        text: "Kriging module does not support model History. History will be reset. Do you want to continue?"
        standardButtons: StandardButton.Yes | StandardButton.No
        onYes: myKriging.setResultinHistory(qsTr("*"+myModelValidator.text))
        onNo: context.logInfo(qsTr("Model is not saved in history"))
    }

}
