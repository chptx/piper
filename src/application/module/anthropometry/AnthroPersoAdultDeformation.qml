import QtQuick 2.5

import QtQuick.Dialogs 1.2
import QtQuick.Controls 1.4
import QtQuick.Layouts 1.2

import QtQml.Models 2.2

import VtkQuick 1.0
import Piper 1.0

import piper.AnthropometryModule 1.0
import piper.AnthropoModelDisplay 1.0

ModuleToolWindow
{
    title: "Scaling by skin sections"
    width : childrenRect.width + 20
    height : childrenRect.height + 20
    id: window

    property alias controlpointset: listControlPoints.currentText;

    property AnthropometryModule _myAnthropometryModule

    AnthropoModelDisplay
    {
        id:_myAnthropoModelDisplay
    }

    function refresh() {
        _myAnthropoModelDisplay.displaySource(displaySourceSection.checked)
        _myAnthropoModelDisplay.displayControlPointsSource(displaySourceControlPoints.checked)
        _myAnthropoModelDisplay.displayControlPointsHeightSource(displaySourceControlPointsHeight.checked)
        _myAnthropoModelDisplay.displayTarget(displayTargetSection.checked)
        _myAnthropoModelDisplay.displayControlPointsTarget(displayTargetControlPoints.checked)
        _myAnthropoModelDisplay.displayControlPointsHeightTarget(displayTargetControlPointsHeight.checked)
    }

    onVisibleChanged: {
        if (visible)
            refresh()
        else {
            _myAnthropoModelDisplay.displaySource(false)
            _myAnthropoModelDisplay.displayControlPointsSource(false)
            _myAnthropoModelDisplay.displayControlPointsHeightSource(false)
            _myAnthropoModelDisplay.displayTarget(false)
            _myAnthropoModelDisplay.displayControlPointsSource(false)
            _myAnthropoModelDisplay.displayControlPointsHeightTarget(false)
        }
    }

    Connections {
        target: _myAnthropometryModule
        onAnthropoModelChanged: {
            if (visible)
                refresh()
        }
    }

    RowLayout {
        anchors.fill: parent
        anchors.margins : itemMargin
        ColumnLayout {
            //anchors.fill: parent
            anchors.margins : itemMargin
            //        GroupBox {
            //            id: anthropoModel
            //            anchors.margins: itemMargin
            //            Layout.fillWidth: true
            //            title: qsTr("Anthropometrc Model Tools")
            //            ColumnLayout {
            //                anchors.fill: parent
            //                //anchors.margins : itemMargin
            Text {
                id: loadmodel
                text: {if (_myAnthropometryModule.isAnthropoModelDefined() === false)
                        qsTr("No Model is loaded.")
                    else
                    qsTr("Anthropmetric Model is loaded.")
                }
                Connections
                {
                    target: _myAnthropometryModule
                    onAnthropoModelChanged: {
                        console.log("onAnthropoModelLoaded")
                        if (_myAnthropometryModule.isAnthropoModelDefined() === false)
                            qsTr("No Model is loaded.")
                        else
                        qsTr("Anthropometric Model is loaded.")
                    }
                }
            }
            Button {
                id: loadButton
                Layout.fillWidth: true
                action: loadAnthropoModelAction
                //                }
                //            }
            }
            RowLayout {
                Label {
                    Layout.fillWidth : true
                    text: "Set of Control Points"
                    horizontalAlignment: TextInput.AlignHCenter
                }
                ComboBox {
                    id: listControlPoints
                    model: _myAnthropometryModule.getListControlpointset()
                    currentIndex: find(controlpointset)
                    onCurrentIndexChanged: {
                        if (currentIndex > 0) {
                            _myAnthropometryModule.setListControlpointset(textAt(currentIndex))
                        }
                    }
                    Connections {
                        target: context
                        onModelChanged: {
                            listControlPoints.model = _myAnthropometryModule.getListControlpointset()
                            listControlPoints.currentIndex = listControlPoints.find(controlpointset)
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
                id: goBodySectionButton
                anchors.margins : itemMargin
                Layout.fillWidth : true
                iconSource: "qrc:///icon/arrow-right.png"
                text: "Go to Body Section module"
                onClicked: bodysectionModuleAction.trigger();
            }
        }
        GroupBox {
            title: "Display Source"
            ColumnLayout {
                //anchors.fill: parent
                anchors.margins : itemMargin
                CheckBox {
                    id: displaySourceSection
                    text: qsTr("Body sections")
                    Layout.fillWidth: true
                    checked: true
                    onClicked: {
                        _myAnthropoModelDisplay.displaySource(checked)
                    }
                }
                CheckBox {
                    id: displaySourceControlPoints
                    text: qsTr("Control Points")
                    Layout.fillWidth: true
                    checked: true
                    onClicked: {
                        _myAnthropoModelDisplay.displayControlPointsSource(checked)
                    }
                }
                CheckBox {
                    id: displaySourceControlPointsHeight
                    text: qsTr("Control Points for Height")
                    Layout.fillWidth: true
                    checked: true
                    onClicked: {
                        _myAnthropoModelDisplay.displayControlPointsHeightSource(checked)
                    }
                }
            }
        }
        GroupBox {
            title: "Display Target"
            ColumnLayout {
                //anchors.fill: parent
                anchors.margins : itemMargin
                CheckBox {
                    id: displayTargetSection
                    text: qsTr("Body sections")
                    Layout.fillWidth: true
                    checked: false
                    onClicked: {
                        _myAnthropoModelDisplay.displayTarget(checked)
                    }
                }
                CheckBox {
                    id: displayTargetControlPoints
                    text: qsTr("Control Points")
                    Layout.fillWidth: true
                    checked: false
                    onClicked: {
                        _myAnthropoModelDisplay.displayControlPointsTarget(checked)
                    }
                }
                CheckBox {
                    id: displayTargetControlPointsHeight
                    text: qsTr("Control Points for Height")
                    Layout.fillWidth: true
                    checked: false
                    onClicked: {
                        _myAnthropoModelDisplay.displayControlPointsHeightTarget(checked)
                    }
                }
            }
        }
    }
    Action {
        id: loadAnthropoModelAction
        text: qsTr("Import Anthropometric Model")
        tooltip: qsTr("Load Anthropometric model.")
        onTriggered: {
            loadAnthropoModelDialog.open()
        }
    }
    FileDialog {
        id: loadAnthropoModelDialog
        title: qsTr("Load Anthropometric model")
        nameFilters: [ "xml files (*.xml)" ]
        onAccepted: _myAnthropometryModule.loadAnthropoModel(loadAnthropoModelDialog.fileUrl)
    }
    Action{
        id: previewAction
        text: qsTr("Preview")
        onTriggered : _myAnthropometryModule.generatePreview( )
    }

    Action {
        id: applyKrigingAction
        text: "Apply"
        shortcut: StandardKey.Refresh
        onTriggered: {
            _myAnthropometryModule.krige()
        }
    }
    Connections {
        target: _myAnthropometryModule
        onDeformed:
        {
            myModelValidator.text = context.getValidHistoryName("Model_Scaling")
            myModelValidator.open()
        }
    }

    ModelHistoryNameDialog {
        id: myModelValidator
        onAccepted: _myAnthropometryModule.setResultinHistory(text)
    }

    Component.onCompleted: {
        adjustWindowSizeToContent(20, 20)
    }
}
