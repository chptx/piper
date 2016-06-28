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
    title: "Surface smoothing Options"
    Layout.fillWidth: true
    property MeshOptimizing myMeshoptimizingSurfSmooth
    minimumWidth: 500
    minimumHeight: 330

    Rectangle
    {
		id: rectSurfDmgDet
		border.color : "black"
		//anchors.top : parent.bottom
		anchors.topMargin : 10
		anchors.right : parent.right
		anchors.rightMargin : 5
		anchors.left : parent.left
		anchors.leftMargin : 5
        implicitWidth:500
        implicitHeight:160
        Component.onCompleted: myMeshoptimizing.metric=qsTr("Surface smoothing") 
        
		Connections
        {
			target: myMeshoptimizing
			onQualityStatusChanged : 
            {
				if (myMeshoptimizing.metric===qsTr("Surface smoothing")) 
                {
					diAngleThresholdSlider.value = myMeshoptimizing.getThreshold(qsTr("diAngleThreshold"))
					clusterSizePercSlider.value = myMeshoptimizing.getThreshold(qsTr("clusterSizePerc"))
				}
			}
		}
        
        Text
        {
            id: damageDetectorOptions
            text : qsTr("Skin damage detection options")
            font.pointSize : 12
            width : rectSurfDmgDet.width
            horizontalAlignment : Text.AlignHCenter
            anchors.top : rectSurfDmgDet.top
            anchors.topMargin : 10
        }
    	Text
        {
    		id: thresholdmetricDiAngle
    		text : qsTr("Dihedral angle threshold: ")
    		font.pointSize : 9
    		horizontalAlignment : Text.AlignLeft
    		width : 2 * rectSurfDmgDet.width / 3
            anchors.top : damageDetectorOptions.bottom
    		anchors.topMargin : 10
    		anchors.left : rectSurfDmgDet.left
    		anchors.leftMargin : 10
    	}
    	TextInput
        {
    		id: thresholdmetricDiAngleInput
    		text : diAngleThresholdSlider.value.toPrecision(5)
    		font.pointSize : 9
    		width : parent.width
            anchors.top : damageDetectorOptions.bottom
    		anchors.topMargin : 10
    		anchors.right : rectSurfDmgDet.right
    		anchors.rightMargin : 10
    		anchors.left : thresholdmetricDiAngle.right
    		anchors.leftMargin : 10
    		horizontalAlignment : Text.AlignHCenter
    	}
    	Text
        {
    		id: thresholdmetricClusterSize
    		text : qsTr("Cluster Percentage: ")
    		font.pointSize : 9
    		horizontalAlignment : Text.AlignLeft
    		width : 2 * rectSurfDmgDet.width / 3
    		anchors.top : diAngleThresholdSlider.bottom
    		anchors.topMargin : 10
    		anchors.left : rectSurfDmgDet.left
    		anchors.leftMargin : 10
    	}
    	TextInput
        {
    		id: thresholdmetricClusterSizeInput
    		text : clusterSizePercSlider.value.toPrecision(5)
    		font.pointSize : 9
    		width : parent.width
    		anchors.top : diAngleThresholdSlider.bottom
    		anchors.topMargin : 10
    		anchors.right : rectSurfDmgDet.right
    		anchors.rightMargin : 10
    		anchors.left : thresholdmetricDiAngle.right
    		anchors.leftMargin : 10
    		horizontalAlignment : Text.AlignHCenter
    	}
    	Slider
        {
    		id: diAngleThresholdSlider
    		stepSize : 0.5
    		anchors.top : thresholdmetricDiAngle.bottom
    		anchors.topMargin : 10
    		anchors.right : rectSurfDmgDet.right
    		anchors.rightMargin : 10
    		anchors.left : rectSurfDmgDet.left
    		anchors.leftMargin : 10
    		maximumValue : 90
    		minimumValue : 0.0
    		//value: 0.15
    		updateValueWhileDragging : true
    		onPressedChanged : 
            {
    			if (pressed == false) 
                {
    				myMeshoptimizing.setThreshold(qsTr("diAngleThreshold"), value)
    				//myMeshoptimizing.resetQualityStatus()
                   myMeshoptimizing.computeQuality()
    			}
    		}
    	}
    	Slider
        {
    		id: clusterSizePercSlider
    		stepSize : 0.01
    		anchors.top : thresholdmetricClusterSize.bottom
    		anchors.topMargin : 10
    		anchors.right : rectSurfDmgDet.right
    		anchors.rightMargin : 10
    		anchors.left : rectSurfDmgDet.left
    		anchors.leftMargin : 10
    		maximumValue : 1.0
    		minimumValue : 0.0
    		//value: 0.15
    		updateValueWhileDragging : true
    		onPressedChanged : 
            {
    			if (pressed == false)
                {
    				myMeshoptimizing.setThreshold(qsTr("clusterSizePerc"), value)
    				myMeshoptimizing.resetQualityStatus()
    			}
    		}
    	}
	}
    Rectangle
    {
        id: rectVisOptions
        border.color : "black"
        anchors.top: rectSurfDmgDet.bottom
		anchors.topMargin : 10
		anchors.right : parent.right
		anchors.rightMargin : 5
		anchors.left : parent.left
		anchors.leftMargin : 5
        implicitWidth:500
        implicitHeight:160
        Connections
        {
            target: myMeshoptimizing
            onQualityStatusChanged : 
            {
                if (myMeshoptimizing.metric === qsTr("Surface smoothing")) 
                {
                    rectVisOptions.visible = true
                    optionVisualizeBoxes.checked = myMeshoptimizing.optionVisualizeBoxes
                    optionVisualizeBoxSelection.checked = myMeshoptimizing.optionVisualizeBoxSelection
                    optionVisualizeSkinOnly.checked = myMeshoptimizing.optionVisualizeSkinOnly
                }
                else 
                {
                    rectVisOptions.visible = false
                }
            }
        }
        Text
        {
            id: visualizationOptions
            text : qsTr("Visualization options")
            font.pointSize : 12
            width : rectVisOptions.width
            horizontalAlignment : Text.AlignHCenter
            anchors.top : rectVisOptions.top
            anchors.topMargin : 10
            //anchors.leftMargin : 20
        }
        CheckBox
        {
            id: optionVisualizeBoxes
            anchors.top : visualizationOptions.bottom
            anchors.topMargin : 10
            anchors.right : rectVisOptions.right
            anchors.rightMargin : 10
            anchors.left : rectVisOptions.left
            anchors.leftMargin : 10
            text : qsTr("See bounding boxes of damaged areas")
            onClicked : myMeshoptimizing.optionVisualizeBoxes = checked
            Component.onCompleted : checked = myMeshoptimizing.optionVisualizeBoxes
            Connections
            {
                target: myMeshoptimizing
                onOptionVisualizeBoxesChanged : optionVisualizeBoxes.checked = myMeshoptimizing.optionVisualizeBoxes
            }
        }
        CheckBox
        {
            id: optionVisualizeBoxSelection
            anchors.top : optionVisualizeBoxes.bottom
            anchors.topMargin : 10
            anchors.right : rectVisOptions.right
            anchors.rightMargin : 10
            anchors.left : rectVisOptions.left
            anchors.leftMargin : 10
            text : qsTr("See selection by boxes instead of by damage detector")
            //apparently tooltips are not supported by all components in qt and some workaround (own implementation of tooltips using mouse events) has to be used....
            //tooltip : qsTr("Warning - ~10s might be needed to setup the visualization if you want to see the selection by bounding boxes. This option visualizes all nodes selected in the mesh by bounding boxes. If it is turned off, elements of the skin evaluated as damaged are instead visualized.")
            onClicked :  myMeshoptimizing.optionVisualizeBoxSelection = checked
            Component.onCompleted : checked = myMeshoptimizing.optionVisualizeBoxSelection
            Connections
            {
                target: myMeshoptimizing
                onOptionVisualizeBoxSelectionChanged : 
                {
                    optionVisualizeBoxSelection.checked = myMeshoptimizing.optionVisualizeBoxSelection
                }
            }
        }
        CheckBox
        {
            id: optionVisualizeSkinOnly
            anchors.top : optionVisualizeBoxSelection.bottom
            anchors.topMargin : 10
            anchors.right : rectVisOptions.right
            anchors.rightMargin : 10
            anchors.left : rectVisOptions.left
            anchors.leftMargin : 10
            text : qsTr("See skin only instead of whole mesh")
            // apparently tooltips are not supported by all components in qt and some workaround (own implementation of tooltips using mouse events) has to be used....
            // tooltip : qsTr("Only skin will be visualized, with the damaged elements colored in red. Note that if you want to visualize the vertices selected by bounding boxes of the damage, the whole model (and not only the skin) must be visualized. And on the other hand, skin damaged is not visualized on the whole model - only on the simplified skin model.")
            onClicked : myMeshoptimizing.optionVisualizeSkinOnly = checked
            Component.onCompleted : checked = myMeshoptimizing.optionVisualizeSkinOnly
            Connections
            {
                target: myMeshoptimizing
                onOptionVisualizeSkinOnlyChanged : 
                {
                    optionVisualizeSkinOnly.checked = myMeshoptimizing.optionVisualizeSkinOnly
                }
            }
        }
    }
    MeshOptimizing 
    {
        id: myMeshoptimizing
    }
}
























