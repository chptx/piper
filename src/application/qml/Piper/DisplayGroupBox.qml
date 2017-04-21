import QtQuick 2.0
import QtQuick.Controls 1.4
import QtQuick.Layouts 1.0

GroupBox
{
    title: "Display"
    GridLayout
    {
        anchors.centerIn: parent
        columns: 7
        ModuleToolWindowButton
        {
            iconSource: "qrc:///icon/display-entity.png"
            tooltip: "Entity"
            toolWindow: displayEntityWindow
        }
        ModuleToolWindowButton
        {
            iconSource: "qrc:///icon/display-landmark.png"
            tooltip: "Landmark"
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
            iconSource: "qrc:///icon/display-namedmetadata.png"
            tooltip: "Named Metadata"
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
            iconSource: "qrc:///icon/display-frame.png"
            tooltip: "Frame"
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
            iconSource: "qrc:///icon/display-joint.png"
            tooltip: "Joint"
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
            iconSource: "qrc:///icon/display-contour.png"
            tooltip: "Contour"
            toolWindow: displayContourWindow
            visible : false
        }
        ModuleToolWindowButton
        {
            iconSource: "qrc:///icon/display-control-point.png"
            tooltip: "Control Points"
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
        /*
        ModuleToolWindowButton
        {
<<<<<<< HEAD
            visible: false
            Layout.row: 2
            Layout.column : 1
=======
>>>>>>> 85bb5f9d1dc10dd4cc1a949153d35579e7dab4cd
            iconSource: "qrc:///icon/display-target.png"
            tooltip: "Target"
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
        }*/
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

