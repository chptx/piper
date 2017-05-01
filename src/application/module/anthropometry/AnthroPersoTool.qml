import QtQuick 2.5
import QtQuick.Controls 1.4
import QtQuick.Layouts 1.2
import QtQuick.Dialogs 1.2
import QtQml.Models 2.2

import piper.AnthropometryModule 1.0
import piper.predictors 1.0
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
							}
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
        AnthropometryPredictor {
            id: anthropopredictor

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

            Connections {
                target: anthropopredictor
                onComputeFinished: {
                    myAnthropometryModule.getNumberOfSubject()
                }
            }
			Component.onCompleted: {
				//myAnthropometryModule.init();
				anthroPerso._myAnthropometryModule = myAnthropometryModule
				myAnthropometryModule.checkIfResultFolderExists();
				//anthroPersoAdultDeformation._myAnthropometryModule = myAnthropometryModule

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
