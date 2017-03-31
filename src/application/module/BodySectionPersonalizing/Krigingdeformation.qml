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
    title: "Kriging Deformation"
    width : childrenRect.width + 20
    height : childrenRect.height + 20
    id: window

    property BodySectionPersonalizing _myBodySectionPersonalizing


    ColumnLayout
    {
        anchors.fill: parent
        anchors.margins : itemMargin


        CheckBox
        {
            id: skinPreviewCheckbox
            checked: false
            text: qsTr("Display skin preview")
            Layout.fillWidth: true
            onCheckedChanged :
            {
                _myBodySectionPersonalizing.toggleSkinPreview(checked)
            }
            Connections
            {
                target: _myBodySectionPersonalizing
                onKrigingReset: skinPreviewCheckbox.checked = false
            }
        }
        CheckBox
        {
            id: bonePreviewCheckbox
            checked: false
            text: qsTr("Display bones preview")
            Layout.fillWidth: true
            onCheckedChanged :
            {
                _myBodySectionPersonalizing.toggleBonePreview(checked)
            }
            Connections
            {
                target: _myBodySectionPersonalizing
                onKrigingReset: bonePreviewCheckbox.checked = false
            }
        }
        GroupBox
        {
            id: smartKrigingOptions
            title : qsTr("Smart Kriging")
            ColumnLayout
            {
                CheckBox
                {
                    checked: _myBodySectionPersonalizing.useGeodesicSkin
                    text: qsTr("Use topology-aware distance")
                 //   tooltip: qsTr("When transforming the skin, distance determines the area of influence for each point. Using topology-aware distance will ensure that points that are close to each other in terms of euclidean distance won't affect each other if they are not also close topologically.")
                    Layout.fillWidth: true
                    onCheckedChanged :
                    {
                        _myBodySectionPersonalizing.useGeodesicSkin = checked
                        if (skinPreviewCheckbox.checked)
                            _myBodySectionPersonalizing.toggleSkinPreview(skinPreviewCheckbox.checked)
                    }
                }
                Button
                {
                    id: applyKrigingSkinTOnlyButton
                    action: applyKrigingSkinTOnlyAction
                    tooltip: qsTr("Apply Kriging - skin is first transformed based on the sections and then used as a target for the final kriging step, i.e. everything is transformed according to the skin")
                    Layout.fillWidth: true
                }
                Button
                {
                    id: applyKrigingBonesTOnlyButton
                    action: applyKrigingBonesTOnlyAction
                    tooltip: qsTr("Apply Kriging - bones are first transformed based on the segments and then used as a target for the final kriging step, i.e. everything is transformed according to the bones")
                    Layout.fillWidth: true
                }
                Button
                {
                    action: applySmartKrigingAction
                    tooltip: qsTr("Apply Kriging - bones and skin are first transformed separately based on the segments/sections and then used as a target for the final kriging step")
                    Layout.fillWidth: true
                }
            }
        }
        Button
        {
            id: applyKrigingButton
            action: applyKrigingAction
            tooltip: qsTr("Apply Kriging transformation without using any intermediate targets - the transformation field is dervied directly from the control points of the body section and segments")
            Layout.fillWidth: true
        }

        Button {
            id: saveControlPointsButton
            anchors.left: parent.left
            anchors.right: parent.right
            action: saveControlPointsAction

        }

        Button {
            id: applydeformationButton
            anchors.left: parent.left
            anchors.right: parent.right
            iconSource: "qrc:///icon/arrow-right.png"
            text: "Go to Kriging Module"
            onClicked: krigingAction.trigger();

        }

    }

    ControlPointsNameDialog {
        id: myControlPointsDialog
        text: _myBodySectionPersonalizing.getValidControlPointName()
        onAccepted: {
            krigingAutoLoaControlPointsName = text
            _myBodySectionPersonalizing.saveKrigingControlPoints(text)
        }
        onRejected: krigingAutoLoaControlPointsName = "none"
        onVisibleChanged: {
            if (visible) {
                text=_myBodySectionPersonalizing.getValidControlPointName()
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

    Action {
        id: applyKrigingAction
        text: "Apply - no intermediate targets"
        shortcut: StandardKey.Refresh
        onTriggered: {
            _myBodySectionPersonalizing.krige(false, false, false)
        }
    }
    
    Action {
        id: applySmartKrigingAction
        text: "Apply - based on bones and skin"
        shortcut: StandardKey.Refresh
        onTriggered: {
            _myBodySectionPersonalizing.krige(true, true, true)
        }
    }

    Action {
        id: applyKrigingBonesTOnlyAction
        text: "Apply - based only on bones"
        shortcut: StandardKey.Refresh
        onTriggered: {
            _myBodySectionPersonalizing.krige(true, false, true)
        }
    }

    Action {
        id: applyKrigingSkinTOnlyAction 
        text: "Apply - based only on skin"
        shortcut: StandardKey.Refresh
        onTriggered: {
            _myBodySectionPersonalizing.krige(true, true, false)
        }
    }
    
    Component.onCompleted: {
        adjustWindowSizeToContent();
        setCurrentWindowSizeFixed();
    }

    Connections {
        target: _myBodySectionPersonalizing
        onDeformed:
        {
            myModelValidator.text = context.getValidHistoryName("Model_Scaling")
            myModelValidator.open()
        }
    }

    ModelHistoryNameDialog {
        id: myModelValidator
        onAccepted: _myBodySectionPersonalizing.setResultinHistory(text)
    }
}


