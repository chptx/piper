import QtQuick 2.5
import QtQuick.Controls 1.4
import QtQuick.Layouts 1.2
import QtQuick.Dialogs 1.2
import QtQml.Models 2.2

import piper.AnthropometryModule 1.0
import Piper 1.0
import VtkQuick 1.0

import piper.BodyDimTargetGen 1.0
import "qrc:///module//bodyDimTargetGen" 1.0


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
					id: createAntrhoTools
					title: qsTr("Create Anthro Target (ptt)")
					Layout.fillWidth: true
					ColumnLayout
					{	
						anchors.fill: parent			
						ModuleToolWindowButton
						{
							text:"From Dataset"
							toolWindow: anthroPerso
							tooltip: qsTr("Create anthropometry target based on available databases using Parkinson and Reed method") 
							checkable: true
							Layout.fillWidth: true						

						}
					
						Button{
							text:"From Gebod"
							Layout.fillWidth: true					
							tooltip: qsTr("Create anthropometry target based on gebod method") 	
							onClicked:{
								 myBodyDimTargetGenDialog.open()
								 geBodVals.enabled = true
							}
						}			
					}
				}
			}
			RowLayout
			{
				//Layout.fillWidth: true
				GroupBox
				{
					id: scalingTools
					//Layout.fillWidth: true
					//anchors.fill: parent
					//anchors.top: createAntrhoTools.bottom
					title: qsTr("Scaling Tools")

					ExclusiveGroup
					{
						id: scalingToolsGroup
					}

					ColumnLayout
					{
						anchors.fill: parent
						//Layout.fillWidth: true
						ModuleToolWindowButton
						{
							id: anthroPersoChildTool
							text:"\&PIPER-child scaling"
							shortcutChar: "C"
							toolWindow: anthroPersoChild
							tooltip: qsTr("Scale child model by age or height") 
							//onClicked: anthroPersoChild.listControlPoints.currentIndex = 1
							checkable: true
							Layout.fillWidth: true						
							exclusiveGroup: scalingToolsGroup
						}
						ModuleToolWindowButton
						{
							text:"\&Apply anthropometry  "
							shortcutChar: "D"
							toolWindow: anthroPersoAdultDeformation
							checkable: true
							exclusiveGroup: scalingToolsGroup
							Layout.fillWidth: true		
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
					//myAnthropometryModule.init()
					contextVtkDisplay.Refresh();
				}
			}
			Component.onCompleted: {
				//myAnthropometryModule.init();
				anthroPerso._myAnthropometryModule = myAnthropometryModule
				myAnthropometryModule.checkIfResultFolderExists();
				anthroPersoAdultDeformation._myAnthropometryModule = myAnthropometryModule
			}
				
		}

		AnthroPersoChild {
			id: anthroPersoChild
		}
		AnthroPerso {
			id: anthroPerso
		}

		AnthroPersoAdultDeformation {
			id: anthroPersoAdultDeformation
		}

		BodyDimTargetGen {
			id: myBodyDimTargetGen
		}

		BodyDimTargetGenDialog {
			id: myBodyDimTargetGenDialog
		}		
	}
}
