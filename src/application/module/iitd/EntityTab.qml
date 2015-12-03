import QtQuick 2.0
import QtQuick.Layouts 1.0
import Qt.labs.settings 1.0
import QtQuick.Controls 1.2
import QtQuick.Dialogs 1.1
import piper.Web 1.0

ScrollView {
    id: myEntityTab

    Layout.fillWidth: true

    Rectangle {
	
	Web {
       id: myWebDisplay
    }
        Layout.fillWidth: true
        height:childrenRect.height

        ColumnLayout {
            Layout.fillWidth: true
            Layout.alignment: Qt.AlignTop
            RowLayout {
                id: displayTools
                Layout.alignment: Qt.AlignTop
                Layout.fillWidth: true

                ColumnLayout {
                    id: buttonsColumn
                    width:childrenRect.width
                    ColumnLayout {
                        id: entitiesButtonsColumn
                        enabled:true
                        width:childrenRect.width
                        Button {
							id: loadbuttonn
							action: loadEntityParameter
						} // Button
                    }
                }
   
		TableView {
			id: listparamnames
			Layout.minimumHeight: 100
			Layout.fillWidth: true
			//width: 500
			height: 150
			selectionMode:SelectionMode.SingleSelection
					model: myWebDisplay.getModel()
					TableViewColumn {
						id: valueColumn
						role: "ValueRole"
						title: "Entities"
						movable: false
						resizable: false
					} // TableViewColumn
				} //
		Action {
       id: loadEntityParameter
        text: qsTr("Coordinate Entitys")
        shortcut: StandardKey.Refresh
        onTriggered: myWebDisplay.LoadEntities()
		}
		
        }
    }
  
  
  }
	
}
