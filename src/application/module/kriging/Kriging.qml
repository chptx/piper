import QtQuick 2.3
import QtQuick.Controls 1.2
import QtQuick.Layouts 1.0
import QtQuick.Dialogs 1.2

import piper.Kriging 1.0
import Piper 1.0
import VtkQuick 1.0



ModuleLayout
{
    id: root
    anchors.fill: parent


    Component.onCompleted:
    {
        visible = true;
    }

    Component
    {
        id: tableContent
        Rectangle
        {
            Layout.minimumWidth: 400
            Layout.fillHeight: true
            Layout.fillWidth: true
            anchors.fill: parent
            id:rect
            TableView
            {
                id: tablemesquite
                Layout.minimumWidth: rect.width
                Layout.fillHeight: true
                Layout.fillWidth: true
                anchors.fill: rect
                selectionMode:SelectionMode.NoSelection
                visible: true
                //itemDelegate: editableDelegate
                TableViewColumn
                {
                    id: partidmes
                    role: "Part Id"
                    title: "Part Id"
                    movable: false
                    resizable: true
                } // TableViewColumn

            } // TableView Mesquite
        }//Rectangle
    }






    content: defaultViewerContent

    toolbar:
        ColumnLayout
    {
    anchors.fill: parent
    //    GroupBox
    //    {
    //        id: groupBoxDisplay
    //        Layout.fillWidth: true
    //        title: qsTr("Mode")
    //        ColumnLayout
    //        {
    //            id: columnLayout1
    //            anchors.fill: parent
    //            anchors.top: parent.top

    //            ExclusiveGroup
    //            {
    //                id: displayModeGroup
    //            }

    //            Button
    //            {
    //                Layout.fillWidth: true
    //                id: button3dView
    //                anchors.right: parent.right
    //                anchors.left: parent.left
    //                text: qsTr("3D view")
    //                checkable: true
    //                checked: true
    //                exclusiveGroup: displayModeGroup
    //                onCheckedChanged:
    //                {
    //                    if (checked)
    //                    {
    //                        root.content = defaultViewerContent
    //                        //subModuleControl.sourceComponent = viewerToolbox
    //                    }
    //                }

    //            }

    //            Button
    //            {
    //                Layout.fillWidth: true
    //                id: buttonTableView
    //                anchors.right: parent.right
    //                anchors.left: parent.left
    //                text: qsTr("Table view")
    //                checkable: true
    //                checked: false
    //                exclusiveGroup: displayModeGroup
    //                onCheckedChanged:
    //                {
    //                    if (checked)
    //                    {
    //                        kriging.optionVisualizationOn = false
    //                        root.content = tableContent
    //                    }
    //                }
    //            }

    //        }
    //    }


    GroupBox
    {
        id: moduletools
        anchors.margins: itemMargin
        Layout.fillWidth: true
        title: qsTr("Control Points")
        anchors.top: parent.top

        Connections
        {
            target: context
            onVisDataLoaded:
            {
                kriging.optionVisualizationOn = true // only switch this on after the VtkDisplay is ready
            }
        }
        Connections
        {
            target: context
            onModelChanged:
            {
                kriging.InitModuleDisplayWithEmptyModel() // only switch this on after the VtkDisplay is ready
                kriging.InitModuleData()
            }
        }

        ColumnLayout
        {
            ModuleToolWindowButton
            {
                text:"\&Control Points"
                toolWindow: controlPoints
                shortcutChar: "C"
                checkable: true
            }


            ModuleToolWindowButton
            {
                text:"\&Target Points"
                toolWindow: targetPoints
                shortcutChar: "T"
                checkable: true
            }
        }
    }

    GroupBox
    {
        id: deformationtools
        anchors.margins: itemMargin
        Layout.fillWidth: true
        title: qsTr("Deformation")
        anchors.top: moduletools.bottom

        ColumnLayout {
            Layout.fillWidth: true
            Button
            {
                id: previewButton
                action: previewAction
                Layout.fillWidth: true
            }
            Button
            {
                id: applyKrigingButton
                action: applyKrigingAction
                Layout.fillWidth: true
            }
        }

    }

    Action {
        id: applyKrigingAction
        text: "Apply"
        shortcut: StandardKey.Refresh
        onTriggered: {
            kriging.krige()
        }
    }

    Action {
        id: previewAction
        text: "Preview"
        onTriggered: kriging.generatePreview()
    }

    Connections {
        target: kriging
        onDeformed: myModelValidator.open()
    }

    MessageDialog {
        id: warningDialog
        title: "WARNING:"
        icon: StandardIcon.Warning
        text: "Kriging module does not support model History. History will be reset. Do you want to continue?"
        standardButtons: StandardButton.Yes | StandardButton.No
        onYes: kriging.setResultinHistory(qsTr("*"+myModelValidator.text))
        onNo: context.logInfo(qsTr("Model is not saved in history"))
    }

    ModelHistoryNameDialog {
        id: myModelValidator
        text: context.getValidHistoryName("Model_Kriging")
//        onAccepted: warningDialog.open()
        onAccepted: kriging.setResultinHistory(qsTr("*"+text))
    }

    TargetPoints
    {
        id: targetPoints
        sizeWidth: 500
        tableHeight: 130
    }

    ControlPoints
    {
        id: controlPoints
        sizeWidth: 200
        tableHeight: 180
    }

    Item
    {
        Kriging
        {
            id: kriging
        }
        Component.onCompleted: {
            controlPoints._kriging = kriging
            targetPoints._kriging = kriging
        }
    }

}
}
