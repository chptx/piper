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
    //Component.onCompleted: setCurrentWindowSizeFixed()
    id: window

    property Kriging _kriging
    property int sizeWidth
    property alias tableHeight: controlpoints.tableHeight
//    property bool active: activeFocusItem==null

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
            }
            onSetCurrentItem: _kriging.setCurrentControlPointSource( tableItem)
            onRemoveCurrentItem: _kriging.removeControlPointsSource( tableItem)
            Connections
            {
                target: _kriging
                onCurrentControlPointsSourceChanged: controlpoints.indexTable = _kriging.controlPointsSource.get(_kriging.currentControlPoints)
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

//    onActiveFocusItemChanged: {
//        // make inactive window transluscent
//        if (activeFocusItem==null)
//            _kriging.setCurrentControlPointSource( "")
//    }

}


