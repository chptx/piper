import QtQuick 2.5
import QtQuick.Layouts 1.0
import Qt.labs.settings 1.0
import QtQuick.Controls 1.4
import QtQuick.Dialogs 1.2

import Piper 1.0
import piper.BodySectionPersonalizing 1.0
import VtkQuick 1.0
import "../kriging"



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
            id: targettmodule
            title: qsTr("Targets")
            anchors.top: parent.top
            Layout.fillWidth: true
            ColumnLayout {
                anchors.fill: parent
                ModuleToolWindowButton {
                    id: targetDimensionButton
                    text:"\&Target Dimensions"
                    shortcutChar: 'T'
                    toolWindow: targetDimension
                    exclusiveGroup: moduletoolsGroup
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
            anchors.top: targettmodule.bottom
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
                Button {
                    id: saveControlPointsButton
                    anchors.left: parent.left
                    anchors.right: parent.right
                    action: saveControlPointsAction
                }

            }
        }
        AnthropoModelDisplayGUI {
            id: myAnthropoModelDisplayGUI
            Component.onCompleted:
            {
                myAnthropoModelDisplayGUI.anthropoModelDisplay = myBodySectionPersonalizing.anthroDisplay
            }
            Connections {
                target: myBodySectionPersonalizing
                onAnthropoModelChanged: {
                    if (visible) {
                        myAnthropoModelDisplayGUI.refresh()
//                        myAnthropoModelDisplayGUI.anthropoModelDisplay.highlightComponent(myBodySectionPersonalizing.currentComponent,true)
                    }
                }
            }
            Connections {
                target: myBodySectionPersonalizing
                onAnthropoModelCleared: {
                    if (visible)
                        myAnthropoModelDisplayGUI.clearAnthropoModelDisplay()
                }
            }
            Connections {
                target: myBodySectionPersonalizing
                onCurrentComponentChanged: {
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
        TargetDimension {
            id: targetDimension
        }
        Krigingdeformation {
            id: krigingdeformation
        }
        Action {
            id: savetargetAction
            text: qsTr("Save Target")
            onTriggered: myBodySectionPersonalizing.saveTargets()
        }
        

        ControlPointsNameDialog {
            id: myControlPointsDialog
            text: myBodySectionPersonalizing.getValidControlPointName()
            onAccepted: {
                krigingAutoLoaControlPointsName = text
                myBodySectionPersonalizing.saveKrigingControlPoints(text)
            }
            onRejected: krigingAutoLoaControlPointsName = "none"
            onVisibleChanged: {
                if (visible) {
                    text = myBodySectionPersonalizing.getValidControlPointName()
                }
            }
        }

        Action {
            id: saveControlPointsAction
            text: qsTr("Save Control Points")
            onTriggered: {
                myControlPointsDialog.open()
            }
        }

        PersoSourceTargetDialog {
            id: persoSourceTargetDialog
            showtarget: true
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
                krigingdeformation._kriging = myBodySectionPersonalizing.kriging
                anthropoModelTree._myBodySectionPersonalizing = myBodySectionPersonalizing
                targetDimension._myBodySectionPersonalizing = myBodySectionPersonalizing
                bodyDimension._myBodySectionPersonalizing = myBodySectionPersonalizing
                bodyDimension._myAnthropoModelDisplay = myBodySectionPersonalizing.anthroDisplay
                persoSourceTargetDialog._myBodySectionPersonalizing = myBodySectionPersonalizing
                persoSourceTargetDialog._myAnthropoModelDisplay = myBodySectionPersonalizing.anthroDisplay
                anthropoModelTree._myAnthropoModelDisplay = myAnthropoModelDisplayGUI.anthropoModelDisplay
                bodyDimension._myAnthropoModelDisplay = myAnthropoModelDisplayGUI.anthropoModelDisplay

                bodyDimension._warningDialog = warningDialog
                anthropoModelTree._warningDialog = warningDialog


            }
        }
    }
}
