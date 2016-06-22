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
import piper.MetaDisplay 1.0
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
        Component.onCompleted :
        {
            myMetaEditor.displayModel();
        }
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
                        vtkDisplay.frameBuffer = Qt.binding(function(){ return metaEditorRenderWindow })
                        vtkDisplay.initialize()
                        metaDisplay.test()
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
                CollapsibleGroupBox
                {
                    Layout.fillWidth: true
                    title: "Pickers"
                    ColumnLayout
                    {
                        anchors.centerIn: parent
                        RowLayout
                        {
                            id: pickerButtons
                            Button
                            {
                                iconSource: "qrc:///module/metaEditor/icon/picker-entity.png"
                                tooltip: "Entity Picker"
                                checkable: true
                                onClicked:
                                {
                                    if (checked)
                                    {
                                        uncheckPickerButtons();
                                        checked = true;
                                        myMetaEditor.SetPickingType(3)
                                    }
                                    else myMetaEditor.SetPickingType(-1)
                                }
                            }
                            Button
                            {
                                tooltip: "Node Picker"
                                checkable: true
                                iconSource: "qrc:///module/metaEditor/icon/picker-node.png"
                                onClicked:
                                {
                                    if (checked)
                                    {
                                        uncheckPickerButtons();
                                        checked = true;
                                        myMetaEditor.SetPickingType(0);
                                    }
                                    else myMetaEditor.SetPickingType(-1);
                                }
                            }
                        }
                        RowLayout
                        {
                            Button
                            {
                                tooltip: "Rubberband Element Picker"
                                checkable: true
                                iconSource: "qrc:///module/metaEditor/icon/rubberband-element.png"
                                onClicked:
                                {
                                    if (checked)
                                    {
                                        uncheckPickerButtons();
                                        checked = true;
                                        myMetaEditor.SetPickingType(5);
                                    }
                                    else myMetaEditor.SetPickingType(-1);
                                }
                            }
                            Button
                            {
                                tooltip: "Element Picker"
                                checkable: true
                                iconSource: "qrc:///module/metaEditor/icon/picker-element.png"
                                onClicked:
                                {
                                    if (checked)
                                    {
                                        uncheckPickerButtons();
                                        checked = true;
                                        myMetaEditor.SetPickingType(2);
                                    }
                                    else myMetaEditor.SetPickingType(-1);
                                }
                            }
                        }
                        RowLayout
                        {
                            Button
                            {
                                iconSource: "qrc:///module/metaEditor/icon/picker-landmark.png"
                                tooltip : "Landmark picker"
                                checkable : true
                                onClicked :
                                {
                                    if (checked)
                                    {
                                        uncheckPickerButtons();
                                        checked = true;
                                        myMetaEditor.SetPickingType(7)
                                    }
                                    else myMetaEditor.SetPickingType(-1)
                                }
                            }
                        }
                    }
                }
                CollapsibleGroupBox
                {
                    Layout.fillWidth: true
                    title: "Display"
                    ColumnLayout
                    {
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
                                        metaDisplay.setDisplayModeActive(4, true); // turn on landmark display
                                    }
                                    else
                                    {
                                        metaDisplay.setDisplayModeActive(4, false); // turn off landmark display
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
                                        metaDisplay.setDisplayModeActive(5, true); // turn on genericMetadata display
                                    }
                                    else
                                    {
                                        metaDisplay.setDisplayModeActive(5, false); // turn off genericMetadata display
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
                                        metaDisplay.setDisplayModeActive(16, true); // turn on axes display
                                    }
                                    else
                                    {
                                        metaDisplay.setDisplayModeActive(16, false); // turn off axes display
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
                        }
                    }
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
                }
            }
        }
        // uncheck all the buttons in the pickerButtons panel
        function uncheckPickerButtons()
        {
            for (var i = 0; i < pickerButtons.children.length; i++)
            {
                pickerButtons.children[i].checked = false;
            }
        }

        QualityColorationWindow
        {
            id: qualityColorationWindow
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
