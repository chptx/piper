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
        }
        CheckBox
        {
            checked: false
            text: qsTr("Display bones preview")
            Layout.fillWidth: true
            onCheckedChanged :
            {
                _myBodySectionPersonalizing.toggleBonePreview(checked)
            }
        }
        GroupBox
        {
            id: smartKrigingOptions
            title : qsTr("Smart Kriging")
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
        }
        Button
        {
            id: applyKrigingButton
            action: applyKrigingAction
            tooltip: qsTr("Apply Kriging transformation")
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
        text: "Apply"
        shortcut: StandardKey.Refresh
        onTriggered: {
            _myBodySectionPersonalizing.krige()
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


