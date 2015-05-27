import QtQuick 2.3
import QtQuick.Controls 1.2
import QtQuick.Layouts 1.0
import QtQuick.Dialogs 1.0
import piper.ScalingParameter 1.0

Item {
   Component {
        id: editableDelegate
        Item {
            Text {
                width: parent.width
                anchors.margins: 4
                anchors.left: parent.left
                anchors.verticalCenter: parent.verticalCenter
                elide: styleData.elideMode
                text: styleData.value !== undefined ? styleData.value : ""
                color: styleData.textColor
                visible: !styleData.selected
            }
            Loader {
                id: loaderEditor
                anchors.fill: parent
                anchors.margins: 4
                Connections {
                    target: loaderEditor.item
                    onEditingFinished: {
						if (styleData.role === "ValueRole")
                            myScalingParameter.m_tablemodel.setData(styleData.row, styleData.column, loaderEditor.item.text)
                    }
                }
                sourceComponent: styleData.selected ? editor : null
                Component {
                    id: editor
                    TextInput {
                        id: textinput
                        color: styleData.textColor
                        text: styleData.value
                        MouseArea {
                            id: mouseArea
                            anchors.fill: parent
                            hoverEnabled: true
                            onClicked: textinput.forceActiveFocus()
                        }
                    }
                }
            }
        }
    }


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
			Layout.minimumHeight: 100
			Layout.fillWidth: true
			height: 150
			selectionMode:SelectionMode.SingleSelection
			model: myScalingParameter.getModel()
			itemDelegate: editableDelegate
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
			height: 250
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
