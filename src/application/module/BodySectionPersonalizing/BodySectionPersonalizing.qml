import QtQuick 2.3
import QtQuick.Controls 1.4
import QtQuick.Layouts 1.2
import QtQuick.Controls.Styles 1.2
//import QtQuick.Controls.Private 1.0
import QtQuick.Dialogs 1.2

import Piper 1.0
import piper.BodySectionPersonalizing 1.0
import VtkQuick 1.0



//import "qrc:///qml"

ModuleLayout 
{
    id: root
    property bool optionScaleSkeleton


    content: defaultViewerContent
    toolbar:ColumnLayout {
        anchors.fill: parent
        GroupBox
        {
            id: bodysectionstools
            title: qsTr("Body Sections")
            anchors.top: parent.top
            Layout.fillWidth: true
            ColumnLayout {
                anchors.fill: parent
                Button {
                    id: loadButton
                    Layout.fillWidth: true
                    action: importBodySectionAction
                }
                Button {
                    id: exportButton
                    Layout.fillWidth: true
                    action: exportAction
                }
            }
        }
        GroupBox
        {
            id: moduletools
            title: qsTr("Module Tools")
            anchors.top: bodysectionstools.bottom
            ColumnLayout {
                anchors.fill: parent
                Layout.fillWidth: true
                ExclusiveGroup
                {
                    id: moduletoolsGroup
                }
                ModuleToolWindowButton {
                    id: sectionButton
                    text:"Body \&Sections"
                    shortcutChar: 'D'
                    toolWindow: bodySection
                    checkable: true
                    exclusiveGroup: moduletoolsGroup
                }
                ModuleToolWindowButton {
                    id: dimensionButton
                    text:"Body \&Dimensions"
                    shortcutChar: 'S'
                    toolWindow: bodyDimension
                    checkable: true
                    exclusiveGroup: moduletoolsGroup
                }
                ModuleToolWindowButton {
                    id: targetDimensionButton
                    text:"\&Target Dimensions"
                    shortcutChar: 'T'
                    toolWindow: targetDimension
                    checkable: true
                }
                ModuleToolWindowButton {
                    id: krigingdeformationButton
                    text:"\&Kriging Deformation"
                    shortcutChar: 'K'
                    toolWindow: krigingdeformation
                    checkable: true
                }
            }
        }
        DisplayGroupBox
        {
            anchors.top: moduletools.bottom
            Layout.fillWidth: true
            anchors.left: parent.left
            anchors.right: parent.right
        }
        Listmodeldimensiontype {
            id: mylistetype
        }
        BodyDimension {
            id: bodyDimension
        }
        BodySection {
            id: bodySection
        }
        TargetDimension {
            id: targetDimension
            onOptionScaleSkeletonChanged: root.optionScaleSkeleton = optionScaleSkeleton
        }
        Krigingdeformation {
            id: krigingdeformation
            onOptionScaleSkeletonChanged: root.optionScaleSkeleton = optionScaleSkeleton
        }
        Action {
            id: importBodySectionAction
            text: qsTr("Load Body Sections")
            onTriggered: {
                openBodySectionDialog.open()
            }
        }
        FileDialog {
            id: openBodySectionDialog
            title: qsTr("open Body Section file")
            nameFilters: [ "xml files (*.xml)" ]
            onAccepted: myBodySectionPersonalizing.importBodySection(openBodySectionDialog.fileUrl)
        }
        Action {
            id: exportAction
            text: qsTr("Export")
            onTriggered: exportBodySectionDialog.open()
        }
        FileDialog {
            id: exportBodySectionDialog
            title: qsTr("export Body Section file")
            selectExisting: false
            nameFilters: [ "xml files (*.xml)" ]
            onAccepted: myBodySectionPersonalizing.exportBodySection(exportBodySectionDialog.fileUrl)
        }
        PersoSourceTargetDialog {
            id: persoSourceTargetDialog
            tablemodel: myBodySectionPersonalizing.persoSourceTarget
            showtarget: false
            onTargetValueChanged: {
                myBodySectionPersonalizing.setNewTargetValue( myBodySectionPersonalizing.persoSourceTarget.getDimName(section), newvalue)
            }
            onSetCurrentItem: {
                if (row > -1) {
                    myBodySectionPersonalizing.setCurrentBodydim(myBodySectionPersonalizing.persoSourceTarget.getDimName(row))
                    myBodySectionPersonalizing.setCurrentBodysectiondim(myBodySectionPersonalizing.persoSourceTarget.getSectionName(row))
                }
//                else bodyDimension.deselectAllBodydim()
            }
            onClosing: {
                myBodySectionPersonalizing.setCurrentBodydim("")
                myBodySectionPersonalizing.setCurrentBodysectiondim("")
                bodyDimension.deselectAllBodydim()
                persoSourceTargetDialog.deselectAll()
            }
            onVisibleChanged: {
                if (visible) {
                    myBodySectionPersonalizing.initPersoSourceTarget()
                }
                bodyDimension.deselectAllBodydim()
            }
//            Connections {
//                target: myBodySectionPersonalizing
//                onCurrentBodySectiondimChanged: persoSourceTargetDialog.setCurrentBodysectiondim( myBodySectionPersonalizing.getCurrentBodySectionDim())
//            }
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
                targetDimension._persoSourceTargetDialog = persoSourceTargetDialog
                targetDimension.optionScaleSkeleton = myBodySectionPersonalizing.optionScaleSkeleton
                krigingdeformation._myBodySectionPersonalizing = myBodySectionPersonalizing
                krigingdeformation.optionScaleSkeleton = myBodySectionPersonalizing.optionScaleSkeleton
                bodySection._myBodySectionPersonalizing = myBodySectionPersonalizing
                bodySection._warningDialog = warningDialog
                bodyDimension._myBodySectionPersonalizing = myBodySectionPersonalizing
                bodyDimension._persoSourceTargetDialog = persoSourceTargetDialog
                bodyDimension._warningDialog = warningDialog

                root.optionScaleSkeleton = myBodySectionPersonalizing.optionScaleSkeleton
            }
            Connections {
                target: myBodySectionPersonalizing
                onModelChanged: {
                    myModelValidator.open()
                }
            }
            Connections {
                target: context
                onVisDataLoaded:
                {
                    myBodySectionPersonalizing.optionVisualizationOn = true;
                }
            }
            Connections  {
                target: context
                onModelChanged: // usefull when model is empty
                {
                    myBodySectionPersonalizing.InitModuleDisplayWithEmptyModel()
                }
            }
            Connections  {
                target: myBodySectionPersonalizing
                onOptionScaleSkeletonChanged:
                {
                    root.optionScaleSkeleton = myBodySectionPersonalizing.optionScaleSkeleton
                    krigingdeformation.optionScaleSkeleton = myBodySectionPersonalizing.optionScaleSkeleton
                    targetDimension.optionScaleSkeleton = myBodySectionPersonalizing.optionScaleSkeleton
                }
            }
            Connections  {
                target: root
                onOptionScaleSkeletonChanged:
                {
                    myBodySectionPersonalizing.optionScaleSkeleton = root.optionScaleSkeleton
                }
            }
        }
    }
}
