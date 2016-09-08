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
    title: "Control Points"
    width : childrenRect.width + 20
    height : childrenRect.height + 20
    id: window

    property Kriging _kriging
    property int sizeWidth
    property alias tableHeight: controlpoints.tableHeight

    ColumnLayout
    {
        anchors.fill: parent
        anchors.margins : itemMargin
        Button {
            text: qsTr("Import Control Points")
            tooltip: qsTr("Import Control Points")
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
            onAddInTable: {
                _kriging.addControlPointsSource( comboItem)
                _kriging.setCurrentControlPointSource( comboItem)
                _kriging.updateDisplay()
            }
            onSetCurrentItem: {
                _kriging.setCurrentControlPointSource( tableItem)
                _kriging.setCurrentTargetPoints( qsTr(""))
                _kriging.updateDisplay()
            }
            onRemoveCurrentItem: {
                _kriging.removeControlPointsSource( tableItem)
                controlpoints.indexTable = -1
                _kriging.updateDisplay()
            }
            Connections
            {
                target: _kriging
                onCurrentControlPointsSourceChanged: {
//                    console.log("onCurrentControlPointsSourceChanged " + _kriging.controlPointsSource.get(_kriging.currentControlPoints))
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
    }
}


