import QtQuick 2.3
import QtQuick.Controls 1.4
import QtQuick.Layouts 1.2
import QtQuick.Dialogs 1.1

import Piper 1.0
import piper.Check 1.0
import VtkQuick 1.0

import "../sofaDisplay"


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
    }
    Component 
    {
        id: diagnosticContent
        TextArea 
        {
            id: checkLog
            anchors.fill: parent
            textFormat: TextEdit.RichText
            readOnly: true
            text: ""
            Connections {
                target: myCheck
                onInfoAppend : {
                    checkLog.append(message);
                    // i don't know how to set it to the end of the log without getting qml warnings about cursor position out of range after highlighting is done
                    // now the scrollview is scrolled down while the text is not after initialization, but at least there are no warnings...feel free to fix it / TJ
                    checkLog.cursorPosition = 0;
                }
                onInfoChanged: {
                    checkLog.text = message;
                    checkLog.cursorPosition = 0;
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
                onTextChanged: myCheck.highlight(text)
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

            Component.onCompleted:
            {
                refreshAction.trigger();
            }
        }
    }

    Component {
        id: viewerContent
        DefaultVtkViewer { }
    }
             
    Component 
    {
        id: viewerToolbox
        
        VtkViewerCommonTools
        {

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
            Layout.fillWidth: true
            title: qsTr("Mode")

            ColumnLayout 
            {
                id: columnLayout1
                anchors.top: parent.top
                width: parent.width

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
                            subModuleControl.anchors.bottom = undefined // reset the positioning used for viewerTools
                        }
                    }
                }
                Button 
                {
                    id: button3dView
                    Layout.fillWidth: true
                    text: qsTr("3D View")
                    checkable: true
                    exclusiveGroup: displayModeGroup
                    onCheckedChanged: 
                    {
                        if (checked) 
                        {
                            root.content = viewerContent
                            subModuleControl.sourceComponent = viewerToolbox
                            subModuleControl.anchors.bottom = exportGroupBox.top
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
            id: exportGroupBox
            anchors.bottom: parent.bottom
            anchors.margins: itemMargin
            Layout.fillWidth: true
            title: qsTr("Export")
            ColumnLayout 
            {
                width: parent.width
                Button 
                {
                    Layout.fillWidth: true
                    text: "Landmarks..."
                    onClicked: exportLandmarks.open()
                }
                Button
                {
                    Layout.fillWidth: true
                    text: "Entity nodes..."
                    tooltip: "Export entity nodes coordinate"
                    onClicked: exportNodes.open()
                }
            }
        }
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

    FileDialog {
        id: exportNodes
        title: qsTr("Export entities nodes - Select output folder")
        selectExisting: false
        selectFolder : true
        onAccepted: {
            myCheck.exportEntityNodes(exportNodes.folder);
        }
    }
}

