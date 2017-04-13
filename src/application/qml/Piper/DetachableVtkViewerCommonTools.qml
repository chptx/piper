import QtQuick 2.0
import QtQuick.Layouts 1.0
import Qt.labs.settings 1.0
import QtQuick.Controls 1.2

import Piper 1.0

ColumnLayout{
	Layout.fillWidth: true
	VtkViewerCommonTools
	{
		id: vtkViewerCommonTools
	}

	ModuleToolWindowButton 
	{
		id: detachUserToolsButton
		Layout.fillWidth: false
		height: 20
		width: 20
		anchors.right: vtkViewerCommonTools.right
		anchors.top: vtkViewerCommonTools.top
		anchors.topMargin: -3
		anchors.rightMargin: 1
		iconSource: "qrc:///icon/pinIcon_atached.png"
		toolWindow: vtkViewerCommonToolsWindow
		tooltip: qsTr("Detach the viewer options from the right panel")
		onClicked:
		{
			if(checked)
			{
				vtkViewerCommonTools.visible = false
				iconSource= "qrc:///icon/pinIcon_detached.png"
				tooltip= qsTr("Atach the viewer options from the right panel")
			}
			else
			{
				vtkViewerCommonTools.visible = true
				iconSource= "qrc:///icon/pinIcon_atached.png"
				tooltip= qsTr("Detach the viewer options from the right panel")
			}
		}
	}
	VtkViewerCommonToolsWindow
	{
		id: vtkViewerCommonToolsWindow
		onClosing:
		{
			if(close.accepted=== true)
			{
				vtkViewerCommonTools.visible = true
				detachUserToolsButton.iconSource= "qrc:///icon/pinIcon_atached.png"
				detachUserToolsButton.tooltip= qsTr("Detach the viewer options from the right panel")
			}
		}
	}
}