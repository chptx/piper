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
                id:metaEditorWindow
                property color gradcolor1 : "#2980b9"
                property color gradcolor2 : "#2c3e50"
                RadialGradient
                {
                    anchors.fill: parent
                    gradient: Gradient
                    {
                        GradientStop { position: 0.0; color: metaEditorWindow.gradcolor1 }
                        GradientStop { position: 0.5; color: metaEditorWindow.gradcolor2 }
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
                property Item rednerWindow: metaEditorWindow
                Layout.fillWidth: true
                title: "Display"
                Loader {
                    id: myLoader
                    source:"displayButtons.qml";
                }
                Connections {
                        target: myLoader.item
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
                    RowLayout{
                        Action
                        {
                            id: openMetadataAction
                            text: qsTr("Open Metadata file")
                            tooltip: qsTr("Open Metadata file")
                            iconSource: "qrc:///icon/document-open.png"
                            onTriggered: openMetadataDialog.open()
                        }
                        ToolButton
                        {
                            action: openMetadataAction
                        }
                        FileDialog
                        {
                            id: openMetadataDialog
                            title: qsTr("Open Metadata File...")
                            nameFilters: ["Metadata files (*.xml)"]
                            onAccepted:
                            {
                                myMetaEditor.openMetadata("test.xml");
                            }
                        }
                        Action
                        {
                            id: saveConotourAction
                            text: qsTr("Save Metadata as")
                            iconSource: "qrc:///icon/document-save.png"
                            onTriggered: saveAsDialog.open()
                        }
                        ToolButton
                        {
                            action: saveConotourAction
                        }
                        FileDialog
                        {
                            id: saveAsDialog
                            title: qsTr("Save Metadata as...")
                            selectExisting: false
                            nameFilters: ["Metadata files (*.xml)"]
                            onAccepted:
                            {
                                myMetaEditor.saveMetadata("test.xml")
                            }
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
            ModuleToolWindowButton
            {
                text:"Change Background"
                Item{
                RowLayout{
                    ColorDialog{
                    id: cd1
                    title: "Select the outer gradient color"
                    onAccepted: metaEditorWindow.gradcolor1 = cd1.color
                    Component.onCompleted: visible = false
                }
                ColorDialog{
                    id: cd2
                    title: "Select the inner gradient color"
                    onAccepted: metaEditorWindow.gradcolor2 = cd2.color
                    Component.onCompleted: visible = false
                }
                }
                }
                onClicked: {
                    cd1.open()
                    cd2.open()
                }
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
