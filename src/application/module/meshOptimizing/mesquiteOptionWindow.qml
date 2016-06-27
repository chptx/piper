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

    
    Rectangle
    {
        id: rectMES
        border.color: "black"
        Layout.fillHeight: true
        Layout.fillWidth: true
        implicitWidth:220
        implicitHeight:150
        
        Component.onCompleted: myMeshoptimizing.metric=qsTr("Mesquite") 
     
        Connections 
        {
            target: myMeshoptimizing
            onQualityStatusChanged: 
            {
                if (myMeshoptimizing.metric===qsTr("Mesquite")) 
                {
                    //rectMES.visible = myMeshoptimizing.qualityStatus
                    if (myMeshoptimizing.qualityStatus) 
                    {
                        mesmeanratio.maximumValue=myMeshoptimizing.getMaxMetricValue(qsTr("meanratio"))
                        mesmeanratio.minimumValue=myMeshoptimizing.getMinMetricValue(qsTr("meanratio"))
                        mesmeanratio.value=myMeshoptimizing.getThreshold(qsTr("meanratio"))
                    }
                    meanrationafter.visible = myMeshoptimizing.optimStatus
                    invafter.visible = myMeshoptimizing.optimStatus
                }
                else 
                {
                    rectMES.visible = false
                }
            }
        }
        Connections 
        {
            target: myMeshoptimizing
            onOptimStatusChanged: 
            {
                meanrationafter.visible = myMeshoptimizing.optimStatus
                invafter.visible = myMeshoptimizing.optimStatus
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
                    myMeshoptimizing.setThreshold(qsTr("meanratio"),value)
                    myMeshoptimizing.computeQuality()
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
                onClicked: myMeshoptimizing.optionElementInv=checked
                Component.onCompleted: checked = myMeshoptimizing.optionElementInv
                Connections 
                {
                    target: myMeshoptimizing
                    onOptionElementInvChanged: optioninverted.checked = myMeshoptimizing.optionElementInv
                }
            }

            CheckBox 
            {
                id: optionmeanratio
                text: qsTr("Improve mean ratio")
                onClicked: myMeshoptimizing.optionElementMeanRatio=checked
                Component.onCompleted: checked = myMeshoptimizing.optionElementMeanRatio
                Connections 
                {
                    target: myMeshoptimizing
                    onOptionElementMeanRatioChanged: optionmeanratio.checked = myMeshoptimizing.optionElementMeanRatio
                }
            }
        }
    }//rectMES
    MeshOptimizing 
    {
        id: myMeshoptimizing
    }
}
























