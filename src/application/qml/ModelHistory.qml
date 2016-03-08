import QtQuick 2.0
import QtQuick.Layouts 1.1
import QtQuick.Controls 1.3
import piper.ModelHistory 1.0

Item {


    ModelHistory {
        id: myModelHistory
    }


    Action {
        id: backhistory
        checkable: true
        text: qsTr("History Back")
        tooltip: qsTr("History Back")
        iconSource: "qrc:///icon/arrow-left.png"
        onTriggered: {
            myModelHistory.backHistory()
        }
    }

    Action {
        id: resethistoryto
        checkable: true
        onTriggered: {
            myModelHistory.backHistory()
        }
    }

    Rectangle {
        anchors.top: parent.top
        anchors.topMargin: 5
        anchors.left: parent.left
        anchors.rightMargin: 5
        Layout.fillWidth: true
        height: 30
        ComboBox {
            id: modelhistory
            left: parent.left
            right: parent.right
            height: parent.height
            model: myModelHistory.getModel()
            onCurrentIndexChanged:myModelHistory.resetHistoryTo(currentText)


        }

        Button {
            id: buttonbackhistory
            anchors.top: modelhistory.top
            anchors.topMargin: margin
            anchors.left: loadbutton.left
            anchors.rightMargin: margin
            action: backhistory
        }
    }



}
