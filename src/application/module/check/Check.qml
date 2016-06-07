import QtQuick 2.3
import QtQuick.Controls 1.4
import QtQuick.Layouts 1.2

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
        Button 
        {
            action: refreshAction
        }
    }
    Component 
    {
        id: viewerToolbox
        ColumnLayout 
        {
            ModuleToolWindowButton 
            {
                text:"\&Display"
                toolWindow: displayToolWindow
                sequence: "Ctrl+D"
            }
            ModuleToolWindowButton 
            {
                text:"\&Quality"
                toolWindow: qualityOptionsTab
                sequence: "Ctrl+Q"
            }
        }
    }
    Action 
    {
        id: refreshAction
        text: qsTr("Refresh")
        shortcut: StandardKey.Refresh
        onTriggered: 
        {
            myCheck.setDirty();
            myCheck.check();
        }
    }
    content: diagnosticContent
    toolbar:
    ColumnLayout 
    {
        anchors.right: parent.right
        anchors.left: parent.left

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
    }
    DisplayToolWindow 
    {
        id: displayToolWindow
    }
    QualityOptionsTab 
    {
        id: qualityOptionsTab
    }
}

