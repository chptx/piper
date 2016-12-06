import QtQuick 2.0
import QtQuick.Controls 1.4
import QtQuick.Layouts 1.1
import QtQuick.Dialogs 1.2

import piper.GlobalParameter 1.0

Dialog
{
    id: root
    title: "Global Parameters"
    standardButtons: StandardButton.Close
    visible: false
	property GlobalParameter _myGlobalParameter : 
	GlobalParameter
	{
	}

    ColumnLayout 
	{
		GroupBox
		{
			id: globalParams
			title: "Global Parameters :"
			GridLayout
			{
				columns: 4
				Label 
				{
					id: modelDirLabel
					Layout.column: 0
					Layout.fillWidth: true
					Layout.alignment: Qt.AlignRight
					text: "Model Directory :"
				}
				TextField 
				{
					Layout.column: 1
					id: modelDirTxt
					placeholderText: qsTr("Select model folder")
					text: "Set model folder"
					onAccepted: 
					{
						//regressDirText.text = selectRegressDirFileDialog.fileUrl
						
					}
				}
				Button 
				{
					Layout.column: 2
					tooltip: qsTr("Select model folder")
					iconSource: "qrc:///icon/document-open.png"
					onClicked:
					{
						selectModelFolderDialog.open()
					}
				}
				Button
				{
					id: setNewModelFolder
					tooltip: qsTr("Set model folder")
					iconSource: "qrc:///icon/arrow-right.png"
					onClicked:
					{
						//modelDirTxt.text= _myGlobalParameter.init()
						//_myGlobalParameter.init()
					}
				}
			}
		}	
    }

	FileDialog 
    {
        id: selectModelFolderDialog
        title: qsTr("Select model folder")
		selectFolder: true
		onAccepted: 
		{
			modelDirTxt.text = selectModelFolderDialog.fileUrl
			//_myGlobalParameter.init()
		}
    } 
	/*
	GlobalParameter
	{
		id: _myGlobalParameter
	}
	*/
}
