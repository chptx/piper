import QtQuick 2.3
import QtQuick.Controls 1.4
import QtQuick.Layouts 1.2
import QtQuick.Dialogs 1.1

import Piper 1.0
import piper.Check 1.0
import VtkQuick 1.0
import piper.VtkDisplay 1.0
import "../sofaDisplay"

ModuleLayout 
{
    id: root
    anchors.fill: parent
    VtkDisplay 
    {
        id: vtkDisplay
    }

    Check 
    {
        id: myCheck
    }
    Component.onCompleted: 
    {
        visible = true;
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
            text:myCheck.info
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
                    vtkDisplay.frameBuffer= vtkRenderWindow
                    vtkDisplay.initialize();
                    vtkDisplay.loadContextData();
                    vtkDisplay.Refresh();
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
                    myCheck.check();
                    myCheck.highlight(highlightText.text)
                }
            }
            TextField {
                id: highlightText
                Layout.fillWidth: true
                placeholderText: "search"
                onTextChanged: myCheck.highlight(text)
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
            ModuleToolWindowButton 
            {
                text:"\&Display Options"
                toolWindow: displayToolWindow
                shortcutChar: "D"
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

                ExclusiveGroup 
                { 
                    id: displayModeGroup 
                }
                Button 
                {
                    id: buttonDiagnostic
                    anchors.right: parent.right
                    anchors.left: parent.left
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
                    anchors.right: parent.right
                    anchors.left: parent.left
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
            GroupBox 
            {
                anchors.bottom: exportLandmarksGroupBox.top
                anchors.margins: itemMargin
                Layout.fillWidth: true
                title: qsTr("Execute")
                ColumnLayout 
                {
                    ModuleToolWindowButton 
                    {
                        text:"\&Execute Octave Script"
                        toolWindow: setOctaveFilesWindow
                        shortcutChar: "E"
                    }
                }
            }

            GroupBox 
            {
                anchors.bottom: parent.bottom
                anchors.margins: itemMargin
                Layout.fillWidth: true
                title: qsTr("Export")
                id: exportLandmarksGroupBox
                ColumnLayout 
                {
                    Button 
                    {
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
    SetOctaveFilesWindow
    {
        id: setOctaveFilesWindow
    }
}

