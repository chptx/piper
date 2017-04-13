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
    anchors.fill: parent
    content: DefaultVtkViewer { }

    toolbar:
    ColumnLayout
    {
        anchors.fill: parent
        ColumnLayout
        {
            anchors.top: parent.top
            id: moduleSpecificControls
		    GroupBox
            {
                id: createAntrhoTools
                Layout.fillWidth: true
                title: qsTr("Create Anthro Target (ptt)")
				ColumnLayout
                {
					ModuleToolWindowButton
					{
						text:"From Dataset"
						shortcutChar: "A"
						toolWindow: anthroPerso
						tooltip: qsTr("Create anthropometry target based on available databases using Parkinson and Reed method") 
						Layout.fillWidth: true
						checkable: true
					}
					Button{
						text:"From Gebod"
						Layout.fillWidth: true
						onClicked:{
							 myBodyDimTargetGenDialog.open()
							 geBodVals.enabled = true
						}
					}
				}
			}

			GroupBox
            {
                id: scalingTools
                Layout.fillWidth: true
                title: qsTr("Scaling Tools")

                ExclusiveGroup
                {
                    id: scalingToolsGroup
                }

                ColumnLayout
                {
                    ModuleToolWindowButton
                    {
                        id: anthroPersoChildTool
                        text:"\&PIPER-child scaling"
                        shortcutChar: "C"
                        toolWindow: anthroPersoChild
						//onClicked: anthroPersoChild.listControlPoints.currentIndex = 1
                        Layout.fillWidth: true
                        checkable: true
                        exclusiveGroup: scalingToolsGroup
                    }
                    ModuleToolWindowButton
                    {
                        text:"\&Apply anthropometry"
                        shortcutChar: "D"
                        toolWindow: anthroPersoAdultDeformation
                        Layout.fillWidth: true
                        checkable: true
                        exclusiveGroup: scalingToolsGroup
                    }
                }
            }
        }
        ColumnLayout
        {
            id: generalControls
            anchors.bottom: parent.bottom
            VtkViewerCommonTools
            {
                Layout.fillWidth: true
                anchors.bottom : parent.bottom
            }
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
                myAnthropometryModule.init()
                contextVtkDisplay.Refresh();
            }
        }
        Component.onCompleted: {
            myAnthropometryModule.init();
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
