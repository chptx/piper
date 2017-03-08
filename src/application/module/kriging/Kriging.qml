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

    content: DefaultVtkViewer { }

    toolbar:
    ColumnLayout
    {
        anchors.fill: parent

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
                onModelUpdated: contextVtkDisplay.Refresh();
            }


            ColumnLayout
            {
                anchors.fill: parent
                ModuleToolWindowButton
                {
                    id: controlPointsButton
                    text:"\&Source Points"
                    toolWindow: sourcePoints
                    shortcutChar: "C"
                    checkable: true
                }

                ModuleToolWindowButton
                {
                    id: targetPointsButton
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
                anchors.fill: parent
                Layout.fillWidth: true
                Button
                {
                    id: previewButton
                    action: previewAction
					tooltip: qsTr("Preview transformation (skin only)")
                    Layout.fillWidth: true
                }
                Button
                {
                    id: applyKrigingButton
					tooltip: qsTr("Apply Kriging transformation")
                    action: applyKrigingAction
                    Layout.fillWidth: true
                }
            }

        }
        GroupBox
        {
            id: geodesicTest
            anchors.margins: itemMargin
            Layout.fillWidth: true
            title: qsTr("GeodesicTest")
            anchors.top: deformationtools.bottom

            ColumnLayout {
                anchors.fill: parent
                Layout.fillWidth: true
                Button
                {
                    id: geodesicButton
                    action: geodesicAction
                    Layout.fillWidth: true
                }
                Button
                {
                    id: geodesicAllButton
                    action: geodesicAllAction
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

        Action {
            id: geodesicAction
            text: "Geodesic on selected point"
            onTriggered: kriging.computeGeodesicSelectedPoint()
        }

        Action {
            id: geodesicAllAction
            text: "Compute all geodesic, show selected"
            onTriggered: kriging.computeAllGeodesicShowSelected()
        }

        Connections {
            target: kriging
            onDeformed: 
            {
                myModelValidator.text = context.getValidHistoryName("Model_Kriging")
                myModelValidator.open()
            }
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
    //        text: context.getValidHistoryName("Model_Kriging")
    //        onAccepted: warningDialog.open()
            onAccepted: kriging.setResultinHistory(text)
        }

        TargetPoints
        {
            id: targetPoints
            sizeWidth: 500
            tableHeight: 130
        }

        SourcePoints
        {
            id: sourcePoints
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
                sourcePoints._kriging = kriging
                targetPoints._kriging = kriging
                kriging.InitModuleData(krigingAutoLoaControlPointsName);
                if (krigingAutoLoaControlPointsName !== "none") {
                    controlPointsButton.checked=true
                    targetPointsButton.checked=true
                    krigingAutoLoaControlPointsName="none"
                }
            }
            Connections
            {
                target: context
                onVisDataLoaded: {
                    kriging.InitModuleData(krigingAutoLoaControlPointsName);
                    if (krigingAutoLoaControlPointsName !== "none") {
                        controlPointsButton.checked=true
                        targetPointsButton.checked=true
                        krigingAutoLoaControlPointsName="none"
                    }
                }
            }
        }        
        VtkViewerCommonTools
        {
            anchors.bottom: parent.bottom
        }
    }
}
