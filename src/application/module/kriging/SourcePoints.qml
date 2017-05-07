import Qt.labs.settings 1.0
import QtQuick.Dialogs 1.1
import QtQuick 2.3
import QtQuick.Window 2.2
import QtQuick.Controls 1.4
import QtQuick.Layouts 1.2

import Qt.labs.folderlistmodel 2.1

import Piper 1.0
import piper.Kriging 1.0

ModuleToolWindow
{
    title: "Source Points"
    width : childrenRect.width + 20
    height : childrenRect.height + 20
    id: window

    property KrigingModule _kriging
    property int sizeWidth
    property alias tableHeight: controlpoints.tableHeight

    property var rootPath: ""


    ColumnLayout
    {
        anchors.fill: parent
        anchors.margins : itemMargin
        Button {
            text: qsTr("Import Source Points")
            tooltip: qsTr("Select and import source control points file")
            Layout.fillWidth : true
            width: sizeWidth
            action: importControlPointsAction
        }

        ComboTableComponent {
            id: controlpoints
            tableHeight: tableHeight
            totalWidth: sizeWidth
            Layout.fillWidth : true
            internalComboList: _kriging.availableControlPoints
            internalTableModel: _kriging.controlPointsSource
            onAddInTable: _kriging.addControlPointsSource( comboItem)
            onSetCurrentItem: _kriging.setCurrentControlPointSource( tableItem)
            onRemoveCurrentItem: _kriging.removeControlPointsSource( tableItem)
            Connections
            {
                target: _kriging
                onCurrentControlPointsSourceChanged: {
                    controlpoints.indexTable = _kriging.controlPointsSource.get(_kriging.currentControlPoints)
                }
            }
        }

    }

    ImportControlPointsDialog {
        id: importControlPointsDialog
        onAccepted: {
            _kriging.loadCtrlPtSrc(importControlPointsDialog.selectedFilePath, importControlPointsDialog.name)
        }
    }


    Action{
        id: importControlPointsAction
        text: qsTr("Import Control Points")
        onTriggered : importControlPointsDialog.open()
    }

    Component.onCompleted: {
        adjustWindowSizeToContent(20, 20)
        importControlPointsDialog._kriging = _kriging

        rootPath = "file:/"+context.applicationDirPath
    }
}


