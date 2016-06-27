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
    id: surfaceSmoothWin
    
    Rectangle
    {
		id: rectSurfDmgDet
		border.color : "black"
		anchors.top : loadOriginalMesh.bottom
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
    MeshOptimizing 
    {
        id: myMeshoptimizing
    }
}
























