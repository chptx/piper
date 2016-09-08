import Qt.labs.settings 1.0
import QtQuick.Dialogs 1.1
import QtQuick 2.3
import QtQuick.Window 2.2
import QtQuick.Controls 1.4
import QtQuick.Layouts 1.2
import Piper 1.0
import piper.Kriging 1.0

ModuleToolWindow
{
    title: "Target Points"
    width : childrenRect.width + 20
    height : childrenRect.height + 20
    id: window

    property Kriging _kriging
    property int sizeWidth
    property alias tableHeight: targetpoints.tableHeight

    ColumnLayout
    {
        anchors.fill: parent
        anchors.margins : itemMargin
        Button {
            text: qsTr("Import Target Points")
            tooltip: qsTr("Import Target Points")
            Layout.fillWidth : true
            width: sizeWidth
            action: importTargetPointsAction
        }

        ComboTableTargetComponent {
            id: targetpoints
            tableHeight: tableHeight
            totalWidth: sizeWidth
            Layout.fillWidth : true
            internalComboList: _kriging.availableTargetPoints
            internalTableModel: _kriging.targetPoints
            internalComboSourceListModel: _kriging.currentListSourcePoints
            onAddInTable: {
                _kriging.addTargetPoints( comboItem)
                _kriging.setCurrentTargetPoints( comboItem)
                _kriging.updateDisplay()
            }
            onSetCurrentItem: {
                _kriging.setCurrentTargetPoints( tableItem)
                _kriging.setCurrentControlPointSource( qsTr(""))
                _kriging.updateDisplay()
            }
            onRemoveCurrentItem: {
                _kriging.removeTargetPoints( tableItem)
                targetpoints.indexTable = -1
                _kriging.updateDisplay()
            }
            onSetAsso: {
                _kriging.setAssoSourceTarget(tableItem, sourceComboItem)
                _kriging.updateDisplay()
            }
            onRemoveAsso: {
                _kriging.updateDisplay()
                _kriging.removeAssoSourceTarget(tableItem)
            }
            Connections
            {
                target: _kriging
                onCurrentTargetPointsChanged: {
//                    console.log("onCurrentTargetPointsChanged " + _kriging.targetPoints.get(_kriging.currentTargetPoints))
                    targetpoints.indexTable = _kriging.targetPoints.get(_kriging.currentTargetPoints)
                }
            }
        }
    }

    ImportTargetPointsDialog {
        id: importTargetPointsDialog
        onAccepted: {
            _kriging.loadTargetPoint(importTargetPointsDialog.selectedFilePath, importTargetPointsDialog.name)
        }
    }


    Action{
        id: importTargetPointsAction
        text: qsTr("Import Target Points")
        onTriggered : importTargetPointsDialog.open()
    }

    Component.onCompleted: {
        adjustWindowSizeToContent(20, 20)
        importTargetPointsDialog._kriging = _kriging
    }
}


