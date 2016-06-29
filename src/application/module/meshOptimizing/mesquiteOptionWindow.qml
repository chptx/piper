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
    title: "Mesquite Options"
    Layout.fillWidth: true
    property MeshOptimizing myMeshoptimizingMes
    minimumWidth: 230
    minimumHeight: 200

    Button 
    {
		id: computeQuality
		anchors.topMargin : 10
		action : computeQualityAction
    }// Button

    Rectangle
    {
        id: rectMES
        border.color: "black"
        anchors.top : computeQuality.bottom
        anchors.topMargin : 10
        anchors.right : parent.right
        anchors.rightMargin : 10
        anchors.left : parent.left
        anchors.leftMargin : 10
        implicitWidth:220
        implicitHeight:150
                                        
        Text 
        {
            id: thresholdmetricMes
            text: qsTr("Mean Ratio Threshold: ")
            font.pointSize: 9
            horizontalAlignment: Text.AlignLeft
            anchors.top: rectMES.top
            anchors.topMargin: 20
            anchors.left: rectMES.left
            anchors.leftMargin: 20
        }
       
        TextInput 
        {
            id: thresholdmeanratio
            text:mesmeanratio.value.toPrecision(5)
            font.pointSize: 9
            width: rectMES.width
            anchors.top: thresholdmetricMes.bottom
            anchors.topMargin: 10
            anchors.left: rectMES.left
            anchors.leftMargin: 40
            //horizontalAlignment: Text.AlignHCenter
        }
        Slider 
        {
            id: mesmeanratio
            stepSize: 0
            //tickmarksEnabled: true
            anchors.top: thresholdmeanratio.bottom
            anchors.topMargin: 10
            anchors.left: rectMES.left
            anchors.leftMargin: 10
            anchors.right : rectMES.right
            anchors.rightMargin : 10
            maximumValue: 1.0
            minimumValue: 0.0
            //value: 0.15
            updateValueWhileDragging: true
            onPressedChanged: 
            {
                if (pressed==false) 
                {
                    myMeshoptimizingMes.setThreshold(qsTr("meanratio"),value)
                    myMeshoptimizingMes.computeQuality()
                }
            }
        }
        Column 
        {
            anchors.top: mesmeanratio.bottom
            anchors.topMargin: 10
            anchors.left: rectMES.left
            anchors.leftMargin: 20
            id: mesoptionoptim
            CheckBox
            {
                id: optioninverted
                text: qsTr("Remove inverted elements")
                onClicked: myMeshoptimizingMes.optionElementInv=checked
                Component.onCompleted: checked = myMeshoptimizingMes.optionElementInv
                Connections 
                {
                    target: myMeshoptimizingMes
                    onOptionElementInvChanged: optioninverted.checked = myMeshoptimizingMes.optionElementInv
                }
            }

            CheckBox 
            {
                id: optionmeanratio
                text: qsTr("Improve mean ratio")
                onClicked: myMeshoptimizingMes.optionElementMeanRatio=checked
                Component.onCompleted: checked = myMeshoptimizingMes.optionElementMeanRatio
                Connections 
                {
                    target: myMeshoptimizingMes
                    onOptionElementMeanRatioChanged: optionmeanratio.checked = myMeshoptimizingMes.optionElementMeanRatio
                }
            }
        }
    }//rectMES
    Component.onCompleted: {
        myMeshoptimizingMes.metric = qsTr("Mesquite")
        Connections 
        {
            target: myMeshoptimizingMes
            onQualityStatusChanged: 
            {
                if (myMeshoptimizingMes.qualityStatus) 
                {
                    mesmeanratio.maximumValue = Qt.binding(function(){ return   myMeshoptimizingMes.getMaxMetricValue(qsTr("meanratio")) } )
                    mesmeanratio.minimumValue = Qt.binding(function(){ return  myMeshoptimizingMes.getMinMetricValue(qsTr("meanratio")) } )
                    mesmeanratio.value = Qt.binding(function(){ return  myMeshoptimizingMes.getThreshold(qsTr("meanratio")) } )
                }
                //meanrationafter.visible = myMeshoptimizingMes.optimStatus
                //invafter.visible = myMeshoptimizingMes.optimStatus
            }
            onOptimStatusChanged:
            {
                //meanrationafter.visible = myMeshoptimizingMes.optimStatus
                //invafter.visible = myMeshoptimizingMes.optimStatus
            }
        }
    }

    
    Action 
    {
        id: computeQualityAction
        text: qsTr("Compute Quality")
        shortcut: StandardKey.Refresh
        onTriggered: myMeshoptimizingMes.computeQuality()
    }
}
























