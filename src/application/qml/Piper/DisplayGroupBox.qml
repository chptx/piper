import QtQuick 2.0
import QtQuick.Controls 1.4
import QtQuick.Layouts 1.0

GroupBox
{
    title: "Display"
    GridLayout
    {
        anchors.centerIn: parent
        ModuleToolWindowButton
        {
            Layout.row: 0
            Layout.column : 0
            iconSource: "qrc:///icon/display-entity.png"
            tooltip: "Entity Display"
            toolWindow: displayEntityWindow
        }
        ModuleToolWindowButton
        {
            Layout.row: 0
            Layout.column : 1
            iconSource: "qrc:///icon/display-landmark.png"
            tooltip: "Landmark Display"
            toolWindow: displayLandmarkWindow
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
            Layout.row: 0
            Layout.column : 2
            iconSource: "qrc:///icon/display-genericmetadata.png"
            tooltip: "GenericMetadata Display"
            toolWindow: displayGenericMetadataWindow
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
            Layout.row: 1
            Layout.column : 0
            iconSource: "qrc:///icon/display-frame.png"
            tooltip: "Frame Display"
            toolWindow: displayFrameWindow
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
            Layout.row: 1
            Layout.column : 1
            iconSource: "qrc:///icon/display-joint.png"
            tooltip: "Joint Display"
            toolWindow: displayJointWindow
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
            Layout.row: 1
            Layout.column : 2
            iconSource: "qrc:///icon/display-contour.png"
            tooltip: "Contour Display"
            toolWindow: displayContourWindow
        }
        ModuleToolWindowButton
        {
            Layout.row: 2
            Layout.column : 0
            iconSource: "qrc:///icon/display-control-point.png"
            tooltip: "Control Point Display"
            toolWindow: displayControlPointWindow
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
            Layout.row: 2
            Layout.column : 1
            iconSource: "qrc:///icon/display-target.png"
            tooltip: "Target Display"
            toolWindow: displayTargetWindow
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
            Layout.row: 2
            Layout.column : 2
            iconSource: "qrc:///icon/display-config.png"
            tooltip: "Display Configurations"
            toolWindow: displayConfigurationsWindow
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

