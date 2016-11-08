import QtQuick 2.0
import QtQuick.Layouts 1.0
import Qt.labs.settings 1.0
import QtQuick.Controls 1.2

import Piper 1.0

GroupBox
{
    title: "Viewer Tools"
    Layout.fillWidth: true
    property PickersOptionWindow pickers

    ColumnLayout 
    {
        anchors.fill: parent

        DisplayGroupBox
        {
            Layout.fillWidth: true
        } 
        ModuleToolWindowButton
        {
            Layout.fillWidth: true
            id: pickButton
            text:"\&Picking"
            toolWindow: pickingWindow
            shortcutChar: "P"
        }
        ModuleToolWindowButton
        {
            Layout.fillWidth: true
            id: blankButton
            text:"\&Blank elements"
            toolWindow: blankingWindow
            shortcutChar: "B"
        }
        ModuleToolWindowButton 
        {
            Layout.fillWidth: true
            text:"Compute \&Quality"
            toolWindow: qualityColorationWindow
            shortcutChar: "Q"
        }
        DispSettingsGroupBox
        {
            Layout.fillWidth : true
        }
    }
    
    QualityColorationWindow 
    {
        id: qualityColorationWindow
    }
    PickersOptionWindow
    {
        id: pickingWindow
    }
    BlankingOptionWindow
    {
        id: blankingWindow
    }

    Component.onCompleted:
    {
        pickers = pickingWindow
    }
}
