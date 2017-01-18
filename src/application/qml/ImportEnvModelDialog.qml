import QtQuick 2.0
import QtQuick.Controls 1.4
import QtQuick.Layouts 1.1
import QtQuick.Dialogs 1.2
import Qt.labs.settings 1.0
import Piper 1.0

import piper.EnvManager 1.0

ModuleToolWindow {
    id: root
    title: "Manage environment models"

    property alias envFilePath: selectEnvModelDialog.fileUrl
	property alias formatRulesFilePath : formatRulesChooser.filePath
    property alias modelEnvLengthUnit : lengthUnitChooser.currentText

    
    Settings {
        id: settings // TODO: the settings from main.qml should be used here, this is a workaround for windows
        category: "application"
        property url recentEnvModelFolder
    }

    Component.onCompleted: {
        adjustWindowSizeToContent()
    }
		
    GridLayout {
        anchors.left: parent.left
        anchors.right: parent.right
        columns: 3
		enabled: !context.isBusy
		// table view of current environment files
		TableView {
			id: listEnvfiles
			Layout.columnSpan: 3
			Layout.fillWidth: true
			Layout.rowSpan: 5
			height: 150
			selectionMode:SelectionMode.SingleSelection
			model: myEnvManager.getModel()
            Component.onCompleted: {
                implicitWidth = nameColumn.width + valueColumn.width + visibleColumn.width + deleteColumn.width
            }
			//itemDelegate: editableDelegate
			TableViewColumn {
				id: nameColumn
			    role: "NameRole"
			    title: "Name"
				movable: false
				resizable: true
			} // TableViewColumn
			TableViewColumn {
				id: valueColumn
				role: "ValueRole"
				title: "File"
				movable: false
				resizable: true
			} // TableViewColumn
            TableViewColumn{
                id: visibleColumn
                role: "VisibleRole"
                title: "Visible"
                width: 40 // enough for a single checkbox
                movable: false
                resizable: true
                delegate : CheckBox{
                    checked: true
                    onCheckedChanged: context.envVisible(listEnvfiles.model.get(styleData.row).NameRole, checked);
                }
            }
            TableViewColumn{
                id: deleteColumn
                role: "DeleteRole"
                title: "Delete"
                width: 40 // enough for a single button
                movable: false
                resizable: true
                delegate : Button{
                    text: qsTr('Delete')
                    onClicked: {
                            myEnvManager.delEnvModel(listEnvfiles.model.get(styleData.row).NameRole)
                    }
                }
            }
			Menu { id: contextMenu
				MenuItem {
					text: qsTr('Delete')
					action: deleteAction
				}
			}
		    rowDelegate: Item {
                height: 20
                Rectangle {
                    anchors {
                        left: parent.left
                        right: parent.right
                        verticalCenter: parent.verticalCenter
                    }//anchors
					height: parent.height
					color: styleData.selected ? 'lightblue' : 'white'
					MouseArea {
						anchors.fill: parent
						acceptedButtons: Qt.RightButton
						propagateComposedEvents: true
						onReleased: {
							if (typeof styleData.row === 'number') {
								listEnvfiles.currentRow = styleData.row
								if (mouse.button === Qt.RightButton) { // never true
									contextMenu.popup()
								}//if
						    }//if
							mouse.accepted = false
						}//onReleased
					}//MouseArea
				}//Rectangle
			}//rowDelegate
		} // TableView


		EnvManager {
			id: myEnvManager
			onDefaultNameChanged: envNameTest.text=myEnvManager.defaultName()
		}
	
		// name and file of the current selection
	    Label {
            Layout.alignment: Qt.AlignLeft
            text: "Name:"
			Layout.columnSpan: 1
		}
        Label {
            Layout.alignment: Qt.AlignLeft
            text: "File:"
			//Layout.fillWidth: true
			Layout.columnSpan: 2
		}
        TextField {
            id: envNameTest
			text: myEnvManager.defaultName()
            //Layout.fillWidth: true
            placeholderText: qsTr("name env.")
        }
		TextField {
            id: envFileText
            Layout.fillWidth: true
            placeholderText: qsTr("Select environment model file")
        }
        Button {
            tooltip: qsTr("Select environment model file")
            iconSource: "qrc:///icon/document-open.png"
            onClicked: selectEnvModelDialog.open()
        }
    	FileDialog {
    		id: selectEnvModelDialog
    		title: qsTr("Select environment model file...")
            nameFilters: ["LS-Dyna (*.dyn *.k *.key)", "Pamcrash (*.pc *.inc)", "*.*"]
            onVisibleChanged: {
                if(visible)
                    folder = settings.recentEnvModelFolder;
            }
    		onAccepted: {
                settings.recentEnvModelFolder = folder;
    			envFileText.text = selectEnvModelDialog.fileUrl
    		}
    	}
        Label {
            Layout.alignment: Qt.AlignRight
            text: "Format rules file:"
        }
		FormatRulesChooser {
            id: formatRulesChooser
            Layout.fillWidth: true
            Layout.columnSpan: 2
        }
        Label {
            Layout.alignment: Qt.AlignRight
            text: "Model units:"
        }
		LengthUnitChooser {
			id: lengthUnitChooser
		}
		// add current env model selection
        Button {
			id: addbutton
            action: addEnvModelAction
			Layout.columnSpan: 3
			Layout.fillWidth: true
        }
		Action {
		    id: addEnvModelAction
		    text: qsTr("add environment model file")
		    onTriggered: {
				myEnvManager.addEnvModel( envNameTest.text, envFilePath, formatRulesFilePath, modelEnvLengthUnit)
				envFileText.text=""
			}
		}
		Action {
		    id: deleteAction
		    text: qsTr("delete environment model file")
		    onTriggered: {
				myEnvManager.delEnvModel( myEnvManager.m_tablemodel.get( myEnvManager.m_tablemodel.currentIndex).NameRole)
			}
		}


    }//GridLayout		
}//ModuleToolWindow
