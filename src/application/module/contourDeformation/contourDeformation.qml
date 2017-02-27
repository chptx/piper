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
        ModuleToolWindowButton
        {
            text:"\&Positioning"
            toolWindow: repositioningWindow
            shortcutChar: "Q"
        }
        ModuleToolWindowButton
        {
            text:"\& Edit ContourCL "
            //enabled : false
            toolWindow: contourCLWindow
            shortcutChar: "C"
        }
        ModuleToolWindowButton
        {
            text:"\&Personalize"
            toolWindow: personalizationWindow
            shortcutChar: "P"
        }
        ModuleToolWindowButton
        {
            text:"\&Help"
            toolWindow: contourDeformationHelpWindow
            shortcutChar: "H"
        }        
        VtkViewerCommonTools
        {
            anchors.bottom: parent.bottom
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
        ContourDeformationHelp{
            id:contourDeformationHelpWindow
        }
    }
}
