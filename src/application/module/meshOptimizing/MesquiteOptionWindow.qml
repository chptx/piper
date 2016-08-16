import QtQuick 2.3
import QtQuick.Controls 1.4
import QtQuick.Layouts 1.2
import Piper 1.0
import piper.meshOptimizing 1.0

import piper.Check 1.0
import VtkQuick 1.0

ModuleToolWindow
{
    title: "Mesquite Options"
    property MeshOptimizing myMeshoptimizingMes
    width : childrenRect.width + 20
    height : childrenRect.height + 20

    ColumnLayout {
        id: mainLayout
        anchors.fill: parent
        anchors.margins : 10

        
        Button 
        {
            id: computeQuality
		    action : computeQualityAction
            Layout.fillWidth: true
        }// Button
        GroupBox
        {
            title: "Compare with baseline model"
            Layout.fillWidth: true
            Layout.fillHeight : true
            ColumnLayout
            {
                CheckBox
                {
                    id: checkboxRelative
                    checked: myMeshoptimizingMes.optionQualUseBase
                    onClicked : myMeshoptimizingMes.optionQualUseBase = checked
                    text: "Use relative quality - difference between this and baseline model"

                }
                BaseModelSelectGroupBox
                {
                    enabled: checkboxRelative.checked
                    Layout.fillWidth: true
                    myMeshoptimizing: myMeshoptimizingMes
                    onBaseModelChanged:
                    {
                        adjustWindowSizeToContent(20, 20)
                    }
                }
            }
        }
        GroupBox
        {
            id: rectMES
            title: "Options"
            Layout.fillWidth: true
            Layout.fillHeight : true
            enabled: !checkboxRelative.checked || myMeshoptimizingMes.origModelLoaded
            ColumnLayout
            {
                anchors.left : parent.left
                anchors.margins: 10
                anchors.right : parent.right
                Layout.fillWidth : true
                Layout.fillHeight : true
                LabeledSlider
                {
                    id: meanRatioSlider
                    sliderStep: 0
                    sliderText : "Mean Ratio Threshold: "
                    enabled: myMeshoptimizingMes.qualityStatus
                    onSliderValueModified : 
                    {
                            myMeshoptimizingMes.setThreshold(qsTr("meanratio"), sliderValue)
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
                    onClicked: myMeshoptimizingMes.optionElementMeanRatio = checked
                    Component.onCompleted: checked = myMeshoptimizingMes.optionElementMeanRatio
                    Connections 
                    {
                        target: myMeshoptimizingMes
                        onOptionElementMeanRatioChanged: optionmeanratio.checked = myMeshoptimizingMes.optionElementMeanRatio
                    }
                }
                CheckBox
                {
                    checked : myMeshoptimizingMes.optionMesqSelectLowQuality
                    onClicked: myMeshoptimizingMes.optionMesqSelectLowQuality = checked
                    text: qsTr("Select elements below threshold")
                }
            }
        }//rectMES
    }
    Connections 
    {
        target: myMeshoptimizingMes
        onQualityStatusChanged:
        {
            if (myMeshoptimizing.metric===qsTr("Mesquite") && myMeshoptimizingMes.qualityStatus) 
            {
                meanRatioSlider.sliderMaxValue = myMeshoptimizingMes.getMaxMetricValue(qsTr("meanratio"))
                meanRatioSlider.sliderMinValue = myMeshoptimizingMes.getMinMetricValue(qsTr("meanratio"))
                meanRatioSlider.sliderValue = myMeshoptimizingMes.getThreshold(qsTr("meanratio"))
            }
            //meanrationafter.visible = myMeshoptimizingMes.optimStatus
            //invafter.visible = myMeshoptimizingMes.optimStatus
        }
    }
    Component.onCompleted: {
        myMeshoptimizingMes.metric = qsTr("Mesquite")
        adjustWindowSizeToContent(20, 20)
    }

    Action 
    {
        id: computeQualityAction
        text: qsTr("Compute Quality")
        shortcut: StandardKey.Refresh
        onTriggered: myMeshoptimizingMes.computeQuality()
    }
}
