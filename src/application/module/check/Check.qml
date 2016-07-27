import QtQuick 2.3
import QtQuick.Controls 1.4
import QtQuick.Layouts 1.2
import QtQuick.Dialogs 1.1

import SofaBasics 1.0

import Piper 1.0
import piper.Check 1.0
import VtkQuick 1.0
import piper.VtkDisplay 1.0

import "../sofaDisplay"
import "../metaEditor"

ModuleLayout 
{
    id: root
    anchors.fill: parent

    Check 
    {
        id: myCheck
    }
    Component.onCompleted: 
    {
        visible = true;
        refreshAction.trigger();
    }
    Component 
    {
        id: diagnosticContent
        TextArea 
        {
            id: display
            anchors.fill: parent
            textFormat: TextEdit.RichText
            readOnly: true
            text: myCheck.info
        }
    }
    Component 
    {
        id: viewerContent
        Rectangle 
        {
            anchors.fill: parent
            color : "dimgrey"

            VtkRenderWindow 
            {
                id: vtkRenderWindow
                objectName: "CheckRenderWindow"
                anchors.fill: parent
                Component.onCompleted : 
                {
                    contextVtkDisplay.frameBuffer = vtkRenderWindow
                    context.loadDataIntoDisplay(true, true, true, true); // in case it were not loaded yet (if it was, context will check it and won't do it again)
                }
            }
        }
    }
    Component 
    {
        id: diagnosticToolbox
        ColumnLayout {
            Action {
                id: refreshAction
                text: qsTr("Refresh")
                shortcut: StandardKey.Refresh
                onTriggered: {
                    myCheck.setDirty();
                    myCheck.check(anatomicalFrameOption.checked, verboseOption.checked);
                    myCheck.highlight(highlightText.text);
                }
            }
            Connections {
                target: context
                onOperationFinished: {
                    myCheck.check(anatomicalFrameOption.checked, verboseOption.checked);
                    myCheck.highlight(highlightText.text);
                }
            }

            TextField {
                id: highlightText
                Layout.fillWidth: true
                placeholderText: "search"
                onTextChanged: {myCheck.highlightWord=text;}
            }
            CheckBox {
                id: anatomicalFrameOption
                text: "Anatomical frame"
                onCheckedChanged: refreshAction.trigger()
            }
            CheckBox {
                id: verboseOption
                text: "Verbose"
                onCheckedChanged: refreshAction.trigger()
            }
            Button {
                Layout.fillWidth: true
                action: refreshAction
            }
        }
    }
              
    Component 
    {
        id: viewerToolbox
        
        ColumnLayout 
        {   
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
                            
                            onClicked: 
                            {
                                if(checked == true)
                                {
                                    contextMetaManager.setDisplayModeActive(4, true); // turn on landmark display
                                }
                                else
                                {
                                    contextMetaManager.setDisplayModeActive(4, false); // turn off landmark display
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
                            
                            onClicked: 
                            {
                                if(checked == true)
                                {
                                    contextMetaManager.setDisplayModeActive(5, true); // turn on genericMetadata display
                                }
                                else
                                {
                                    contextMetaManager.setDisplayModeActive(5, false); // turn off genericMetadata display
                                }
                            }
                        }
                        ModuleToolWindowButton
                        {
                            iconSource: "qrc:///module/metaEditor/icon/display-frame.png"
                            tooltip: "Frame Display"
                            toolWindow: displayFrameWindow
                            onClicked: 
                            {
                                if(checked == true)
                                {
                                    contextMetaManager.setDisplayModeActive(16, true); // turn on axes display
                                }
                                else
                                {
                                    contextMetaManager.setDisplayModeActive(16, false); // turn off axes display
                                }
                            }
                        }
                    }
                    /* //Not functionnal yet
                    RowLayout
                    {
                    
                        ModuleToolWindowButton
                        {
                            iconSource: "qrc:///module/metaEditor/icon/display-contour.png"
                            tooltip: "Contour Display"
                            toolWindow: displayContourWindow
                        }
                    }
                    */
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
    

    content: diagnosticContent
    toolbar:
    ColumnLayout 
    {
            anchors.fill: parent

        GroupBox 
        {
            id: groupBox1
            anchors.top: parent.top
            Layout.fillWidth: true
            title: qsTr("Mode")

            ColumnLayout 
            {
                id: columnLayout1
                anchors.top: parent.top
                Layout.fillWidth: true

                ExclusiveGroup 
                { 
                    id: displayModeGroup 
                }
                Button 
                {
                    id: buttonDiagnostic
                    Layout.fillWidth: true
                    text: qsTr("Diagnostic")
                    checkable: true
                    checked: true
                    exclusiveGroup: displayModeGroup
                    onCheckedChanged: 
                    {
                        if (checked) 
                        {
                            root.content = diagnosticContent
                            subModuleControl.sourceComponent = diagnosticToolbox
                        }
                    }
                }
                Button 
                {
                    id: button3dView
                    Layout.fillWidth: true
                    text: qsTr("3D view")
                    checkable: true
                    exclusiveGroup: displayModeGroup
                    onCheckedChanged: 
                    {
                        if (checked) 
                        {
                            root.content = viewerContent
                            subModuleControl.sourceComponent = viewerToolbox
                        }
                    }
                }
            }
        }
        Loader 
        {
            id: subModuleControl
            Layout.fillWidth: true
            sourceComponent: diagnosticToolbox
        }

            Item {
                Layout.fillHeight: true
            }

            GroupBox {
                anchors.bottom: parent.bottom
                anchors.margins: itemMargin
                Layout.fillWidth: true
                title: qsTr("Export")
                ColumnLayout {
                    Button {
                        text: "Landmarks..."
                        onClicked: exportLandmarks.open()
                    }
                }

            }
    }
    DisplayToolWindow 
    {
        id: displayToolWindow
    }

    FileDialog {
        id: exportLandmarks
        title: qsTr("Export Landmarks - Select output file")
        selectExisting: false
        nameFilters: ["Landmark files (*.txt)"]
        onAccepted: {
            myCheck.exportLandmarks(exportLandmarks.fileUrl);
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
    
}

