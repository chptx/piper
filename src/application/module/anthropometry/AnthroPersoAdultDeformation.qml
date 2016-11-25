import QtQuick 2.5

import QtQuick.Dialogs 1.2
import QtQuick.Controls 1.4
import QtQuick.Layouts 1.2

import QtQml.Models 2.2

import VtkQuick 1.0
import Piper 1.0

import piper.AnthropometryModule 1.0
import "../BodySectionPersonalizing"

ModuleToolWindow
{
    title: "Scaling by skin sections"
    width : childrenRect.width + 20
    height : childrenRect.height + 20
    id: window

    property AnthropometryModule _myAnthropometryModule

    onVisibleChanged: {
        if (visible)
            myAnthropoModelDisplayGUI.refresh()
        else {
            myAnthropoModelDisplayGUI.clear()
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
                        qsTr("Anthropmetric Model is NOT loaded.")
                    else
                        qsTr("Anthropmetric Model is loaded.")
                }
                Connections
                {
                    target: _myAnthropometryModule
                    onAnthropoModelChanged: {
                        if (_myAnthropometryModule.isAnthropoModelDefined() === false)
                            loadmodel.text=qsTr("Anthropmetric Model is NOT loaded..")
                        else
                            loadmodel.text=qsTr("Anthropometric Model is loaded.")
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
//            RowLayout {
//                Label {
//                    Layout.fillWidth : true
//                    text: "Set of Control Points"
//                    horizontalAlignment: TextInput.AlignHCenter
//                }
//                ComboBox {
//                    id: listControlPoints
//                    model: _myAnthropometryModule.getListControlpointset()
//                    currentIndex: find(controlpointset)
//                    onCurrentIndexChanged: {
//                        if (currentIndex > 0) {
//                            _myAnthropometryModule.setListControlpointset(textAt(currentIndex))
//                        }
//                    }
//                    Connections {
//                        target: context
//                        onModelChanged: {
//                            listControlPoints.model = _myAnthropometryModule.getListControlpointset()
//                            listControlPoints.currentIndex = listControlPoints.find(controlpointset)
//                        }
//                    }
//                }
//            }

            CheckBox {
                id:previewButton
                text: qsTr("Display Preview")
                enabled: _myAnthropometryModule.isAnthropoModelLoaded
                anchors.margins : itemMargin
                Layout.fillWidth : true
                checked: false
                onCheckedChanged: {
                   if (_myAnthropometryModule.isPreviewDone())
                       _myAnthropoModelDisplay.displayPreview(checked, true)
                   else
                        _myAnthropometryModule.generatePreview() // this will fire a signal that will call displayPreview in the end
                }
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
        AnthropoModelDisplayGUI {
            id: myAnthropoModelDisplayGUI
            //anchors.right: parent.right
            Connections {
                target: _myAnthropometryModule
                onAnthropoModelChanged: {
                    _myAnthropoModelDisplay.setPreviewValid(false);
                    if (visible)
                        refresh()
                }
                onDeformed: {
                    _myAnthropoModelDisplay.setPreviewValid(false);
                    myModelValidator.text = context.getValidHistoryName("Model_Scaling")
                    myModelValidator.open()
                    if (visible)
                        refresh()
                }
                onPreviewModelChanged: {
                    _myAnthropoModelDisplay.setPreviewValid(false);
                    if (visible && previewButton.checked)
                        _myAnthropoModelDisplay.updatePreview()
                }
                onTargetsUpdated: {
                    _myAnthropoModelDisplay.setPreviewValid(false);
                    if (visible)
                        refresh()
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
    Action {
        id: applyKrigingAction
        enabled : _myAnthropometryModule.isAnthropoModelLoaded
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
