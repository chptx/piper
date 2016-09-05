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

    Action {
        id: applyKriging
        text: "ApplyKriging"
        shortcut: StandardKey.Refresh
        onTriggered: {
            if (kriging.doKriging()===true) {
                myModelValidator.open()
            }
        }
    }
    Action {
        id: loadCtrlPtSrcAction
        text: qsTr("Load CtrlPtSrc")
        tooltip: qsTr("Load Source Control Point")
        onTriggered: openCtrlPtSrc.open()
    }

    Action {
        id: loadCtrlPtDestAction
        text: qsTr("Load CtrlPtDest")
        tooltip: qsTr("Load Target Control Point")
        onTriggered: openCtrlPtDest.open()
    }
    ModelHistoryNameDialog {
        id: myModelValidator
        text: context.getValidHistoryName("Model_Kriging")
        onAccepted: warningDialog.open()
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

    content: defaultViewerContent

    toolbar:
        ColumnLayout
    {
    anchors.fill: parent
    GroupBox
    {
        id: groupBoxDisplay
        Layout.fillWidth: true
        title: qsTr("Mode")
        ColumnLayout
        {
            id: columnLayout1
            anchors.fill: parent
            anchors.top: parent.top

            ExclusiveGroup
            {
                id: displayModeGroup
            }

            Button
            {
                Layout.fillWidth: true
                id: button3dView
                anchors.right: parent.right
                anchors.left: parent.left
                text: qsTr("3D view")
                checkable: true
                checked: true
                exclusiveGroup: displayModeGroup
                onCheckedChanged:
                {
                    if (checked)
                    {
                        root.content = defaultViewerContent
                        //subModuleControl.sourceComponent = viewerToolbox
                    }
                }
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
            }

            Button
            {
                Layout.fillWidth: true
                id: buttonTableView
                anchors.right: parent.right
                anchors.left: parent.left
                text: qsTr("Table view")
                checkable: true
                checked: false
                exclusiveGroup: displayModeGroup
                onCheckedChanged:
                {
                    if (checked)
                    {
                        kriging.optionVisualizationOn = false
                        root.content = tableContent
                        console.log("switch to table view")
                        //                                myMeshoptimizing.optionVisualizationOn = false
                        //                                if (myMeshoptimizing.metric === qsTr("Mesquite")) {
                        //                                    root.content = mesquiteTableContent
                        //                                }
                        //                                else {
                        //                                    root.content = surfSmoothTableContent
                        //                                }
                        // subModuleControl.sourceComponent = diagnosticToolbox
                    }
                }
            }

        }
    }


    GroupBox
    {
        id: moduletools
        anchors.margins: itemMargin
        Layout.fillWidth: true
        title: qsTr("Control Points")
        anchors.top: groupBoxDisplay.bottom


        ColumnLayout
        {
            ModuleToolWindowButton
            {
                text:"\&Control Points"
                toolWindow: controlPoints
                shortcutChar: "C"
                checkable: true
                onCheckedChanged : {
                    //                        if (checked) {
                    //                            myMeshoptimizing.metric = qsTr("Mesquite")
                    //                            if (myMeshoptimizing.optionVisualizationOn === false) {
                    //                                root.content = mesquiteTableContent
                    //                            }
                    //                        }
                }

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

    Button
    {
        id: applyButton
        anchors.top: moduletools.bottom
        action: applyKriging
        Layout.fillWidth: true
    }



    FileDialog {
        id: openCtrlPtSrc
        title: qsTr("Open source control point...")
        nameFilters: ["Model files (*.*)"]
        onAccepted: {
            console.log("Open source control point")
            myKrigingCtrlPtLoader.loadCtrlPtSrc(openCtrlPtSrc.fileUrl)
        }
    }
    FileDialog {
        id: openCtrlPtDest
        title: qsTr("Open target control point...")
        nameFilters: ["Model files (*.*)"]
        onAccepted: {
            console.log("Open target control point.")
            myKrigingCtrlPtLoader.loadCtrlPtDest(openCtrlPtDest.fileUrl)
        }
    }

    TargetPoints
    {
        id: targetPoints
        sizeWidth: 500
        tableHeight: 130
//        onActiveChanged: {
//            console.log("onActiveChanged targetPoints " + targetPoints.active + controlPoints.active)
//            if (targetPoints.active === true && controlPoints.active === false)
//                kriging.setCurrentControlPointSource( qsTr(""))
//        }
    }

    ControlPoints
    {
        id: controlPoints
        sizeWidth: 200
        tableHeight: 180
//        onActiveChanged: {
//            console.log("onActiveChanged controlPoints " + targetPoints.active + controlPoints.active)
//            if (controlPoints.active === true && targetPoints.active === false)
//                kriging.setCurrentTargetPoints( qsTr(""))
//        }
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
