import QtQuick 2.5

import QtQuick.Dialogs 1.2
import QtQuick.Controls 1.4
import QtQuick.Layouts 1.2

import QtQml.Models 2.2

import VtkQuick 1.0
import Piper 1.0

import piper.AnthropometryModule 1.0
import piper.BodySectionPersonalizing 1.0


ModuleToolWindow
{
    title: "Scaling by skin sections"
    width : childrenRect.width + 20
    height : childrenRect.height + 20
    id: window

//    property AnthropometryModule _myAnthropometryModule

    BodySectionPersonalizing {
        id: myBodySectionPersonalizing
    }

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
                text: {if (myBodySectionPersonalizing.isAnthropoModelDefined() === false)
                        qsTr("Anthropmetric Model is NOT loaded.")
                    else
                        qsTr("Anthropmetric Model is loaded.")
                }
                Connections
                {
                    target: myBodySectionPersonalizing
                    onAnthropoModelChanged: {
                        if (myBodySectionPersonalizing.isAnthropoModelDefined() === false)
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
            Connections {
                target: myBodySectionPersonalizing
                onAnthropoModelChanged: {
                    if (visible) {
                        myAnthropoModelDisplayGUI.refresh()
                    }
                }
            }
            Connections {
                target: myBodySectionPersonalizing
                onAnthropoModelCleared: {
                    if (visible)
                        myAnthropoModelDisplayGUI.clearAnthropoModelDisplay()
                }
            }
            Connections {
                target: context
                onModelUpdated: {
                    if (visible)
                        myAnthropoModelDisplayGUI.refreshPreview()
                }
            }
            Connections {
                target: context
                onVisDataLoaded: {
                    if (visible)
                        myAnthropoModelDisplayGUI.refreshPreview()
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
        onAccepted: myBodySectionPersonalizing.importAnthropoModel(loadAnthropoModelDialog.fileUrl)
    }
    Action {
        id: applyKrigingAction
        enabled : myBodySectionPersonalizing.isAnthropoModelLoaded
        text: "Apply"
        shortcut: StandardKey.Refresh
        onTriggered: {
            myBodySectionPersonalizing.krige()
        }
    }
    Connections {
        target: myBodySectionPersonalizing
		/*
        onDeformed:
        {
            myModelValidator.text = context.getValidHistoryName("Model_Scaling")
            myModelValidator.open()
        }
		*/
    }

    ModelHistoryNameDialog {
        id: myModelValidator
        onAccepted: myBodySectionPersonalizing.setResultinHistory(text)
    }

    Component.onCompleted: {
        adjustWindowSizeToContent();
    }
}
