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

    property bool optionScaleSkeleton

    property BodySectionPersonalizing _myBodySectionPersonalizing

    onOptionScaleSkeletonChanged: {
        heightControlPointText.enabled = optionScaleSkeleton
        heightControlPointCombo.enabled = optionScaleSkeleton
    }

    ColumnLayout
    {
        anchors.fill: parent
        anchors.margins : itemMargin

        CheckBox {
            id: optionShowTargetControlPointCheck
            Layout.fillWidth : true
            text: qsTr("Show target control points")
            onClicked: _myBodySectionPersonalizing.optionShowTargetControlPoint=checked
            Component.onCompleted: checked = false
        }
        RowLayout {
            id: rowheightControlPoint
            Label {
                id: heightControlPointText
                //enabled: _myBodySectionPersonalizing.optionScaleSkeleton
                Layout.fillWidth : true
                text: "Set of control points"
                horizontalAlignment: TextInput.AlignHCenter
                Component.onCompleted: enabled = optionScaleSkeleton
            }
            ComboBox {
                id: heightControlPointCombo
                //enabled: _myBodySectionPersonalizing.optionScaleSkeleton
                Layout.fillWidth : true
                model: _myBodySectionPersonalizing.hbmcontrolpoints
                Connections {
                    target: _myBodySectionPersonalizing
                    onHeightcontrolPointsChanged: heightControlPointCombo.currentIndex = heightControlPointCombo.find(_myBodySectionPersonalizing.heightControlPoints)
                }
                onCurrentIndexChanged: {
                    if (heightControlPointCombo.currentIndex>0)
                        _myBodySectionPersonalizing.setHeightcontrolPoints( heightControlPointCombo.textAt(heightControlPointCombo.currentIndex))
                }
                Component.onCompleted: enabled = optionScaleSkeleton
            }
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
            text: "Apply Kriging"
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


    Component.onCompleted: {
        adjustWindowSizeToContent(20, 20)
        setCurrentWindowSizeFixed()
    }
}


