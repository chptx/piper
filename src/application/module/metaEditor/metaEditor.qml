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
    content: DefaultVtkViewer { }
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
        ModuleToolWindowButton
        {
            id: blankButton
            text:"\&Blank elements"
            toolWindow: blankingWindow
            shortcutChar: "B"
        }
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
                    iconSource: "qrc:///icon/editor-entity.png"
                    tooltip: "Entity Editor"
                    toolWindow: editorEntityWindow
                }
                ModuleToolWindowButton
                {
                    Layout.row: 0
                    Layout.column : 1
                    iconSource: "qrc:///icon/editor-landmark.png"
                    tooltip: "Landmark Editor"
                    toolWindow: editorLandmarkWindow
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
                    iconSource: "qrc:///icon/editor-genericmetadata.png"
                    tooltip: "GenericMetadata Editor"
                    toolWindow: editorGenericMetadataWindow
                }
                ModuleToolWindowButton
                {
                    Layout.row: 1
                    Layout.column : 0
                    iconSource: "qrc:///icon/editor-joint.png"
                    tooltip: "Joint Editor"
                    toolWindow: editorJointWindow
                    onClicked: {
                        if(checked)
                        {
                            contextMetaManager.setDisplayModeActive(16, true); // turn on axes display
                        }
                        else
                        {
                            contextMetaManager.setDisplayModeActive(16, false); // turn off axes display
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
                ModuleToolWindowButton
                {
                    visible:false
                    Layout.row: 1
                    Layout.column : 1
                    iconSource: "qrc:///icon/editor-frame.png"
                    tooltip: "Frame Editor"
                    toolWindow: editorFrameWindow
                }

            }
        }
        ModuleToolWindowButton
        {
            text: "Complete ContourCL"
            tooltip: "Define the required ContourCl elements"
            toolWindow: completeContourCLWindow
        }
        ModuleToolWindowButton
        {
            text:"\&Compute Quality"
            toolWindow: qualityColorationWindow
            shortcutChar: "Q"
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
        CompleteContourCLWindow{
            id:completeContourCLWindow
        }
        QualityColorationWindow
        {
            id: qualityColorationWindow
        }
        PickersOptionWindow
        {
            id: pickingWindow
        }
        BlankingOptionWindow
        {
            id: blankingWindow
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
        EditorJointWindow
        {
            id: editorJointWindow
        }
        EditorContourWindow
        {
            id: editorContourWindow
        }
        GroupBox{
            Layout.fillWidth: true
            title: "Load/Save Metadata"

            ColumnLayout {
                id: buttonsColumn
                width:childrenRect.width
                Action {
                    id: openMetadataAction
                    text: qsTr("Open Metadata file")
                    tooltip: qsTr("Open Metadata file")
                    iconSource: "qrc:///icon/document-open.png"
                    onTriggered: openMetadataDialog.open()
                }
                ToolButton { action: openMetadataAction }
                FileDialog {
                    id: openMetadataDialog
                    title: qsTr("Open Metadata File...")
                    nameFilters: ["Metadata files (*.xml)"]
                    onAccepted: {
                        myMetaEditor.openMetadata(openMetadataDialog.fileUrl);
                    }
                }
                Action {
                    id: saveMetadataAction
                    text: qsTr("Save Metadata as")
                    iconSource: "qrc:///icon/document-save.png"
                    onTriggered: saveAsDialog.open()
                }
                ToolButton { action: saveMetadataAction }
                FileDialog {
                    id: saveAsDialog
                    title: qsTr("Save Metadata as...")
                    selectExisting: false
                    nameFilters: ["Metadata files (*.xml)"]
                    onAccepted: {
                         myMetaEditor.saveMetadata(saveAsDialog.fileUrl)
                    }
                }
            }

        }
        DispSettingsGroupBox
        {
            anchors.bottom: parent.bottom
            anchors.margins : itemMargin
            Layout.fillWidth : true
        }
        Item {Layout.fillHeight: true}
    }
}
