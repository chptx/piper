import QtQuick 2.3
import QtQuick.Controls 1.4
import QtQuick.Layouts 1.2
import QtQuick.Dialogs 1.1

import Piper 1.0
import piper.MetaEditor 1.0
import VtkQuick 1.0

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
        anchors.fill: parent
        GroupBox
        {
            Layout.fillWidth: true
            title: "Editor"
            GridLayout
            {
                anchors.centerIn: parent
                ModuleToolWindowButton

                {
                    Layout.row: 0
                    Layout.column : 0
                    iconSource: "qrc:///module/metaEditor/icon/editor-entity.png"
                    tooltip: "Entity Editor"
                    toolWindow: editorEntityWindow
                }
                ModuleToolWindowButton
                {
                    Layout.row: 0
                    Layout.column : 1
                    iconSource: "qrc:///module/metaEditor/icon/editor-landmark.png"
                    tooltip: "Landmark Editor"
                    toolWindow: editorLandmarkWindow
                }
                ModuleToolWindowButton
                {
                    Layout.row: 0
                    Layout.column : 2
                    iconSource: "qrc:///module/metaEditor/icon/editor-genericmetadata.png"
                    tooltip: "GenericMetadata Editor"
                    toolWindow: editorGenericMetadataWindow
                }
                ModuleToolWindowButton
                {
                    Layout.row: 1
                    Layout.column : 0
                    iconSource: "qrc:///module/metaEditor/icon/editor-frame.png"
                    tooltip: "Frame Editor"
                    toolWindow: editorFrameWindow
                }
                ModuleToolWindowButton
                {
                    Layout.row: 1
                    Layout.column : 1

                    iconSource: "qrc:///module/metaEditor/icon/editor-contour.png"
                    tooltip: "Contour Editor"
                    toolWindow: editorContourWindow
                }
            }
        }
        DisplayGroupBox
        {
            Layout.fillWidth: true
        }
        ModuleToolWindowButton
        {
            Layout.fillWidth: true
            id: pickButton
            text:"\&Picking"
            toolWindow: pickingWindow
            shortcutChar: "P"
        }
        ModuleToolWindowButton
        {
            Layout.fillWidth: true
            text:"\&Compute Quality"
            toolWindow: qualityColorationWindow
            shortcutChar: "Q"
        }
        QualityColorationWindow
        {
            id: qualityColorationWindow
        }
        PickersOptionWindow
        {
            id: pickingWindow
        }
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
}
