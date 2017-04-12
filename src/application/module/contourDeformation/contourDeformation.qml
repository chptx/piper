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
    ContourDeformation
    {
        id: myContourDeformation
    }
    Component.onCompleted:
    {
        visible = true;
    }
    content: DefaultVtkViewer { }
    toolbar:ColumnLayout
    {
		anchors.fill: parent
		ColumnLayout
		{
			anchors.top: parent.top
			ModuleToolWindowButton
			{
				text:"\&	Positioning"
				toolWindow: repositioningWindow
				shortcutChar: "Q"
			}
			ModuleToolWindowButton
			{
				text:"\&Edit ContourCL"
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
		}
		ColumnLayout
		{      
			anchors.bottom: parent.bottom
			anchors.bottomMargin: 10
			DetachableVtkViewerCommonTools
			{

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
}
