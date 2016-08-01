import QtQuick 2.0
import QtQuick.Controls 1.2
import QtQuick.Layouts 1.0

import SofaBasics 1.0
import SofaWidgets 1.0

import piper.ContourDeformation 1.0
import VtkQuick 1.0
import piper.MetaViewManager 1.0
import "../check"
import Piper 1.0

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
    content: defaultViewerContent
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
            text:"\&Personalize"
            toolWindow: personalizationWindow
            shortcutChar: "Q"
        }
        RepositioningWindow
        {
            id: repositioningWindow
        }
        PersonalizationWindow
        {
            id: personalizationWindow
        }
        PickersOptionWindow
        {
            id: pickingWindow
        }
    }
}
