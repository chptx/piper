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


        Button
        {
            id: previewButton
            action: previewAction
            Layout.fillWidth: true
            tooltip: qsTr("Preview transformation (skin only)")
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

    Action {
        id: previewAction
        text: "Preview"
        onTriggered: _myBodySectionPersonalizing.generatePreview()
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


