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
            iconSource: "qrc:///module/metaEditor/icon/display-entity.png"
            tooltip: "Entity Display"
            toolWindow: displayEntityWindow
            onClicked: {
                if(checked)
                {
                    toolWindow.initialize();
                }
            }
        }
        ModuleToolWindowButton
        {
            Layout.row: 0
            Layout.column : 1
            iconSource: "qrc:///module/metaEditor/icon/display-landmark.png"
            tooltip: "Landmark Display"
            toolWindow: displayLandmarkWindow
            onClicked: {
                if(checked)
                {
                    contextMetaManager.setDisplayModeActive(4, true); // turn on landmark display
                    toolWindow.initialize();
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
            iconSource: "qrc:///module/metaEditor/icon/display-genericmetadata.png"
            tooltip: "GenericMetadata Display"
            toolWindow: displayGenericMetadataWindow
            onClicked: {
                if(checked)
                {
                    // display mode 5 is Full_mesh + landmarks...is that really what should be turned on/off when clicking this button?
            //         contextMetaManager.setDisplayModeActive(5, true); // turn on genericMetadata display
                }
                else
                {
                //       contextMetaManager.setDisplayModeActive(5, false); // turn off genericMetadata display
                }
            }
        }
        ModuleToolWindowButton
        {
            Layout.row: 1
            Layout.column : 0
            iconSource: "qrc:///module/metaEditor/icon/display-frame.png"
            tooltip: "Frame Display"
            toolWindow: displayFrameWindow
            onClicked: {
                if(checked)
                {
                    contextMetaManager.setDisplayModeActive(16, true); // turn on axes display
                }
                else
                {
                    contextMetaManager.setDisplayModeActive(16, false); // turn off axes display
                }
            }
        }
        ModuleToolWindowButton
        {
            Layout.row: 1
            Layout.column : 1
            iconSource: "qrc:///module/metaEditor/icon/display-contour.png"
            tooltip: "Contour Display"
            toolWindow: displayContourWindow
        }
        ModuleToolWindowButton
        {
            Layout.row: 2
            Layout.column : 0
            iconSource: "qrc:///module/metaEditor/icon/display-config.png"
            tooltip: "Display Configurations"
            toolWindow: displayConfigurationsWindow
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
    DisplayContourWindow
    {
        id: displayContourWindow
    }
    DisplayConfigurationsWindow
    {
        id: displayConfigurationsWindow
    }
}

