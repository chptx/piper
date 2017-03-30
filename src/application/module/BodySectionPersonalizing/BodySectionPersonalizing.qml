import QtQuick 2.5
import QtQuick.Layouts 1.0
import Qt.labs.settings 1.0
import QtQuick.Controls 1.4
import QtQuick.Dialogs 1.2

import Piper 1.0
import piper.BodySectionPersonalizing 1.0
import piper.AnthropoModelDisplay 1.0
import VtkQuick 1.0
import "../anthropometry"



ModuleLayout
{
    id: root
    content: DefaultVtkViewer {}
    toolbar:ColumnLayout 
	{
        anchors.fill: parent

        ExclusiveGroup
        {
            id: moduletoolsGroup
        }


        GroupBox
        {
            id: inputmodule
            title: qsTr("Module Input")
            anchors.top: parent.top
            Layout.fillWidth: true
            ColumnLayout {
                anchors.fill: parent
                Button {
                    id: loadButton
                    Layout.fillWidth: true
                    action: importAnthropoModel
                }
                ModuleToolWindowButton {
                    id: targetDimensionButton
                    text:"\&Target Dimensions"
                    shortcutChar: 'T'
                    toolWindow: targetDimension
                    exclusiveGroup: moduletoolsGroup
                }
            }
        }

        GroupBox
        {
            id: outputmodule
            title: qsTr("Module Output")
            anchors.top: inputmodule.bottom
            Layout.fillWidth: true
            ColumnLayout {
                anchors.fill: parent
                Button {
                    id: exportButton
                    Layout.fillWidth: true
                    action: exportAction
                }
                Button {
                    id: savetargetButton
                    anchors.left: parent.left
                    anchors.right: parent.right
                    action: savetargetAction
                }
            }
        }
        GroupBox
        {
            id: moduletools
            title: qsTr("Module Tools")
            anchors.top: outputmodule.bottom
            Layout.fillWidth: true
            ColumnLayout {
                anchors.fill: parent
                Layout.fillWidth: true
                ModuleToolWindowButton {
                    id: modeltreeButton
                    text:"Anthropo. Model"
                    shortcutChar: 'M'
                    toolWindow: anthropoModelTree
                    exclusiveGroup: moduletoolsGroup
                }
//                ModuleToolWindowButton {
//                    id: segmentButton
//                    text:"Body \&Segment"
//                    shortcutChar: 'G'
//                    toolWindow: bodySegment
//                    exclusiveGroup: moduletoolsGroup
//                }
//                ModuleToolWindowButton {
//                    id: sectionButton
//                    text:"Adjust/Define Body Sections"
//                    shortcutChar: 'A'
//                    toolWindow: bodySection
//                    exclusiveGroup: moduletoolsGroup
//                }
                ModuleToolWindowButton {
                    id: dimensionButton
                    text:"Link Dimensions to Sections"
                    shortcutChar: 'L'
                    toolWindow: bodyDimension
                    exclusiveGroup: moduletoolsGroup
                }
                ModuleToolWindowButton {
                    id: targetbodydimButton
                    text:"Adjust Target Dimensions"
                    shortcutChar: 'T'
                    toolWindow: persoSourceTargetDialog
                    exclusiveGroup: moduletoolsGroup
                }
                ModuleToolWindowButton {
                    id: krigingdeformationButton
                    text:"Perform Deformation"
                    shortcutChar: 'P'
                    toolWindow: krigingdeformation
                    exclusiveGroup: moduletoolsGroup
                }

            }
        }
        AnthropoModelDisplayGUI {
            id: myAnthropoModelDisplayGUI
            Component.onCompleted:
            {
                myAnthropoModelDisplayGUI.anthropoModelDisplay = myBodySectionPersonalizing.anthroDisplay()
            }
            Connections {
                target: myBodySectionPersonalizing
                onAnthropoModelChanged: {
                    if (visible)
                        myAnthropoModelDisplayGUI.refresh()
                }
            }
            Connections {
                target: myBodySectionPersonalizing
                onAnthropoModelCleared: {
                    console.log("onAnthropoModelCleared")
                    if (visible)
                        myAnthropoModelDisplayGUI.clearAnthropoModelDisplay()
                }
            }
            Connections {
                target: context
                onModelUpdated: {
                    if (visible)
                        myAnthropoModelDisplayGUI.refreshPreview()
                }
            }
            Connections {
                target: context
                onVisDataLoaded: {
                    if (visible)
                        myAnthropoModelDisplayGUI.refreshPreview()
                }
            }
            Connections {
                target: myBodySectionPersonalizing
                onCurrentBodySegmentChanged: {
                    if (visible)
                        myAnthropoModelDisplayGUI.anthropoModelDisplay.highlightSourceSegment(myBodySectionPersonalizing.currentBodySegment,false)
                }
            }
            Connections {
                target: myBodySectionPersonalizing
                onCurrentComponentChanged: {
//                    console.log("onCurrentComponentChanged " + myBodySectionPersonalizing.currentComponent + ".")
                    if (visible)
                        myAnthropoModelDisplayGUI.anthropoModelDisplay.highlightComponent(myBodySectionPersonalizing.currentComponent,true)
                }
            }
            Connections {
                target: myBodySectionPersonalizing
                onCurrentComponentDeleted: {
                    if (visible)
                        myAnthropoModelDisplayGUI.anthropoModelDisplay.deleteComponent(myBodySectionPersonalizing.currentComponent,true)
                }
            }
            Connections {
                target: myBodySectionPersonalizing
                onCurrentBodySectionChanged: {
                    if (visible)
                        myAnthropoModelDisplayGUI.anthropoModelDisplay.highlightSourceSection(myBodySectionPersonalizing.currentBodySection,false)
                }
            }
            Connections {
                target: myBodySectionPersonalizing
                onCurrentBodyDimChanged: {
                    if (visible)
                        myAnthropoModelDisplayGUI.anthropoModelDisplay.highlightDimension(myBodySectionPersonalizing.currentBodyDim,false)
                }
            }
        }
        VtkViewerCommonTools
        {

        }
        AnthropoModelTree {
            id: anthropoModelTree
        }
        BodyDimension {
            id: bodyDimension
        }
//        BodySegment {
//            id: bodySegment
//        }
//        BodySection {
//            id: bodySection
//        }
        TargetDimension {
            id: targetDimension
        }
        Krigingdeformation {
            id: krigingdeformation
        }
        Action {
            id: importAnthropoModel
            text: qsTr("Import Anthropo. Model")
            tooltip: qsTr("Import Anthropometric Model")
            onTriggered: {
                openBodySectionDialog.open()
            }
        }
        FileDialog {
            id: openBodySectionDialog
            title: qsTr("Import Body Section file")
            nameFilters: [ "xml files (*.xml)" ]
            onAccepted:{
				myBodySectionPersonalizing.importAnthropoModel(openBodySectionDialog.fileUrl)
				settings.recentAnthroModelImportFolder = folder
			}
			onVisibleChanged:
			{
				if(visible)
					if(context.doFolderExist(settings.recentAnthroModelImportFolder))
						folder = settings.recentAnthroModelImportFolder
			}
		}
        Action {
            id: exportAction
            text: qsTr("Export Body Section")
            onTriggered: exportBodySectionDialog.open()
        }
        Action {
            id: savetargetAction
            text: qsTr("Save Target")
            onTriggered: myBodySectionPersonalizing.saveTargets()
        }

        FileDialog {
            id: exportBodySectionDialog
            title: qsTr("export Body Section file")
            selectExisting: false
            nameFilters: [ "xml files (*.xml)" ]
            onAccepted: myBodySectionPersonalizing.exportAnthropoModel(exportBodySectionDialog.fileUrl)
        }
        PersoSourceTargetDialog {
            id: persoSourceTargetDialog
            showtarget: true
        }

		Settings 
		{
			id: settings
			category: "application"
			property url recentAnthroModelImportFolder
		}

        MessageDialog {
            id: warningDialog
            title: "WARNING:"
            icon: StandardIcon.Warning
            text: "This name already exist."
            standardButtons: StandardButton.Ok
        }
        Item {
            BodySectionPersonalizing {
                id: myBodySectionPersonalizing
            }
            Component.onCompleted: {
                anthropoModelTree._myBodySectionPersonalizing = myBodySectionPersonalizing
                targetDimension._myBodySectionPersonalizing = myBodySectionPersonalizing
                krigingdeformation._myBodySectionPersonalizing = myBodySectionPersonalizing
//                bodySegment._myBodySectionPersonalizing = myBodySectionPersonalizing
//                bodySegment._warningDialog = warningDialog
//                bodySegment._myAnthropoModelDisplay = myAnthropoModelDisplayGUI.anthropoModelDisplay
//                bodySection._myBodySectionPersonalizing = myBodySectionPersonalizing
//                bodySection._warningDialog = warningDialog
                bodyDimension._myBodySectionPersonalizing = myBodySectionPersonalizing
                bodyDimension._myAnthropoModelDisplay = myBodySectionPersonalizing.anthroDisplay()
                bodyDimension._warningDialog = warningDialog
                persoSourceTargetDialog._myBodySectionPersonalizing = myBodySectionPersonalizing
                persoSourceTargetDialog._myAnthropoModelDisplay = myBodySectionPersonalizing.anthroDisplay()
            }
        }
    }
}
