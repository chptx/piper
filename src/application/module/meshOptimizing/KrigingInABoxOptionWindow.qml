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
                RowLayout
                {
                    Layout.fillWidth: true
                    Layout.fillHeight : true
    	            Text
                    {
    		            id: splitThresholdCP
    		            text : qsTr("Maximum amount of control points per box (box will be splitted if it has more): ")
    		            fontSizeMode : Text.Fit;
                        minimumPixelSize: 9;
    		            horizontalAlignment : Text.AlignLeft
    	            }
                    TextField
                    {
    		            id: splitThresholdCPInput
                        inputMask : qsTr("99999")
    		            font.pointSize : 9
    		            horizontalAlignment : Text.AlignRight
                        onEditingFinished: {
                            myMeshoptimizingSurfSmooth.setSmoothOptionInt(qsTr("controlPointsCountToSplitBox"), parseInt(text, 10)) // the 10 specifies it is a decadic number
                        }
    	            }
                }
                RowLayout
                {
                    Layout.fillWidth: true
                    Layout.fillHeight : true
    	            Text
                    {
    		            id: splitThresholdAP
    		            text : qsTr("Maximum amount of all points per box (box will be splitted if it has more): ")
    		            fontSizeMode : Text.Fit;
                        minimumPixelSize: 9;
    		            horizontalAlignment : Text.AlignLeft
    	            }
                    TextField
                    {
    		            id: splitThresholdAPInput
                        inputMask : qsTr("99999")
    		            font.pointSize : 9
    		            horizontalAlignment : Text.AlignRight
                        onEditingFinished: {
                            myMeshoptimizingSurfSmooth.setSmoothOptionInt(qsTr("totalPointsCountToSplitBox"), parseInt(text, 10)) // the 10 specifies it is a decadic number
                        }
    	            }
                }
                LabeledSlider
                {
                    id: splitOverlapSlider
                    sliderMaxValue: 0.49
                    sliderMinValue: 0.0
                    sliderStep: 0.01
                    sliderText: "Overlap of splitted boxes (0 = no overlap, 0.49 = the two boxes will share 98% of volume): "
    		        onSliderValueModified : myMeshoptimizingSurfSmooth.setSmoothOptionDouble(qsTr("overlapOfSplittedBoxes"), sliderValue)
                }
                CheckBox
                {
                    Layout.fillWidth: true
                    Layout.fillHeight : true    
                    id: checkboxNuggetByDistance
                    text : qsTr("Compute nuggets of internal flesh nodes based on distance to bones?")                 
                    onClicked : 
                    {
                        internalNodeNuggetInput.enabled = !checked
                        myMeshoptimizingSurfSmooth.setSmoothOptionBool(qsTr("computeNuggetByDistanceToBone"), checked)
                    }
                }
                RowLayout
                {
                    Layout.fillWidth: true
                    Layout.fillHeight : true
    	            Text
                    {
    		            id: internalNodeNugget
    		            text : qsTr("Nugget to assign to internal flesh nodes on the boundary of the box: ")
    		            fontSizeMode : Text.Fit;
                        minimumPixelSize: 9;
    		            horizontalAlignment : Text.AlignLeft
    	            }
                    TextField
                    {
    		            id: internalNodeNuggetInput
                        inputMask : qsTr("-99999.99")
    		            font.pointSize : 9
    		            horizontalAlignment : Text.AlignRight
                        onEditingFinished: {
                            myMeshoptimizingSurfSmooth.setSmoothOptionDouble(qsTr("nuggetForInternalNodes"), parseFloat(text))
                        }
    	            }
                }
                CheckBox
                {
                    Layout.fillWidth: true
                    Layout.fillHeight : true    
                    id: decimateControlPoints
                    text : qsTr("Decimate control points (no neighbouring node of a control point will be a control point)?")                 
                    onClicked :  myMeshoptimizingSurfSmooth.setSmoothOptionBool(qsTr("decimateControlPoints"), checked)
                }
                CheckBox
                {
                    Layout.fillWidth: true
                    Layout.fillHeight : true    
                    id: useProgressiveKriging
                    text : qsTr("Use progressive kriging?\n(if a node is affected by more than one box, its final position after kriging by one box will be used as input for the next kriging.\nIf not checked, cummulative approach will be used - the initial position will be the same for all boxes and final position will be set as an average of the computed positions)")                 
                    onClicked :  myMeshoptimizingSurfSmooth.setSmoothOptionBool(qsTr("useProgressiveBoxKriging"), checked)
                }
                CheckBox
                {
                    Layout.fillWidth: true
                    Layout.fillHeight : true    
                    id: checkboxVisualizeBoxes
                    text : qsTr("See selection boxes")                 
                    onClicked :  myMeshoptimizingSurfSmooth.optionVisualizeBoxes = checkboxVisualizeBoxes.checked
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
        width = internalNodeNugget.contentWidth * 3
        // set default parameters 
        checkboxVisualizeBoxes.checked = myMeshoptimizingSurfSmooth.optionVisualizeBoxes
        splitThresholdCPInput.text = qsTr("4000")
        myMeshoptimizingSurfSmooth.setSmoothOptionInt(qsTr("controlPointsCountToSplitBox"), 4000)
        splitThresholdAPInput.text = qsTr("30000")
        myMeshoptimizingSurfSmooth.setSmoothOptionInt(qsTr("totalPointsCountToSplitBox"), 30000)
        splitOverlapSlider.sliderValue = 0.1
        myMeshoptimizingSurfSmooth.setSmoothOptionDouble(qsTr("overlapOfSplittedBoxes"), 0.1)
        checkboxNuggetByDistance.checked = true
        myMeshoptimizingSurfSmooth.setSmoothOptionBool(qsTr("computeNuggetByDistanceToBone"), true)
        internalNodeNuggetInput.enabled = false
        internalNodeNuggetInput.text = qsTr("-100")
        myMeshoptimizingSurfSmooth.setSmoothOptionDouble(qsTr("nuggetForInternalNodes"), -100)
        decimateControlPoints.checked = false
        myMeshoptimizingSurfSmooth.setSmoothOptionBool(qsTr("decimateControlPoints"), false)
        useProgressiveKriging.checked = true
        myMeshoptimizingSurfSmooth.setSmoothOptionBool(qsTr("useProgressiveBoxKriging"), true)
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
























