import Qt.labs.settings 1.0
import QtQuick.Dialogs 1.1
import QtQuick 2.3
import QtQuick.Window 2.2
import QtQuick.Controls 1.4
import QtQuick.Layouts 1.2

import Piper 1.0
import piper.BodySectionPersonalizing 1.0
import "../anthropometry"

ModuleToolWindow
{
    title: "Target Body dimensions"
    width : childrenRect.width + 20
    height : childrenRect.height + 20
    id: window


    property BodySectionPersonalizing _myBodySectionPersonalizing

    ColumnLayout
    {
        anchors.fill: parent
        anchors.margins : itemMargin
        RowLayout{
            Layout.fillWidth : true
            Button {
                id: loadtargetButton
                Layout.fillWidth : true
                action: loadtargetAction
            }
            Button {
                id: importtargetButton
                Layout.fillWidth : true
                action: importTargetAction
            }
        }
        ModuleToolWindowButton
        {
            text:"Create Anthropometric target"
            toolWindow: anthroPerso
            shortcutChar: "A"
            checkable: true
        }
        GridLayout {
            Layout.fillWidth : true
            columns: 2
            Label {
                id: currentHeightLabel
                //enabled: heightscalingCheckBox.checked
                Layout.fillWidth : true
                text: "Current (" + context.modelLengthUnit + ")"
                horizontalAlignment: TextInput.AlignLeft
            }
            Text {
                id: currentHeightText
                //enabled: heightscalingCheckBox.checked
                Layout.fillWidth : true
                text: _myBodySectionPersonalizing.getHbmHeight()
                horizontalAlignment: TextInput.AlignLeft
                Connections {
                    target: context
                    onMetadataChanged: currentHeightText.text = _myBodySectionPersonalizing.getHbmHeight()
                }
                Connections {
                    target: context
                    onModelChanged: currentHeightText.text = _myBodySectionPersonalizing.getHbmHeight()
                }
                Connections {
                    target: _myBodySectionPersonalizing
                    onOptionScaleSkeletonChanged: currentHeightText.text = _myBodySectionPersonalizing.getHbmHeight()
                }
            }

            Label {
                id: targetHeightLabel
                Layout.fillWidth : true
                //enabled: heightscalingCheckBox.checked
                text: "Target height (" + context.modelLengthUnit + ")"
                horizontalAlignment: TextInput.AlignLeft
            }
            TextField {
                id: targetHeightText
                Layout.fillWidth : true
                //enabled: heightscalingCheckBox.checked
                placeholderText:qsTr("Target height")
                text: _myBodySectionPersonalizing.targetHeight
                onEditingFinished: {
                    _myBodySectionPersonalizing.targetHeight = text
                }
                Connections {
                    target: _myBodySectionPersonalizing
                    onTargetHeightChanged: targetHeightText.text = _myBodySectionPersonalizing.targetHeight
                }
            }
            Label {
                id: heightControlPointText
                Layout.fillWidth : true
                enabled: heightscalingCheckBox.checked
                text: "Constraint on skeleton"
                horizontalAlignment: TextInput.AlignLeft
//                Component.onCompleted: enabled = _myBodySectionPersonalizing.optionScaleSkeleton
            }
            ComboBox {
                id: heightControlPointCombo
                Layout.fillWidth : true
                enabled: heightscalingCheckBox.checked
                model: _myBodySectionPersonalizing.hbmcontrolpoints
                Connections {
                    target: _myBodySectionPersonalizing
                    onHeightcontrolPointsChanged: {
                        heightControlPointCombo.currentIndex = heightControlPointCombo.find(_myBodySectionPersonalizing.heightcontrolPoints)
                    }
                }
                onCurrentIndexChanged: {
                    if (heightControlPointCombo.currentIndex>0)
                        _myBodySectionPersonalizing.setHeightcontrolPoints( heightControlPointCombo.textAt(heightControlPointCombo.currentIndex))
                    else
                        heightControlPointCombo.currentIndex == 0
                }
//                Component.onCompleted: enabled = _myBodySectionPersonalizing.optionScaleSkeleton
            }

        }
        CheckBox {
            id: heightscalingCheckBox
            Layout.fillWidth : true
            text: qsTr("do not scale skeleton to the target height\n(this may lead to deformation artefact, Use it only for small change in body shape.)")
//            tooltip: qsTr("this may lead to deformation artefact, Use it only for small change in body shape.")
            onClicked: _myBodySectionPersonalizing.optionScaleSkeleton=(checked !== true)
            Component.onCompleted: {
                checked = (_myBodySectionPersonalizing.optionScaleSkeleton !== true)
            }
        }
    }
    AnthroPerso
    {
        id: anthroPerso
    }
    Action {
        id: loadtargetAction
        enabled: context.hasModel
        text: qsTr("Use current targets")
        tooltip: qsTr("Use targets that are currently loaded within the internal target list")
        onTriggered: _myBodySectionPersonalizing.loadTargets()
    }

    Component.onCompleted: {
        adjustWindowSizeToContent(20, 20)
        setCurrentWindowSizeFixed()
    }

    Action {
        id: importTargetAction
        enabled: context.hasModel
        text: qsTr("Load targets from file")
        tooltip: qsTr("Import targets from file")
        onTriggered: importTargetDialog.open()
    }
    FileDialog {
        id: importTargetDialog
        title: qsTr("Import target...")
        nameFilters: ["Target files (*.ptt)"]
        onAccepted: myBodySectionPersonalizing.loadTargetsFromFile(importTargetDialog.fileUrl)
    }
}


