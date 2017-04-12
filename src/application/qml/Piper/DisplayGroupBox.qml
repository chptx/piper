import QtQuick 2.0
import QtQuick.Controls 1.4
import QtQuick.Layouts 1.0



GroupBox
{	
	id: displayGroupBox
	title: "Display"
	visible: true
	flat: true
	GridLayout
	{
		anchors.centerIn: parent
		columns: 4
		ModuleToolWindowButton
		{
			iconSource: "qrc:///icon/display-entity.png"
			tooltip: "Entity"
			toolWindow: displayEntityWindow
			Layout.row: 0
			Layout.column: 0
		}
		ModuleToolWindowButton
		{
			iconSource: "qrc:///icon/display-landmark.png"
			tooltip: "Landmark"
			toolWindow: displayLandmarkWindow
			Layout.row: 0
			Layout.column: 1
			onClicked: {
				if(checked)
				{
					contextMetaManager.setDisplayModeActive(4, true); // turn on landmark display
				}
				else
				{
					contextMetaManager.setDisplayModeActive(4, false); // turn off landmark display
				}
			}
		}
		ModuleToolWindowButton
		{
			iconSource: "qrc:///icon/display-namedmetadata.png"
			tooltip: "Named Metadata"
			toolWindow: displayGenericMetadataWindow
			Layout.row: 0
			Layout.column: 2
			onClicked: {
				if(checked)
				{
					contextMetaManager.setDisplayModeActive(8, true); // turn on genericMetadata display
				}
				else
				{
					contextMetaManager.setDisplayModeActive(8, false); // turn off genericMetadata display
				}
			}
		}
		ModuleToolWindowButton
		{
			iconSource: "qrc:///icon/display-frame.png"
			tooltip: "Frame"
			toolWindow: displayFrameWindow
			Layout.row: 0
			Layout.column: 3
			onClicked: {
				if(checked)
				{
					contextMetaManager.setDisplayModeActive(64, true); // turn on axes display
				}
				else
				{
					contextMetaManager.setDisplayModeActive(64, false); // turn off axes display
				}
			}
		}

		ModuleToolWindowButton
		{
			iconSource: "qrc:///icon/display-joint.png"
			tooltip: "Joint"
			toolWindow: displayJointWindow
			Layout.row: 1
			Layout.column: 0
			onClicked: {
				if(checked)
				{
					contextMetaManager.setDisplayModeActive(64, true); // turn on axes display
				}
				else
				{
					contextMetaManager.setDisplayModeActive(64, false); // turn off axes display
				}
			}
		}
		ModuleToolWindowButton
		{
			iconSource: "qrc:///icon/display-contour.png"
			tooltip: "Contour"
			toolWindow: displayContourWindow
			Layout.row: 1
			Layout.column: 1
		}
		ModuleToolWindowButton
		{
			iconSource: "qrc:///icon/display-control-point.png"
			tooltip: "Control Points"
			toolWindow: displayControlPointWindow
			Layout.row: 1
			Layout.column: 2
			onClicked: {
				if(checked)
				{
					contextMetaManager.setDisplayModeActive(32, true); // turn on point display
				}
				else
				{
					contextMetaManager.setDisplayModeActive(32, false); // turn off point display
				}
			}
		}
		ModuleToolWindowButton
		{
			iconSource: "qrc:///icon/display-target.png"
			tooltip: "Target"
			toolWindow: displayTargetWindow
			Layout.row: 1
			Layout.column: 3
			onClicked: {
				if(checked)
				{
					contextMetaManager.setDisplayModeActive(32, true); // turn on point display
				}
				else
				{
					contextMetaManager.setDisplayModeActive(32, false); // turn off point display
				}
			}
		}
//        ModuleToolWindowButton
//        {
//            Layout.row: 2
//            Layout.column : 2
//            iconSource: "qrc:///icon/display-config.png"
//            tooltip: "Display Configurations"
//            toolWindow: displayConfigurationsWindow
//            onClicked: {
//                if(checked)
//                {
//                    contextMetaManager.setDisplayModeActive(4, true); // turn on landmark display
//                }
//                else
//                {
//                    contextMetaManager.setDisplayModeActive(4, false); // turn off landmark display
//                }
//            }
//        }
	} 

	//DISPLAY OPTIONS
	DisplayEntityWindow
	{
		id: displayEntityWindow
	}
	DisplayLandmarkWindow
	{
		id: displayLandmarkWindow
	}
	DisplayGenericMetadataWindow
	{
		id: displayGenericMetadataWindow
	}
	DisplayFrameWindow
	{
		id: displayFrameWindow
	}
	DisplayJointWindow
	{
		id: displayJointWindow
	}
	DisplayContourWindow
	{
		id: displayContourWindow
	}
	DisplayControlPointWindow
	{
		id: displayControlPointWindow
	}
	DisplayTargetWindow
	{
		id: displayTargetWindow
	}
	DisplayConfigurationsWindow
	{
		id: displayConfigurationsWindow
	}
}


