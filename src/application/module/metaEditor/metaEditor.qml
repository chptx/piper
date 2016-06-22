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
            Layout.minimumWidth: 150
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
                        RowLayout
                        {
                            ColumnLayout 
                            {
                                anchors.centerIn: parent
                                RowLayout
                                {
                                    anchors.centerIn: parent;
                                    id: pickerButtons
                                    Button
                                    {
                                        iconSource: "qrc:///module/iitd/icon/cursor.png"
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
                                        iconSource: "qrc:///module/iitd/icon/cursor.png"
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
                                    Button
                                    {
                                        tooltip: "Rubberband Element Picker"
                                        checkable: true
                                        iconSource: "qrc:///module/iitd/icon/cursor.png"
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
                                        iconSource: "qrc:///module/iitd/icon/cursor.png"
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
                                    Button
                                    {
                                        iconSource: "qrc:///module/iitd/icon/cursor.png"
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
                    text:"\&Display Options"
                    toolWindow: displayToolWindow
                    shortcutChar: "D"
                }
                ModuleToolWindowButton 
                {
                    text:"\&Editor Options"
                    toolWindow: metaEditorToolWindow
                    shortcutChar: "E"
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
        DisplayToolWindow
        {
            id: displayToolWindow
        }
        MetaEditorToolWindow
        {
            id: metaEditorToolWindow
        }

}
