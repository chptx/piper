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

	ListModel {
		id: parammodel
		ListElement {
		    name: "param1"
		    value: "1.0"
		}
		ListElement {
		    name: "param2"
		    value: "1.0"
		}
		ListElement {
		    name: "param3"
		    value: "1.0"
		}
	} // ListModel

	

	SplitView {
	    Layout.fillHeight: true
	    Layout.fillWidth: true
		Layout.minimumHeight: 100
		anchors.fill: parent
	    orientation: Qt.Vertical
				TableView {
					id: listparamnames
					Layout.fillHeight: true
					Layout.minimumWidth: 30
					selectionMode:SelectionMode.NoSelection
					model: myScalingParameter.getModel()
					TableViewColumn {
						id: nameColumn
					    role: "NameRole"
					    title: "Parameter Name"
						movable: false
						resizable: true
					} // TableViewColumn
					TableViewColumn {
						id: valueColumn
						role: "ValueRole"
						title: "Scaling Factor"
						movable: false
						resizable: false
					} // TableViewColumn
				} // TableView
	


		TextArea {
		    id: display
		    textFormat: TextEdit.RichText
		    readOnly: true
		    text:myScalingParameter.info
			height: 100
			Layout.minimumHeight: 100
			Layout.fillWidth: true
		    Button {
			   id: loadbutton
		       anchors.top: parent.top
		       anchors.topMargin: margin
		       anchors.right: parent.right
		       anchors.rightMargin: margin
		       action: loadScalingParameter
		    } // Button
		    Button {
			   id: applybutton
		       anchors.top: loadbutton.bottom
		       anchors.topMargin: margin
		       anchors.left: loadbutton.left
		       anchors.rightMargin: margin
		       action: applyScalingParameter
		    } // Button
		} // TextArea
	} // SplitViewVertical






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
