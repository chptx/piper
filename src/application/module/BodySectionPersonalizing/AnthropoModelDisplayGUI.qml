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
        _myAnthropoModelDisplay.displayTargetControlPointsSection(displayTargetControlPoints.checked && displayTargetSection.checked, true)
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
    }
    function highlightCurrentSourceSegment(name, refresh) {


    }

    RowLayout {
        //anchors.fill: parent
        anchors.margins : itemMargin
        GroupBox {
            title: "Source"
            ColumnLayout {
                //anchors.fill: parent
                anchors.margins : itemMargin
                CheckBox {
                    id: displaySourceSection
                    text: qsTr("Body Sections")
                    Layout.fillWidth: true
                    checked: true
                    onClicked: {
                        _myAnthropoModelDisplay.displaySourceControlPointsSection(checked && displaySourceControlPoints.checked, false)
                        _myAnthropoModelDisplay.displaySourceSection(checked, true)
                    }
                }
                CheckBox {
                    id: displaySourceSegment
                    text: qsTr("Body Segments")
                    Layout.fillWidth: true
                    checked: true
                    onClicked: {
                        _myAnthropoModelDisplay.displaySourceControlPointsSegment(checked && displaySourceControlPoints.checked, false)
                        _myAnthropoModelDisplay.displaySourceSegment(checked, true)
                    }
                }
                CheckBox {
                    id: displaySourceControlPoints
                    text: qsTr("Control Points")
                    Layout.fillWidth: true
                    checked: true
                    onClicked: {
                        _myAnthropoModelDisplay.displaySourceControlPointsSegment(checked && displaySourceSegment.checked, false)
                        _myAnthropoModelDisplay.displaySourceControlPointsSection(checked && displaySourceSection.checked, true)
                    }
                }
            }
        }
        GroupBox {
            title: "Target"
            ColumnLayout {
                //anchors.fill: parent
                anchors.margins : itemMargin
                CheckBox {
                    id: displayTargetSection
                    text: qsTr("Body sections")
                    Layout.fillWidth: true
                    checked: false
                    onClicked: {
                        _myAnthropoModelDisplay.displayTargetControlPointsSection(checked && displayTargetControlPoints.checked, false)
                        _myAnthropoModelDisplay.displayTargetSection(checked, true)
                    }
                }
                CheckBox {
                    id: displayTargetSegment
                    text: qsTr("Body Segments")
                    Layout.fillWidth: true
                    checked: false
                    onClicked: {
                        _myAnthropoModelDisplay.displayTargetControlPointsSegment(checked && displayTargetControlPoints.checked, false)
                        _myAnthropoModelDisplay.displayTargetSegment(checked, true)
                    }
                }
                CheckBox {
                    id: displayTargetControlPoints
                    text: qsTr("Control Points")
                    Layout.fillWidth: true
                    checked: false
                    onClicked: {
                        _myAnthropoModelDisplay.displayTargetControlPointsSegment(checked && displayTargetSegment.checked, false)
                        _myAnthropoModelDisplay.displayTargetControlPointsSection(checked && displayTargetSection.checked, true)
                    }
                }
            }
        }
    }
}
