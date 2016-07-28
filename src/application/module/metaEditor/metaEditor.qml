import QtQuick 2.0
import QtQuick.Controls 1.2
import QtQuick.Layouts 1.0

import piper.MetaEditor 1.0
import piper.MetaViewManager 1.0
import Piper 1.0

ModuleLayout
{
    objectName: "MetaEditorModuleRoot"
    id: root
    anchors.fill: parent
    MetaEditor
    {
        id: myMetaEditor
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
        GroupBox
        {
            Layout.fillWidth: true
            title: "Editor"
            ColumnLayout
            {
                RowLayout
                {
                    ModuleToolWindowButton
                    {
                        iconSource: "qrc:///module/metaEditor/icon/editor-entity.png"
                        tooltip: "Entity Editor"
                        toolWindow: editorEntityWindow
                    }
                    ModuleToolWindowButton
                    {
                        iconSource: "qrc:///module/metaEditor/icon/editor-landmark.png"
                        tooltip: "Landmark Editor"
                        toolWindow: editorLandmarkWindow
                    }
                }
                RowLayout
                {
                    ModuleToolWindowButton
                    {
                        iconSource: "qrc:///module/metaEditor/icon/editor-genericmetadata.png"
                        tooltip: "GenericMetadata Editor"
                        toolWindow: editorGenericMetadataWindow
                    }
                    ModuleToolWindowButton
                    {
                        iconSource: "qrc:///module/metaEditor/icon/editor-frame.png"
                        tooltip: "Frame Editor"
                        toolWindow: editorFrameWindow
                    }
                }
                RowLayout
                {
                    ModuleToolWindowButton
                    {
                        iconSource: "qrc:///module/metaEditor/icon/editor-contour.png"
                        tooltip: "Contour Editor"
                        toolWindow: editorContourWindow
                    }
                }
            }
        }
        ModuleToolWindowButton
        {
            text:"\&Compute Quality"
            toolWindow: qualityColorationWindow
            shortcutChar: "Q"
        }
    }

    QualityColorationWindow
    {
        id: qualityColorationWindow
    }
    PickersOptionWindow
    {
        id: pickingWindow
    }
    //EDITOR OPTIONS

    EditorEntityWindow
    {
        id: editorEntityWindow
    }
    EditorLandmarkWindow
    {
        id: editorLandmarkWindow
    }
    EditorGenericMetadataWindow
    {
        id: editorGenericMetadataWindow
    }
    EditorFrameWindow
    {
        id: editorFrameWindow
    }
    EditorContourWindow
    {
        id: editorContourWindow
    }
}
