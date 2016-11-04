import QtQuick 2.3
import QtQuick.Controls 1.4
import QtQuick.Layouts 1.2
import QtQuick.Controls.Styles 1.2
//import QtQuick.Controls.Private 1.0
import QtQuick.Dialogs 1.2

import Piper 1.0
import piper.BodySectionPersonalizing 1.0
import VtkQuick 1.0
import "../anthropometry"






ModuleLayout 
{
    id: root
    AnthroPersoWindow
    {
            id: anthroPersoWindow
    }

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
                    action: importBodySectionAction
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
                    text:"Body \&Sections"
                    shortcutChar: 'D'
                    toolWindow: bodySection
                    exclusiveGroup: moduletoolsGroup
                }
                ModuleToolWindowButton {
                    id: dimensionButton
                    text:"Body \&Dimensions"
                    shortcutChar: 'S'
                    toolWindow: bodyDimension
                    exclusiveGroup: moduletoolsGroup
                }
                ModuleToolWindowButton {
                    id: targetbodydimButton
                    text:"\&Target Body Dimensions"
                    shortcutChar: 'T'
                    toolWindow: persoSourceTargetDialog
                    exclusiveGroup: moduletoolsGroup
                }
                ModuleToolWindowButton {
                    id: krigingdeformationButton
                    text:"\&Kriging Deformation"
                    shortcutChar: 'K'
                    toolWindow: krigingdeformation
                    exclusiveGroup: moduletoolsGroup
                }
                ModuleToolWindowButton 
                {
                    text:"Anthropometry"
                    toolWindow: anthroPersoWindow
                    shortcutChar: "A"
                    checkable: true
                }  
            }
        }
        GroupBox
        {
            id: displaymodule
            title: qsTr("Module Display")
            anchors.top: moduletools.bottom
            Layout.fillWidth: true
            ColumnLayout {
                CheckBox {
                    id: optionShowTargetCheck
                    Layout.fillWidth : true
                    text: qsTr("Show target dimensions")
                    onClicked: {
                        myBodySectionPersonalizing.optionShowTarget=checked
                    }
                    Component.onCompleted: checked = false
                }
                CheckBox {
                    id: optionShowTargetControlPointCheck
                    Layout.fillWidth : true
                    text: qsTr("Show target control points")
                    onClicked: myBodySectionPersonalizing.optionShowTargetControlPoint=checked
                    Component.onCompleted: checked = false
                }
            }
        }
        DisplayGroupBox
        {
            id: myDisplayGroupBox
            anchors.top: displaymodule.bottom
            Layout.fillWidth: true
            anchors.left: parent.left
            anchors.right: parent.right
        }
        ModuleToolWindowButton
        {
            id: pickButton
            text:"\&Picking"
            toolWindow: pickingWindow
            shortcutChar: "P"
        }
        ModuleToolWindowButton
        {
            id: blankButton
            text:"\&Blank elements"
            toolWindow: blankingWindow
            shortcutChar: "B"
        }
        DispSettingsGroupBox
        {
            anchors.bottom: parent.bottom
            anchors.margins : itemMargin
            Layout.fillWidth : true
        }
        Listmodeldimensiontype {
            id: mylistetype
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
        PickersOptionWindow
        {
            id: pickingWindow
        }
        BlankingOptionWindow
        {
            id: blankingWindow
        }
        Action {
            id: importBodySectionAction
            text: qsTr("Import Body Sections")
            tooltip: qsTr("Import Body Sections and Body Dimensions described in xml file")
            onTriggered: {
                openBodySectionDialog.open()
            }
        }
        FileDialog {
            id: openBodySectionDialog
            title: qsTr("Import Body Section file")
            nameFilters: [ "xml files (*.xml)" ]
            onAccepted: myBodySectionPersonalizing.importBodySection(openBodySectionDialog.fileUrl)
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
                    myBodySectionPersonalizing.setCurrentBodySegment("")
                    myBodySectionPersonalizing.setCurrentBodydim(myBodySectionPersonalizing.bodySectionSourceTarget.getDimName(row))
                    myBodySectionPersonalizing.setCurrentBodysectiondim(myBodySectionPersonalizing.bodySectionSourceTarget.getSectionName(row))
                }
            }
            onSetCurrentBodyLength: {
                if (row > -1) {
                    myBodySectionPersonalizing.setCurrentBodydim("")
                    myBodySectionPersonalizing.setCurrentBodysectiondim("")
                    myBodySectionPersonalizing.setCurrentBodySegment(myBodySectionPersonalizing.bodyLengthSourceTarget.getDimName(row))
                }
            }
            onClosing: {
                myBodySectionPersonalizing.setCurrentBodydim("")
                myBodySectionPersonalizing.setCurrentBodysectiondim("")
                myBodySectionPersonalizing.setCurrentBodySegment("")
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
                    myBodySectionPersonalizing.setCurrentBodySegment("")
                    myBodySectionPersonalizing.setCurrentBodydim(myBodySectionPersonalizing.bodySectionSourceTarget.getDimName(row))
                    myBodySectionPersonalizing.setCurrentBodysectiondim(myBodySectionPersonalizing.bodySectionSourceTarget.getSectionName(row))
                }
            }
            onSetCurrentBodyLength: {
                if (row > -1) {
                    myBodySectionPersonalizing.setCurrentBodydim("")
                    myBodySectionPersonalizing.setCurrentBodysectiondim("")
                    myBodySectionPersonalizing.setCurrentBodySegment(myBodySectionPersonalizing.bodyLengthSourceTarget.getDimName(row))
                }
            }
            onClosing: {
                myBodySectionPersonalizing.setCurrentBodydim("")
                myBodySectionPersonalizing.setCurrentBodysectiondim("")
                myBodySectionPersonalizing.setCurrentBodySegment("")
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
                bodySection._myBodySectionPersonalizing = myBodySectionPersonalizing
                bodySection._warningDialog = warningDialog
                bodyDimension._myBodySectionPersonalizing = myBodySectionPersonalizing
                bodyDimension._persoSourceTargetDialog = persoSourceNoTargetDialog
                bodyDimension._warningDialog = warningDialog
            }
            Connections
            {
                target: context
                onModelUpdated: contextVtkDisplay.Refresh();
            }
        }
//        Component.onCompleted: myBodySectionPersonalizing.InitModuleData()
    }
}
