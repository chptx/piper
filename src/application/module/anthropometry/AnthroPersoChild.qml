import QtQuick 2.5

import QtQuick.Dialogs 1.2
import QtQuick.Controls 1.4
import QtQuick.Layouts 1.2

import QtQml.Models 2.2

import VtkQuick 1.0
import Piper 1.0

import piper.AnthroChildScaling 1.0

ModuleToolWindow
{
    title: "Child Scaling"
    width : childrenRect.width + 20
    height : childrenRect.height + 20
    id: window

    property alias targetage: ageTarget.valueComponent
    property alias controlpointset: listControlPoints.currentText;

    AnthroChildScaling
    {
        id:myAnthroChildScaling
    }

    function refresh() {
        myAnthroChildScaling.displayControlPointsSource(listControlPoints.currentText, displaySource.checked)
        myAnthroChildScaling.displayControlPointsTarget(listControlPoints.currentText, displayTarget.checked)
    }

    onVisibleChanged: {
        if (visible)
            refresh()
        else {
            myAnthroChildScaling.displayControlPointsSource(listControlPoints.currentText, false)
            myAnthroChildScaling.displayControlPointsTarget(listControlPoints.currentText, false)
        }
    }

    Connections {
        target: context
        onVisDataLoaded: {
            myAnthroChildScaling.init()
        }
    }
    Connections {
        target: myAnthroChildScaling
        onPreviewModelChanged: refresh()
    }

    RowLayout {
        anchors.fill: parent
        anchors.margins : itemMargin
        ColumnLayout {
            //anchors.fill: parent
            anchors.margins : itemMargin

            SpinSliderComponent {
                id: ageTarget
                title: "Target Age in months"
                Layout.fillWidth : true
                incValue: 1
                maxValue: 72
                minValue: 18
                decimals: 1
                //valueComponent: targetage
                Component.onCompleted: valueComponent = myAnthroChildScaling.getModelAge()
                updateValueWhileDragging: true
                Connections {
                    target: context
                    onMetadataUpdated: {
                        ageTarget.valueComponent = myAnthroChildScaling.getModelAge()
                    }
                }
            }
            RowLayout {
                Label {
                    Layout.fillWidth : true
                    text: "Set of Control Points"
                    horizontalAlignment: TextInput.AlignHCenter
                }
                ComboBox {
                    id: listControlPoints
                    model: myAnthroChildScaling.getListControlpointset()
                    currentIndex: find(controlpointset)
                    onCurrentIndexChanged: {
                        if (currentIndex > 0) {
                            myAnthroChildScaling.setListControlpointset(textAt(currentIndex))
                            krigingAutoLoaControlPointsName = textAt(currentIndex)
                        }
                        else {
                            krigingAutoLoaControlPointsName = "none"
                            myAnthroChildScaling.setListControlpointset("")
                        }
                    }
                    Connections {
                        target: context
                        onModelChanged: {
                            listControlPoints.model = myAnthroChildScaling.getListControlpointset()
                            listControlPoints.currentIndex = listControlPoints.find(controlpointset)
                            if (listControlPoints.currentIndex > 0)
                                krigingAutoLoaControlPointsName = controlpointset
                            else
                                krigingAutoLoaControlPointsName = "none"
                        }
                    }
                }
            }
            Button {
                id:previewButton
                anchors.margins : itemMargin
                Layout.fillWidth : true
                tooltip: qsTr("Generate target dimension. Skin only is deformed for preview.")
                action: previewAction
            }
            Button
            {
                id: applyKrigingButton
                action: applyKrigingAction
                anchors.margins : itemMargin
                Layout.fillWidth : true
            }
            Button {
                id: goKrigingButton
                anchors.margins : itemMargin
                Layout.fillWidth : true
                iconSource: "qrc:///icon/arrow-right.png"
                text: "Go to Kriging Module"
                onClicked: krigingAction.trigger();

            }
        }
        GroupBox {
            title: "Display Control Points"
            ColumnLayout {
                //anchors.fill: parent
                anchors.margins : itemMargin
                CheckBox {
                    id: displaySource
                    text: qsTr("Source Control Points")
                    Layout.fillWidth: true
                    checked: true
                    onClicked: {
                        myAnthroChildScaling.displayControlPointsSource(listControlPoints.currentText, checked)
                    }
                }
                CheckBox {
                    id: displayTarget
                    text: qsTr("Target Control Points")
                    Layout.fillWidth: true
                    checked: true
                    onClicked: {
                        myAnthroChildScaling.displayControlPointsTarget(listControlPoints.currentText, checked)
                    }
                }
            }
        }
    }

    Action{
        id: previewAction
        text: qsTr("Preview")
        onTriggered : myAnthroChildScaling.generatePreview( targetage)
    }

    Action {
        id: applyKrigingAction
        text: "Apply"
        shortcut: StandardKey.Refresh
        onTriggered: {
            myAnthroChildScaling.krige()
        }
    }
    Connections {
        target: myAnthroChildScaling
        onDeformed:
        {
            myModelValidator.text = context.getValidHistoryName("Model_Scaling")
            myModelValidator.open()
        }
    }

    ModelHistoryNameDialog {
        id: myModelValidator
        onAccepted: myAnthroChildScaling.setResultinHistory(text)
    }

    Component.onCompleted: {
        adjustWindowSizeToContent(20, 20)
    }
}
