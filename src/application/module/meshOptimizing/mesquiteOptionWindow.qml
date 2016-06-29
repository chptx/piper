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
    property MeshOptimizing myMeshoptimizingMes

    ColumnLayout {
        id: mainLayout
        anchors.fill: parent
        anchors.margins : 10

        Button 
        {
            id: computeQuality
		    action : computeQualityAction
            Layout.fillWidth: true
            Layout.fillHeight : true
        }// Button

        Rectangle
        {
            id: rectMES
            border.color: "black"
            implicitWidth : childrenRect.width + 20
            implicitHeight : childrenRect.height + 20
            Layout.fillWidth: true
            Layout.fillHeight : true
                    
            ColumnLayout
            {
                anchors.left : parent.left
                anchors.margins: 10
                anchors.right : parent.right
                Layout.fillWidth : true
                Layout.fillHeight : true
                RowLayout
                {
                    Layout.fillWidth: true
                    Layout.fillHeight : true
                    Text
                    {
                        Layout.fillWidth: true
                        Layout.fillHeight : true
                        id: thresholdmetricMes
                        text : qsTr("Mean Ratio Threshold: ")
                        minimumPixelSize: 9;
                        horizontalAlignment: Text.AlignLeft
                    }
                    TextInput
                    {
                        Layout.fillWidth: true
                        Layout.fillHeight : true
                        id: thresholdmeanratio
                        text : mesmeanratio.value.toPrecision(5)
                        font.pointSize : 9
                        horizontalAlignment : Text.AlignRight
                    }
                }
                Slider 
                {
                    id: mesmeanratio
                    Layout.fillWidth: true
                    Layout.fillHeight : true
                    stepSize: 0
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
                CheckBox
                {
                    id: optioninverted
                    Layout.fillWidth: true
                    Layout.fillHeight : true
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
                    Layout.fillWidth: true
                    Layout.fillHeight : true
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
    }
    Component.onCompleted: {
        myMeshoptimizingMes.metric = qsTr("Mesquite")
        width = thresholdmetricMes.contentWidth + 100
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
























