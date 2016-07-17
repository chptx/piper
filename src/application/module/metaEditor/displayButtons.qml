import QtQuick 2.0
import QtQuick.Controls 1.2
import QtQuick.Layouts 1.0
import Qt.labs.settings 1.0
import QtQuick.Dialogs 1.1
import QtQuick.Controls.Styles 1.2
import QtGraphicalEffects 1.0

import SofaBasics 1.0
import SofaWidgets 1.0

import piper.MetaEditor 1.0
import VtkQuick 1.0
import piper.VtkDisplay 1.0
import piper.MetaViewManager 1.0
import Piper 1.0

ColumnLayout
{
    id:columnlayout
    property Item renderWindow: parent.renderWindow
    anchors.centerIn: parent
    RowLayout
    {
        ModuleToolWindowButton
        {
            iconSource: "qrc:///module/metaEditor/icon/display-entity.png"
            tooltip: "Entity Display"
            toolWindow: displayEntityWindow
        }
        ModuleToolWindowButton
        {
            iconSource: "qrc:///module/metaEditor/icon/display-landmark.png"
            tooltip: "Landmark Display"
            toolWindow: displayLandmarkWindow
            onClicked: {
                if(checked == true)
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
    RowLayout
    {
        ModuleToolWindowButton
        {
            iconSource: "qrc:///module/metaEditor/icon/display-genericmetadata.png"
            tooltip: "GenericMetadata Display"
            toolWindow: displayGenericMetadataWindow
            onClicked: {
                if(checked == true)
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
            iconSource: "qrc:///module/metaEditor/icon/display-frame.png"
            tooltip: "Frame Display"
            toolWindow: displayFrameWindow
            onClicked: {
                if(checked == true)
                {
                    contextMetaManager.setDisplayModeActive(16, true); // turn on axes display
                }
                else
                {
                    contextMetaManager.setDisplayModeActive(16, false); // turn off axes display
                }
            }
        }
    }
    RowLayout
    {
        ModuleToolWindowButton
        {
            iconSource: "qrc:///module/metaEditor/icon/display-contour.png"
            tooltip: "Contour Display"
            toolWindow: displayContourWindow
        }
        ModuleToolWindowButton
        {
            iconSource: "qrc:///module/metaEditor/icon/display-config.png"
            tooltip: "Display Targets"
            toolWindow: displayTargetWindow
        }
    }
    RowLayout
    {
        ModuleToolWindowButton
        {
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
    DisplayTargetWindow
    {
        id: displayTargetWindow
    }
    DisplayConfigurationsWindow{
        id: displayConfigurationsWindow
        renderWindow: columnlayout.renderWindow
    }
}
