import QtQuick 2.5
import QtQuick.Controls 1.4
import QtQuick.Layouts 1.2
import QtQuick.Dialogs 1.2
import QtQml.Models 2.2

import piper.AnthropometryModule 1.0
import Piper 1.0
import VtkQuick 1.0

//import piper.BodyDimTargetGen 1.0
//import "qrc:///module//bodyDimTargetGen" 1.0
import "qrc:///module//anthropometry" 1.0


ModuleLayout
{
    id: root
    content: DefaultVtkViewer { }
    toolbar:ColumnLayout
    {
        ColumnLayout
        {
            id: moduleSpecificControls
			anchors.top: parent.top
			RowLayout
			{
				GroupBox
				{
					id: scalingTools
					title: qsTr("Scaling Tools")

					ExclusiveGroup
					{
						id: scalingToolsGroup
					}

					ColumnLayout
					{
						anchors.fill: parent
						ModuleToolWindowButton
						{
							id: anthroPersoChildTool
							text:"  \&PIPER-child scaling  "
							shortcutChar: "C"
							toolWindow: anthroPersoChild
							tooltip: qsTr("Scale child model by age or height") 
							checkable: true
							Layout.fillWidth: true						
							exclusiveGroup: scalingToolsGroup
						}
					}
				}
			}
		}
		ColumnLayout
		{
			anchors.bottom: parent.bottom
			anchors.bottomMargin: 10
			DetachableVtkViewerCommonTools
			{
			}
        }

		Item
		{
			AnthropometryModule
			{
				id:myAnthropometryModule
			}
			Connections
			{
				target: context
				onVisDataLoaded: {
					contextVtkDisplay.Refresh();
				}
			}
			Component.onCompleted: {
				anthroPerso._myAnthropometryModule = myAnthropometryModule
				myAnthropometryModule.checkIfResultFolderExists();
			}
				
		}

		AnthroPersoChild {
			id: anthroPersoChild
		}
		AnthroPerso {
			id: anthroPerso
		}	
	}
}
