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
import "../check"
import Piper 1.0

Item
{
    objectName: "MetaEditorModuleRoot"
    id: root
    anchors.fill: parent
    MetaEditor
    {
        id: myMetaEditor
    }
    SplitView
    {
        anchors.fill: parent
        orientation: Qt.Horizontal
        layer.enabled: true

        SplitView
        {
            id: splitViewDisplayTools
            Layout.minimumWidth: 400
            Layout.fillWidth: true
            Layout.fillHeight: true
            orientation: Qt.Vertical
            Item
            {
                RadialGradient
                {
                    anchors.fill: parent
                    gradient: Gradient
                    {
                        GradientStop { position: 0.0; color: "#2980b9" }
                        GradientStop { position: 0.5; color: "#2c3e50" }
                    }
                    verticalRadius: horizontalRadius
                }
                VtkRenderWindow
                {
                    id: metaEditorRenderWindow
                    objectName : "metadataEditorRenderWindow"
                    anchors.fill : parent
                    Component.onCompleted :
                    {
                        contextVtkDisplay.frameBuffer = metaEditorRenderWindow
                        context.loadDataIntoDisplay(true, true, true, true); // in case it were not loaded yet (if it was, context will check it and won't do it again)
                    }
                }
            }
        }
        Rectangle
        {
            clip: true
            color: "lightgray"
            Layout.minimumWidth: 60
            Layout.fillHeight: true
            ColumnLayout
            {
                width: parent.width
                PickersGroupBox
                {
                    Layout.fillWidth: true
                }            
                DisplayGroupBox
                {
                    Layout.fillWidth: true
                }
                CollapsibleGroupBox
                {
                    Layout.fillWidth: true
                    title: "Editor"
                    ColumnLayout
                    {
                        anchors.centerIn: parent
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
            }
        }
    }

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

    QualityColorationWindow
    {
        id: qualityColorationWindow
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
