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
    content: DefaultVtkViewer { }
    toolbar:
    ColumnLayout
    {
        anchors.fill: parent
        ColumnLayout
        {
            anchors.top: parent.top
            id: moduleSpecificControls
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
                text:"\& Edit ContourCL "
                //enabled : false
                toolWindow: contourCLWindow
                shortcutChar: "C"
            }
            GroupBox{
                Layout.fillWidth: true
                title: "Load/Save Metadata"

                ColumnLayout{
                    anchors.fill: parent
                    RowLayout{
                        CheckBox
                        {
                            id: checkboxExportAllMetadata
                            checked: false
                            text: "Export All Metadata"
                            onCheckedChanged:
                            {
                                if (checked)
                                {
                                    myMetaEditor.setExportAllMetadata(true);
                                }else{
                                    myMetaEditor.setExportAllMetadata(false);
                                }
                            }
                        }
                    }

                    RowLayout {
                        id: buttonsColumn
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
                                 myMetaEditor.saveMetadataBusyIndicator(saveAsDialog.fileUrl)
                            }
                        }
                        Action {
                            id: openMetadataAction
                            text: qsTr("Open Metadata file")
                            tooltip: qsTr("Open Metadata file")
                            iconSource: "qrc:///icon/document-open.png"
                            onTriggered: openMetadataDialog.open()
                        }
                    }
                }
            }
        }
        ColumnLayout
        {            
            id: generalControls
            anchors.bottom: parent.bottom
            VtkViewerCommonTools
            {
            }
        }
    }    
    CompleteContourCLWindow{
        id:completeContourCLWindow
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
    ContourCLWindow{
        id:contourCLWindow
    }
}
