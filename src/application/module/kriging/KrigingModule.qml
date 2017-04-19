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
        ModuleToolWindowButton {
            id: krigingdeformationButton
            text:"Perform Deformation"
            shortcutChar: 'P'
            toolWindow: krigingdeformation
        }
        GroupBox
        {
            id: geodesicTest
            anchors.margins: itemMargin
            Layout.fillWidth: true
            title: qsTr("GeodesicTest")
            anchors.top: krigingdeformationButton.bottom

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
            id: geodesicAction
            text: "Geodesic on selected point"
            onTriggered: krigingmodule.computeGeodesicSelectedPoint()
        }

        Action {
            id: geodesicAllAction
            text: "Compute all geodesic, show selected"
            onTriggered: krigingmodule.computeAllGeodesicShowSelected()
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
            KrigingModule
            {
                id: krigingmodule
            }
            Component.onCompleted: {
                sourcePoints._kriging = krigingmodule
                targetPoints._kriging = krigingmodule
                krigingmodule.InitModuleData(krigingAutoLoaControlPointsName);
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
                    krigingmodule.InitModuleData(krigingAutoLoaControlPointsName);
                    if (krigingAutoLoaControlPointsName !== "none") {
                        controlPointsButton.checked=true
                        targetPointsButton.checked=true
                        krigingAutoLoaControlPointsName="none"
                    }
                }
            }
        }        
		ColumnLayout
		{
			anchors.bottom: parent.bottom
			anchors.bottomMargin: 10
			DetachableVtkViewerCommonTools
			{
			}
        }

        Krigingdeformation{
            id: krigingdeformation
        }
        Component.onCompleted:
        {
            krigingdeformation._kriging = krigingmodule.kriging
        }
    }

}
