import QtQuick 2.3
import QtQuick.Controls 1.2
import QtQuick.Layouts 1.0
import piper.BodyDimPers 1.0

Item {

   // BodyDimPers {
    //    id: myBodyDimPers
   // }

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
        text:myBodyDimPers.info
        Button {
           anchors.top: parent.top
           anchors.topMargin: margin
           anchors.right: parent.right
           anchors.rightMargin: margin
           action: applyBodyDimPers
        }
    }

    Action {
        id: applyBodyDimPers
        text: qsTr("applyBodyDimPers")
        shortcut: StandardKey.Refresh
        onTriggered: myBodyDimPers.doBodyDimPers()
    }

}
