import QtQuick 2.3
import QtQuick.Controls 1.2
import QtQuick.Layouts 1.0
import QtQuick.Dialogs 1.0
import piper.ScalingParameter 1.0

Item {

    ScalingParameter {
        id: myScalingParameter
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
        text:myScalingParameter.info
        Button {
		   id: loadbutton
           anchors.top: parent.top
           anchors.topMargin: margin
           anchors.right: parent.right
           anchors.rightMargin: margin
           action: loadScalingParameter
        }
        Button {
		   id: applybutton
           anchors.top: loadbutton.bottom
           anchors.topMargin: margin
           anchors.left: loadbutton.left
           anchors.rightMargin: margin
           action: applyScalingParameter
        }
	}

    Action {
        id: applyScalingParameter
        text: qsTr("Apply Scaling")
        shortcut: StandardKey.Refresh
        onTriggered: myScalingParameter.doScaling()
    }
    Action {
        id: loadScalingParameter
        text: qsTr("Load Scaling Values")
        shortcut: StandardKey.Refresh
        onTriggered: openScalingValues.open()
    }

	FileDialog {
        id: openScalingValues
        title: qsTr("Open scaling values ...")
        nameFilters: ["Scaling Values files (*.txt)"]
		onAccepted: {
         console.log("Open scaling values")
         myScalingParameter.loadScaling(openScalingValues.fileUrl)
        }
    }
}
