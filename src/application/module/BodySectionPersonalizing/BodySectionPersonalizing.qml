import QtQuick 2.3
import QtQuick.Controls 1.4
import QtQuick.Layouts 1.2
import QtQuick.Controls.Styles 1.2
//import QtQuick.Controls.Private 1.0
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
    toolbar:ColumnLayout {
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
                    id: segmentButton
                    text:"Body \&Segment"
                    shortcutChar: 'G'
                    toolWindow: bodySegment
                    exclusiveGroup: moduletoolsGroup
                }
                ModuleToolWindowButton {
                    id: sectionButton
                    text:"Adjust/Define Body Sections"
                    shortcutChar: 'A'
                    toolWindow: bodySection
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
                                
            }
        }
        AnthropoModelDisplayGUI {
            id: myAnthropoModelDisplayGUI
            Connections {
                target: myBodySectionPersonalizing
                onAnthropoModelChanged: {
                    console.log("onAnthropoModelChanged ")
                    if (visible)
                        myAnthropoModelDisplayGUI.refresh()
                }
            }
//            Connections {
//                target: myBodySectionPersonalizing
//                onPreviewModelChanged: {
//                    if (visible)
//                        myAnthropoModelDisplayGUI._myAnthropoModelDisplay.updatePreview()
//                }
//            }
            Connections {
                target: myBodySectionPersonalizing
                onCurrentBodySegmentChanged: {
                    console.log("onCurrentBodySegmentChanged :" + myBodySectionPersonalizing.currentBodySegment)
                    if (visible)
                        myAnthropoModelDisplayGUI.anthropoModelDisplay.highlightSourceSegment(myBodySectionPersonalizing.currentBodySegment,false)
                }
            }
            Connections {
                target: myBodySectionPersonalizing
                onCurrentBodySectionChanged: {
                    console.log("onCurrentBodysectionChanged :" + myBodySectionPersonalizing.currentBodySection)
                    if (visible)
                        myAnthropoModelDisplayGUI.anthropoModelDisplay.highlightSourceSection(myBodySectionPersonalizing.currentBodySection,false)
                }
            }
            Connections {
                target: myBodySectionPersonalizing
                onCurrentBodyDimChanged: {
                    console.log("onCurrentBodyDimChanged :" + myBodySectionPersonalizing.currentBodyDim)
                    if (visible)
                        myAnthropoModelDisplayGUI.anthropoModelDisplay.highlightDimension(myBodySectionPersonalizing.currentBodyDim,false)
                }
            }
        }
        BodyDimension {
            id: bodyDimension
        }
        BodySegment {
            id: bodySegment
        }
        BodySection {
            id: bodySection
        }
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
            onAccepted: myBodySectionPersonalizing.importAnthropoModel(openBodySectionDialog.fileUrl)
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
            onAccepted: myBodySectionPersonalizing.exportBodySection(exportBodySectionDialog.fileUrl)
        }
        PersoSourceTargetDialog {
            id: persoSourceNoTargetDialog
            modelBodySection: myBodySectionPersonalizing.bodySectionSourceTarget
            modelBodyLength: myBodySectionPersonalizing.bodyLengthSourceTarget
            showtarget: false
            onSetCurrentBodyDim: {
                if (row > -1) {
                    myBodySectionPersonalizing.currentBodySegment =""
                    myBodySectionPersonalizing.setCurrentBodydim(myBodySectionPersonalizing.bodySectionSourceTarget.getDimName(row))
                    myBodySectionPersonalizing.setCurrentBodysectiondim(myBodySectionPersonalizing.bodySectionSourceTarget.getSectionName(row))
                }
            }
            onSetCurrentBodyLength: {
                if (row > -1) {
                    myBodySectionPersonalizing.setCurrentBodydim("")
                    myBodySectionPersonalizing.setCurrentBodysectiondim("")
                    myBodySectionPersonalizing.currentBodySegment =myBodySectionPersonalizing.bodyLengthSourceTarget.getDimName(row)
                }
            }
            onClosing: {
                myBodySectionPersonalizing.setCurrentBodydim("")
                myBodySectionPersonalizing.setCurrentBodysectiondim("")
                myBodySectionPersonalizing.currentBodySegment =""
            }
            onVisibleChanged: {
                if (visible) {
                    myBodySectionPersonalizing.setCurrentBodydim("")
                    myBodySectionPersonalizing.setCurrentBodysectiondim("")
                    myBodySectionPersonalizing.initBodySectionSourceTarget()
                    myBodySectionPersonalizing.initBodyLengthSourceTarget()
                }
            }
        }
        PersoSourceTargetDialog {
            id: persoSourceTargetDialog
            modelBodySection: myBodySectionPersonalizing.bodySectionSourceTarget
            modelBodyLength: myBodySectionPersonalizing.bodyLengthSourceTarget
            showtarget: true
            onTargetValueChanged: {
                myBodySectionPersonalizing.setNewTargetValue( myBodySectionPersonalizing.bodySectionSourceTarget.getDimName(section), newvalue)
            }
            onSetCurrentBodyDim: {
                if (row > -1) {
                    myBodySectionPersonalizing.currentBodySegment =""
                    myBodySectionPersonalizing.setCurrentBodydim(myBodySectionPersonalizing.bodySectionSourceTarget.getDimName(row))
                    myBodySectionPersonalizing.setCurrentBodysectiondim(myBodySectionPersonalizing.bodySectionSourceTarget.getSectionName(row))
                }
            }
            onSetCurrentBodyLength: {
                if (row > -1) {
                    myBodySectionPersonalizing.setCurrentBodydim("")
                    myBodySectionPersonalizing.setCurrentBodysectiondim("")
                    myBodySectionPersonalizing.currentBodySegment =myBodySectionPersonalizing.bodyLengthSourceTarget.getDimName(row)
                }
            }
            onClosing: {
                myBodySectionPersonalizing.setCurrentBodydim("")
                myBodySectionPersonalizing.setCurrentBodysectiondim("")
                myBodySectionPersonalizing.currentBodySegment =""
            }
            onVisibleChanged: {
                if (visible) {
                    myBodySectionPersonalizing.setCurrentBodydim("")
                    myBodySectionPersonalizing.setCurrentBodysectiondim("")
                    myBodySectionPersonalizing.initBodySectionSourceTarget()
                    myBodySectionPersonalizing.initBodyLengthSourceTarget()
                }
            }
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
                targetDimension._myBodySectionPersonalizing = myBodySectionPersonalizing
                krigingdeformation._myBodySectionPersonalizing = myBodySectionPersonalizing
                bodySegment._myBodySectionPersonalizing = myBodySectionPersonalizing
                bodySegment._warningDialog = warningDialog
                bodySegment._myAnthropoModelDisplay = myAnthropoModelDisplayGUI.anthropoModelDisplay
                bodySection._myBodySectionPersonalizing = myBodySectionPersonalizing
                bodySection._warningDialog = warningDialog
                bodyDimension._myBodySectionPersonalizing = myBodySectionPersonalizing
                bodyDimension._persoSourceTargetDialog = persoSourceNoTargetDialog
                bodyDimension._warningDialog = warningDialog
            }
        }
//        Component.onCompleted: myBodySectionPersonalizing.InitModuleData()
    }
}
