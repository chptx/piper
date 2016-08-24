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
                    Layout.row : 0
                    Layout.column: 0
                    iconSource: "qrc:///module/metaEditor/icon/editor-entity.png"
                    tooltip: "Entity Editor"
                    toolWindow: editorEntityWindow
                }
                ModuleToolWindowButton
                {
                    Layout.row : 0
                    Layout.column: 1
                    iconSource: "qrc:///module/metaEditor/icon/editor-landmark.png"
                    tooltip: "Landmark Editor"
                    toolWindow: editorLandmarkWindow
                }
                ModuleToolWindowButton
                {
                    Layout.row : 1
                    Layout.column : 0
                    iconSource: "qrc:///module/metaEditor/icon/editor-genericmetadata.png"
                    tooltip: "GenericMetadata Editor"
                    toolWindow: editorGenericMetadataWindow
                }
                ModuleToolWindowButton
                {
                    Layout.row : 1
                    Layout.column : 1
                    iconSource: "qrc:///module/metaEditor/icon/editor-frame.png"
                    tooltip: "Frame Editor"
                    toolWindow: editorFrameWindow
                }
                ModuleToolWindowButton
                {
                    Layout.row : 2
                    Layout.column : 0
                    iconSource: "qrc:///module/metaEditor/icon/editor-contour.png"
                    tooltip: "Contour Editor"
                    toolWindow: editorContourWindow
                }
                /*
                Button
                {
                    id: exportSelection
                    text: "\&Export selection"
                    onClicked:
                    {
                        if(context.isSomethingSelected()== true)
                        {
                           select3DEditSoft.open();
                        }
                    }
                }
                TextField 
                {
                    id: selectedProgram
                    Layout.fillWidth: true
                    placeholderText: qsTr("Select 3D editor program")
                    readOnly: true
                }
                */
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
        Item{
            Layout.fillHeight: true
        }
    }
    /*
    FileDialog 
    {
        id: select3DEditSoft
        title: qsTr("Select a FEM editor software...")
        nameFilters: ["exe (*.exe)"]
        onAccepted: 
        {
            selectedProgram.text = select3DEditSoft.fileUrl
        }
    }

    MessageDialog 
    {
        id: msgExportError
        title: "Export error"
        text: "No element selected"
        onAccepted: visible = false
    }
    MessageDialog 
    {
        id: msgExportSuccess
        title: "Export selection to ..."
        text: "Choose a program in the list :"
        onAccepted: visible = false
    }
    */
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
