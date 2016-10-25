import QtQuick 2.3
import QtQuick.Controls 1.4
import QtQuick.Layouts 1.2
import QtQuick.Dialogs 1.1

import Piper 1.0
import piper.ContourDeformation 1.0
import VtkQuick 1.0

ModuleLayout
{
    objectName: "ContourDeformationModuleRoot"
    id: root
    anchors.fill: parent
    ContourDeformation
    {
        id: myContourDeformation
    }
    Component.onCompleted:
    {
        visible = true;
    }
    content: DefaultVtkViewer { }
    toolbar:
    ColumnLayout
    {
        DisplayGroupBox
        {
            Layout.fillWidth: true
        }
        ModuleToolWindowButton
        {
            id: pickButton
            text:"\&Picking"
            toolWindow: pickingWindow
            shortcutChar: "P"
        }
        ModuleToolWindowButton
        {
            text:"\&Repos"
            toolWindow: repositioningWindow
            shortcutChar: "Q"
        }
        ModuleToolWindowButton
        {
            text:"\& Edit ContourCL "
            toolWindow: contourCLWindow
            shortcutChar: "C"
        }
        ModuleToolWindowButton
        {
            text:"\&Personalize"
            toolWindow: personalizationWindow
            shortcutChar: "Q"
        }


        PickersOptionWindow
        {
            id: pickingWindow
        }
        RepositioningWindow
        {
            id: repositioningWindow
        }
        PersonalizationWindow
        {
            id: personalizationWindow
        }
        ContourCLWindow{
            id:contourCLWindow
        }
        DispSettingsGroupBox
        {
            anchors.bottom: parent.bottom
            anchors.margins : itemMargin
            Layout.fillWidth : true
        }
    }
}
