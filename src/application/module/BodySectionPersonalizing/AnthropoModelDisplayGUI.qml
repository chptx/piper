import QtQuick 2.5

import QtQuick.Dialogs 1.2
import QtQuick.Controls 1.4
import QtQuick.Layouts 1.2

import QtQml.Models 2.2

import Piper 1.0

import piper.AnthropoModelDisplay 1.0

GroupBox {
    property alias anthropoModelDisplay: _myAnthropoModelDisplay

    AnthropoModelDisplay
    {
        id:_myAnthropoModelDisplay
    }

    title: "Display"

    function refresh() {
        _myAnthropoModelDisplay.displaySourceSegment(displaySourceSegment.checked, false)
        _myAnthropoModelDisplay.displaySourceSection(displaySourceSection.checked, false)
        _myAnthropoModelDisplay.displaySourceControlPointsSegment(displaySourceControlPoints.checked && displaySourceSegment.checked, false)
        _myAnthropoModelDisplay.displaySourceControlPointsSection(displaySourceControlPoints.checked && displaySourceSection.checked, false)
        _myAnthropoModelDisplay.displayTargetSegment(displayTargetSegment.checked, false)
        _myAnthropoModelDisplay.displayTargetSection(displayTargetSection.checked, false)
        _myAnthropoModelDisplay.displayTargetControlPointsSegment(displayTargetControlPoints.checked && displayTargetSegment.checked, false)
        _myAnthropoModelDisplay.displayTargetControlPointsSection(displayTargetControlPoints.checked && displayTargetSection.checked, false)
        _myAnthropoModelDisplay.displayPreview(displayPreview.checked, true)
    }
    function refreshPreview() {
        _myAnthropoModelDisplay.displayPreview(displayPreview.checked, true, true)
    }

    function clear() {
        _myAnthropoModelDisplay.displaySourceSegment(displaySourceSegment.checked, false)
        _myAnthropoModelDisplay.displaySourceSection(displaySourceSection.checked, false)
        _myAnthropoModelDisplay.displaySourceControlPointsSegment(displaySourceControlPoints.checked && displaySourceSegment.checked, false)
        _myAnthropoModelDisplay.displaySourceControlPointsSection(displaySourceControlPoints.checked && displaySourceSection.checked, false)
        _myAnthropoModelDisplay.displayTargetSegment(displayTargetSegment.checked, false)
        _myAnthropoModelDisplay.displayTargetSection(displayTargetSection.checked, false)
        _myAnthropoModelDisplay.displayTargetControlPointsSegment(displayTargetControlPoints.checked && displayTargetSegment.checked, false)
        _myAnthropoModelDisplay.displayTargetControlPointsSection(displayTargetControlPoints.checked && displayTargetSection.checked, true)
        _myAnthropoModelDisplay._myAnthropoModelDisplay(displayPreview.checked, true)
    }

    ColumnLayout {
        anchors.margins : itemMargin
        RowLayout {
            anchors.margins : itemMargin
            GroupBox {
                title: "Source"
                ColumnLayout {
                    anchors.margins : itemMargin
                    CheckBox {
                        id: displaySourceSection
                        text: qsTr("Body Sections")
                        Layout.fillWidth: true
                        checked: true
                        onClicked: {
                            refresh()
                        }
                    }
                    CheckBox {
                        id: displaySourceSegment
                        text: qsTr("Body Segments")
                        Layout.fillWidth: true
                        checked: true
                        onClicked: {
                            refresh()
                        }
                    }
                    CheckBox {
                        id: displaySourceControlPoints
                        text: qsTr("Control Points")
                        Layout.fillWidth: true
                        checked: true
                        onClicked: {
                            refresh()
                        }
                    }
                }
            }
            GroupBox {
                title: "Target"
                ColumnLayout {
                    anchors.margins : itemMargin
                    CheckBox {
                        id: displayTargetSection
                        text: qsTr("Body sections")
                        Layout.fillWidth: true
                        checked: false
                        onClicked: {
                            refresh()
                        }
                    }
                    CheckBox {
                        id: displayTargetSegment
                        text: qsTr("Body Segments")
                        Layout.fillWidth: true
                        checked: false
                        onClicked: {
                            refresh()
                        }
                    }
                    CheckBox {
                        id: displayTargetControlPoints
                        text: qsTr("Control Points")
                        Layout.fillWidth: true
                        checked: false
                        onClicked: {
                            refresh()
                        }
                    }
                }
            }
        }
        CheckBox {
            anchors.horizontalCenter: parent.horizontalCenter
            //Layout.fillWidth: true
            id: displayPreview
            checked: false
            text: qsTr("Display Preview")
            //                    tooltip: qsTr("Only Skin entities are deformed. Need at least on target dimension value defined.")
            onClicked: {
                refresh()
            }
        }

    }

}
