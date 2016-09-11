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
    content: defaultViewerContent
    toolbar:ColumnLayout {
        anchors.fill: parent
        anchors.margins : itemMargin

        Button {
            id: loadButton
            anchors.top: parent.top
            anchors.left: parent.left
            anchors.right: parent.right
            action: importBodySectionAction
        }
        Button {
            id: exportButton
            anchors.left: parent.left
            anchors.right: parent.right
            anchors.top: loadButton.bottom
            action: exportAction
        }
        GroupBox
        {
            id: moduletools
            anchors.left: parent.left
            anchors.right: parent.right
            title: qsTr("Module Tools")
            anchors.top: exportButton.bottom
            ColumnLayout {
                anchors.fill: parent
                Layout.fillWidth: true
                ExclusiveGroup
                {
                    id: moduletoolsGroup
                }
                ModuleToolWindowButton {
                    id: sectionButton
                    text:"\&Body Dimensions"
                    toolWindow: bodySection
                    checkable: true
                    exclusiveGroup: moduletoolsGroup
                }
                ModuleToolWindowButton {
                    id: dimensionButton
                    text:"\&Body Sections"
                    toolWindow: bodyDimension
                    checkable: true
                    exclusiveGroup: moduletoolsGroup
                }
                ModuleToolWindowButton {
                    id: targetDimensionButton
                    text:"\&Target Dimensions"
                    toolWindow: targetDimension
                    checkable: true
                }
                ModuleToolWindowButton {
                    id: krigingdeformationButton
                    text:"\&Kriging Deformation"
                    toolWindow: krigingdeformation
                    checkable: true
                }
                DisplayGroupBox
                {
                    Layout.fillWidth: true
                }

            }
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
            Connections {
                target: myBodySectionPersonalizing
                onOptionScaleSkeletonChanged: targetDimension.optionScaleSkeleton = myBodySectionPersonalizing.optionScaleSkeleton
            }
        }
        Krigingdeformation {
            id: krigingdeformation
            Connections {
                target: targetDimension
                onOptionScaleSkeletonChanged: krigingdeformation.optionScaleSkeleton = targetDimension.optionScaleSkeleton
            }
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
                if (row > -1)
                    myBodySectionPersonalizing.setCurrentBodysectiondim(myBodySectionPersonalizing.persoSourceTarget.getSectionName(row))
                else bodyDimension.deselectAllBodydim()
            }
            onRejected: {
                bodyDimension.deselectAllBodydim()
            }
            onVisibleChanged: {
                if (visible) {
                    myBodySectionPersonalizing.initPersoSourceTarget()
                }
                bodyDimension.deselectAllBodydim()
            }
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
                bodyDimension._myBodySectionPersonalizing = myBodySectionPersonalizing
                bodyDimension._persoSourceTargetDialog = persoSourceTargetDialog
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
                    myBodySectionPersonalizing.optionVisualizationOn = true // only switch this on after the VtkDisplay is ready
                }
            }
            Connections  {
                target: context
                onModelChanged:
                {
                    myBodySectionPersonalizing.InitModuleDisplayWithEmptyModel() // only switch this on after the VtkDisplay is ready
                    myBodySectionPersonalizing.InitModuleData()
                }
            }

        }
    }
}
