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
    id: mesquiteWindow
    
    Rectangle
    {
        id: rectMES
        border.color: "black"
        Layout.fillHeight: true
        Layout.fillWidth: true
        implicitWidth:220
        implicitHeight:150
        
        Component.onCompleted: myMeshoptimizingMes.metric=qsTr("Mesquite") 
     
        Connections 
        {
            target: myMeshoptimizingMes
            onQualityStatusChanged: 
            {
                if (myMeshoptimizingMes.metric===qsTr("Mesquite")) 
                {
                    //rectMES.visible = myMeshoptimizingMes.qualityStatus
                    if (myMeshoptimizingMes.qualityStatus) 
                    {
                        mesmeanratio.maximumValue=myMeshoptimizingMes.getMaxMetricValue(qsTr("meanratio"))
                        mesmeanratio.minimumValue=myMeshoptimizingMes.getMinMetricValue(qsTr("meanratio"))
                        mesmeanratio.value=myMeshoptimizingMes.getThreshold(qsTr("meanratio"))
                    }
                    myMeshoptimizingMes.meanrationafter.visible = myMeshoptimizingMes.optimStatus
                    invafter.visible = myMeshoptimizingMes.optimStatus
                }
                else 
                {
                    rectMES.visible = false
                }
            }
        }
        Connections 
        {
            target: myMeshoptimizingMes
            onOptimStatusChanged: 
            {
                myMeshoptimizingMes.meanrationafter.visible = myMeshoptimizingMes.optimStatus
                invafter.visible = myMeshoptimizingMes.optimStatus
            }
        }
                 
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
    MeshOptimizing 
    {
        id: myMeshoptimizingMes
    }
}
























