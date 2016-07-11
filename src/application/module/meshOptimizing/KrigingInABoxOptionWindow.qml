import QtQuick 2.3
import QtQuick.Controls 1.4
import QtQuick.Layouts 1.2
import QtQuick.Dialogs 1.1
import "../check"
import Piper 1.0
import piper.meshOptimizing 1.0

import piper.Check 1.0
import VtkQuick 1.0
import piper.VtkDisplay 1.0


ModuleToolWindow 
{
    title: "Kriging in a box"
    width : childrenRect.width + 20
    height : childrenRect.height + 20
    property MeshOptimizing myMeshoptimizingSurfSmooth

    ColumnLayout 
    {
        anchors.fill: parent
        anchors.margins : 10

        RowLayout
        {
            id: buttonsLayout
            Layout.fillWidth: true
            Button{
                Layout.fillWidth : true
                id: loadOriginalMesh
                action : loadOriginalMeshAction
            } // Button
            Button{
                Layout.fillWidth : true
                id: smoothByKriging
                action : smoothByKrigingAction
            } // Button
        }
        Rectangle
        {
		    id: rectKrigingOpt
		    border.color : "black"
            anchors.top : buttonsLayout.bottom
            anchors.topMargin : 10
            implicitWidth : childrenRect.width + 20
            implicitHeight : childrenRect.height + 20
            Layout.fillWidth: true

            ColumnLayout
            {
                id: krigingOptions
                anchors.left : parent.left
                anchors.leftMargin : 10
                anchors.rightMargin : 10
                anchors.right : parent.right
                Layout.fillWidth: true
                Text
                {
                    Layout.fillWidth: true
                    Layout.fillHeight : true
                    text : qsTr("Kriging in a box options")
                    fontSizeMode : Text.Fit
                    font.weight: Font.Bold
                    minimumPixelSize: 11
                    horizontalAlignment : Text.AlignHCenter
                }
                CheckBox
                {
                    Layout.fillWidth: true
                    Layout.fillHeight : true    
                    id: checkboxVisualizeBoxes
                    text : qsTr("See selection boxes")                 
                    onClicked :  myMeshoptimizingSurfSmooth.optionVisualizeBoxes = checkboxVisualizeBoxes.checked
                    Component.onCompleted : checked = false
                    Connections
                    {
                        target: myMeshoptimizingSurfSmooth
                        onOptionVisualizeBoxesChanged : checkboxVisualizeBoxes.checked = myMeshoptimizingSurfSmooth.optionVisualizeBoxes
                    }
                }
            }
        } //rectSurfSmoothOpt
    }
    Component.onCompleted: {
        myMeshoptimizingSurfSmooth.metric = qsTr("Surface smoothing")
        myMeshoptimizingSurfSmooth.optionTaubinFIR = false
        myMeshoptimizingSurfSmooth.optionKrigBox = true
        width = 400
         Connections
        {
            target: myMeshoptimizingSurfSmooth
            onOrigModelLoadedChanged : 
            {
                smoothByKriging.visible = Qt.binding(function(){ return  myMeshoptimizingSurfSmooth.origModelLoaded }) // why does not the same thing work for "enabled" instead of "visible"? TJ
			}
        }
    }

	Action{
		id: smoothByKrigingAction
		text : qsTr("Smooth by kriging")
	    shortcut : StandardKey.Refresh
		onTriggered : myMeshoptimizingSurfSmooth.smoothSurface()
	}
    Action{
        id: loadOriginalMeshAction
        text : qsTr("Load the model before deformation")
        shortcut : StandardKey.Refresh
        onTriggered : openDialog.open()
    }
    FileDialog{
        id: openDialog
        title : qsTr("Load the model before deformation")
        nameFilters : ["Piper model files (*.pmd)"]
        onAccepted : {
            myMeshoptimizingSurfSmooth.loadOriginalMesh(openDialog.fileUrl)
        }
    }
}
























