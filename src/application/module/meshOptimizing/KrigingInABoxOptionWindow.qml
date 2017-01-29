import QtQuick 2.3
import QtQuick.Controls 1.4
import QtQuick.Layouts 1.2
import Piper 1.0
import piper.meshOptimizing 1.0

import piper.Check 1.0
import VtkQuick 1.0


ModuleToolWindow 
{
    title: "Smooth Transformation"
    width : childrenRect.width + widthMargin
    height : childrenRect.height + heightMargin
    property MeshOptimizing myMeshoptimizingSurfSmooth

    ColumnLayout 
    {
        anchors.fill: parent
        anchors.margins : 10
        
        Button{
            Layout.fillWidth : true
            id: smoothByKriging
            action : smoothByKrigingAction
        } // Button
        BaseModelSelectGroupBox
        {
            Layout.fillWidth: true
            myMeshoptimizing: myMeshoptimizingSurfSmooth
            onBaseModelChanged:
            {
                adjustWindowSizeToContent();
            }
        }
        GroupBox
        {
            id: chooseEntOpt
            title: "Choose entities to use as targets"
            Layout.fillWidth : true
            Layout.fillHeight : true
            EntityTreeBrowser
            {
                anchors.fill: parent
                anchors.margins : 10
                id: entityBrowser
                defaultEntity : "Skin"
                treeViewTitle : "Select target entities"
            }
        }
        GroupBox
        {
		    id: rectKrigingOpt
            Layout.fillWidth: true
            title: "Kriging in a box options"

            GridLayout
            {
                id: krigingOptions
                anchors.left : parent.left
                anchors.leftMargin : 10
                anchors.rightMargin : 10
                anchors.right : parent.right
                Layout.fillWidth: true
    	        Text
                {
                    Layout.row: 0
                    Layout.column: 0
    		        id: splitThresholdCP
    		        text : qsTr("Maximum amount of control points per box (box will be splitted if it has more): ")
    		        fontSizeMode : Text.Fit;
                    minimumPixelSize: 9;
    		        horizontalAlignment : Text.AlignLeft
    	        }
                TextField
                {
                    Layout.row: 0
                    Layout.column: 1
    		        id: splitThresholdCPInput
    		        font.pointSize : 9
    		        horizontalAlignment : Text.AlignRight
                    validator: IntValidator {bottom: 0; }
                    onTextChanged: {
                        if (acceptableInput)
                            myMeshoptimizingSurfSmooth.setSmoothOptionInt(qsTr("controlPointsCountToSplitBox"), parseInt(text, 10)) // the 10 specifies it is a decadic number
                    }
    	        }
    	        Text
                {
                    Layout.row: 1
                    Layout.column : 0
    		        id: splitThresholdAP
    		        text : qsTr("Maximum amount of all points per box (box will be splitted if it has more): ")
    		        fontSizeMode : Text.Fit;
                    minimumPixelSize: 9;
    		        horizontalAlignment : Text.AlignLeft
    	        }
                TextField
                {
                    Layout.row: 1
                    Layout.column : 1
    		        id: splitThresholdAPInput
                    validator: IntValidator {bottom: 0; }
    		        font.pointSize : 9
    		        horizontalAlignment : Text.AlignRight
                    onTextChanged: {
                        if (acceptableInput)
                            myMeshoptimizingSurfSmooth.setSmoothOptionInt(qsTr("totalPointsCountToSplitBox"), parseInt(text, 10)) // the 10 specifies it is a decadic number
                    }
    	        }
                LabeledSlider
                {
                    Layout.row: 2
                    Layout.columnSpan : 2
                    id: splitOverlapSlider
                    sliderMaxValue: 0.49
                    sliderMinValue: 0.0
                    sliderStep: 0.01
                    sliderText: "Overlap of splitted boxes (0 = no overlap, 0.49 = the two boxes will share 98% of volume): "
    		        onSliderValueModified : if (myMeshoptimizingSurfSmooth) myMeshoptimizingSurfSmooth.setSmoothOptionDouble(qsTr("overlapOfSplittedBoxes"), sliderValue)
                }
                CheckBox
                {
                    Layout.row: 3
                    Layout.columnSpan : 2
                    id: checkboxNuggetByDistance
                    text : qsTr("Compute nuggets of internal flesh control points based on distance to bones")                 
                    onClicked : 
                    {
                        internalNodeNuggetInput.enabled = !checked
                        myMeshoptimizingSurfSmooth.setSmoothOptionBool(qsTr("computeNuggetByDistanceToBone"), checked)
                    }
                }
    	        Text
                {
                    Layout.row: 4
                    Layout.column : 0
    		        id: internalNodeNugget
    		        text : qsTr("Nugget to assign to internal flesh control points on the boundary of the box: ")
    		        fontSizeMode : Text.Fit;
                    minimumPixelSize: 9;
    		        horizontalAlignment : Text.AlignLeft
    	        }
                TextField
                {
                    Layout.row: 4
                    Layout.column : 1
                    id: internalNodeNuggetInput
                    validator : DoubleValidator{ top:0; notation:DoubleValidator.ScientificNotation }
    		        font.pointSize : 9
    		        horizontalAlignment : Text.AlignRight
                    onTextChanged: {
                        if (acceptableInput)
                            myMeshoptimizingSurfSmooth.setSmoothOptionDouble(qsTr("nuggetForInternalNodes"), parseFloat(text))
                        else
                        {
                            var a = parseFloat(text)
                            if (a != NaN)
                                text = -a
                        }
                    }
    	        }
                CheckBox
                {
                    Layout.row: 5
                    Layout.columnSpan : 2
                    id: checkboxSkinNuggetByDistance
                    text : qsTr("Compute nuggets of skin control points based on distance to bones")                 
                    onClicked : 
                    {
                        internalSkinNodeNuggetInput.enabled = !checked
                        myMeshoptimizingSurfSmooth.setSmoothOptionBool(qsTr("computeSkinNuggetByDistanceToBone"), checked)
                    }
                }
                Text
                {
                    Layout.row: 6
                    Layout.column : 0
    		        id: internalSkinNodeNugget
    		        text : qsTr("Nugget to assign to skin control points: ")
    		        fontSizeMode : Text.Fit;
                    minimumPixelSize: 9;
    		        horizontalAlignment : Text.AlignLeft
    	        }
                TextField
                {
                    Layout.row: 6
                    Layout.column : 1
    		        id: internalSkinNodeNuggetInput
                    validator : DoubleValidator{ top:0; notation:DoubleValidator.ScientificNotation }
    		        font.pointSize : 9
    		        horizontalAlignment : Text.AlignRight
                    onTextChanged: {
                        if (acceptableInput)
                            myMeshoptimizingSurfSmooth.setSmoothOptionDouble(qsTr("nuggetForSkin"), parseFloat(text))
                        else
                        {
                            var a = parseFloat(text)
                            if (a != NaN)
                                text = -a
                        }
                    }
    	        }
                Text
                {
                    Layout.row: 7
                    Layout.column : 0
    		        id: internalBoneNodeNugget
    		        text : qsTr("Nugget to assign to bone control points: ")
    		        fontSizeMode : Text.Fit;
                    minimumPixelSize: 9;
    		        horizontalAlignment : Text.AlignLeft
    	        }
                TextField
                {
                    Layout.row: 7
                    Layout.column : 1
    		        id: internalBoneNodeNuggetInput
                    validator : DoubleValidator{ top:0; notation:DoubleValidator.ScientificNotation }
    		        font.pointSize : 9
    		        horizontalAlignment : Text.AlignRight
                    onTextChanged: {
                        if (acceptableInput)
                            myMeshoptimizingSurfSmooth.setSmoothOptionDouble(qsTr("nuggetForBones"), parseFloat(text))
                        else
                        {
                            var a = parseFloat(text)
                            if (a != NaN)
                                text = -a
                        }
                    }
    	        }
                CheckBox
                {
                    Layout.row: 8
                    Layout.columnSpan : 2
                    id: decimateControlPoints
                    text : qsTr("Decimate control points (no neighbouring node of a control point will be a control point)")                 
                    onClicked :  myMeshoptimizingSurfSmooth.setSmoothOptionBool(qsTr("decimateControlPoints"), checked)
                }
                CheckBox
                {
                    Layout.row: 9
                    Layout.columnSpan : 2
                    id: useProgressiveKriging
                    text : qsTr("Use progressive kriging\n(If a node is affected by more than one box, its final position after kriging by one box will be used as input for the next kriging.\nIf not checked, the initial position will be the same for all boxes and final position will be set as an average of the computed positions)")                 
                    onClicked :  myMeshoptimizingSurfSmooth.setSmoothOptionBool(qsTr("useProgressiveBoxKriging"), checked)
                }
                CheckBox
                {
                    id: checkboxVisualizeBoxes       
                    Layout.row: 10
                    Layout.columnSpan : 2  
                    checked : true
                    text: "See selection boxes"         
                    onClicked :  contextVtkDisplay.optionVisualizeBoxes = checkboxVisualizeBoxes.checked
                    Component.onCompleted : checked = contextVtkDisplay.optionVisualizeBoxes
                    Connections
                    {
                        target: contextVtkDisplay
                        onOptionVisualizeBoxesChanged : checkboxVisualizeBoxes.checked = contextVtkDisplay.optionVisualizeBoxes
                    }
                }
            }
        } //rectSurfSmoothOpt
    }
    Component.onCompleted: {
        entityBrowser.treeModel.updateEntityList();
        entityBrowser.treeView.selection.selectSingleEntity("Skin");
        myMeshoptimizingSurfSmooth.metric = qsTr("Surface smoothing")
        myMeshoptimizingSurfSmooth.optionTaubinFIR = false
        myMeshoptimizingSurfSmooth.optionKrigBox = true
        // set default parameters 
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
        checkboxSkinNuggetByDistance.checked = true
        myMeshoptimizingSurfSmooth.setSmoothOptionBool(qsTr("computeSkinNuggetByDistanceToBone"), true)
        internalSkinNodeNuggetInput.enabled = false
        internalSkinNodeNuggetInput.text = qsTr("-100")
        myMeshoptimizingSurfSmooth.setSmoothOptionDouble(qsTr("nuggetForSkin"), -100)
        internalBoneNodeNuggetInput.text = qsTr("0")
        myMeshoptimizingSurfSmooth.setSmoothOptionDouble(qsTr("nuggetForBones"), 0)
        decimateControlPoints.checked = false
        myMeshoptimizingSurfSmooth.setSmoothOptionBool(qsTr("decimateControlPoints"), false)
        useProgressiveKriging.checked = true
        myMeshoptimizingSurfSmooth.setSmoothOptionBool(qsTr("useProgressiveBoxKriging"), true)
        adjustWindowSizeToContent();
        Connections
        {
            target: myMeshoptimizingSurfSmooth
            onOrigModelLoadedChanged : 
            {
                smoothByKrigingAction.enabled = Qt.binding(function(){ return  myMeshoptimizingSurfSmooth.origModelLoaded && context.hasModel })
			}
        }
    }

	Action{
		id: smoothByKrigingAction
		text : qsTr("Smooth by kriging")
	    shortcut : StandardKey.Refresh
		onTriggered :
        {
            myMeshoptimizingSurfSmooth.setEntitiesToProcess(entityBrowser.itemSelected)
            myModelValidator.text = context.getValidHistoryName("Transformation smooth by kriging")
            myModelValidator.open()
        }
    }

    ModelHistoryNameDialog{
        id: myModelValidator
        onAccepted : myMeshoptimizingSurfSmooth.smoothSurface(text)
    }
}
























