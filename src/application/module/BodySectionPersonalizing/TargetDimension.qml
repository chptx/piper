import Qt.labs.settings 1.0
import QtQuick.Dialogs 1.1
import QtQuick 2.3
import QtQuick.Window 2.2
import QtQuick.Controls 1.4
import QtQuick.Layouts 1.2
import Piper 1.0
import piper.BodySectionPersonalizing 1.0

ModuleToolWindow
{
    title: "Target Body dimensions"
    width : childrenRect.width + 20
    height : childrenRect.height + 20
    id: window


    property PersoSourceTargetDialog _persoSourceTargetDialog
    property BodySectionPersonalizing _myBodySectionPersonalizing
    property bool optionScaleSkeleton

    onOptionScaleSkeletonChanged: heightscalingCheckBox.checked = optionScaleSkeleton

    ColumnLayout
    {
        anchors.fill: parent
        anchors.margins : itemMargin
        Button {
            id: loadtargetButton
            Layout.fillWidth : true
            action: loadtargetAction
        }
        Button {
            id: targetbodydimButton
            Layout.fillWidth : true
            action: showtablesourcetargetDim
        }
        CheckBox {
            id: heightscalingCheckBox
            Layout.fillWidth : true
            text: qsTr("Scale skeleton to the target height")
            onClicked: optionScaleSkeleton=checked
            Component.onCompleted: checked = optionScaleSkeleton
        }
        GridLayout {
            Layout.fillWidth : true
            columns: 2
            Label {
                id: currentHeightLabel
                enabled: heightscalingCheckBox.checked
                Layout.fillWidth : true
                text: "Current (" + context.modelLengthUnit + ")"
                horizontalAlignment: TextInput.AlignLeft
            }
            Text {
                id: currentHeightText
                enabled: heightscalingCheckBox.checked
                Layout.fillWidth : true
                text: _myBodySectionPersonalizing.getHbmHeight()
                horizontalAlignment: TextInput.AlignLeft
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
                enabled: heightscalingCheckBox.checked
                text: "Target height (" + context.modelLengthUnit + ")"
                horizontalAlignment: TextInput.AlignLeft
            }
            TextField {
                id: targetHeightText
                Layout.fillWidth : true
                enabled: heightscalingCheckBox.checked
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
        }
        Button {
            id: savetargetButton
            anchors.left: parent.left
            anchors.right: parent.right
            action: savetargetAction
        }
        CheckBox {
            id: optionShowTargetCheck
            Layout.fillWidth : true
            text: qsTr("Show target dimensions")
            onClicked: {
                _myBodySectionPersonalizing.optionShowTarget=checked
            }
            Component.onCompleted: checked = false
        }

    }
    Action {
        id: loadtargetAction
        text: qsTr("Load Target")
        onTriggered: _myBodySectionPersonalizing.loadTargets()
    }

    Action {
        id: showtablesourcetargetDim
        text: qsTr("Target Dimension value")
        onTriggered: {
            _persoSourceTargetDialog.showtarget=true
            _persoSourceTargetDialog.show()
            _persoSourceTargetDialog.width= 850
        }
    }
    Action {
        id: savetargetAction
        text: qsTr("Save Target")
        onTriggered: _myBodySectionPersonalizing.saveTargets()
    }
    Component.onCompleted: {
        adjustWindowSizeToContent(20, 20)
        setCurrentWindowSizeFixed()
    }

}


