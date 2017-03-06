import QtQuick 2.3
import QtQuick.Controls 1.4
import QtQuick.Layouts 1.2
import Piper 1.0
import piper.meshOptimizing 1.0
import QtQml.Models 2.2

import VtkQuick 1.0


ModuleToolWindow 
{
    title: "Detect creases in surface mesh by comparing to baseline model"
    width : childrenRect.width + widthMargin
    height : childrenRect.height + heightMargin
    property MeshOptimizing myMeshoptimizingSurfSmooth

    ColumnLayout 
    {
        anchors.fill: parent
        anchors.margins : 10
        
        Button 
        {
            Layout.fillWidth : true
		    id: computeQuality
		    action : computeQualityAction
        }// Button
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
		    id: rectSurfDmgDet
            Layout.fillWidth: true
            Layout.fillHeight: true
            title: "Crease detection options"

            ColumnLayout
            {
                id: creaseDetOptions
                anchors.fill : parent
                anchors.margins : 10
                EntityTreeBrowser
                {
                    id: entityBrowser
                    defaultEntity: "Skin"
                    treeViewTitle: "Choose entities to process"
                }
                LabeledSlider
                {
                    id: dihedralAngleSlider
                    sliderMaxValue: 90
                    sliderMinValue: 0.0
                    sliderStep: 0.5
                    sliderText : "Dihedral angle threshold: "
                    onSliderValueModified : 
                    {
                        if (myMeshoptimizingSurfSmooth)
                        {
    				        myMeshoptimizingSurfSmooth.setThreshold(qsTr("diAngleThreshold"), sliderValue)
    				        myMeshoptimizingSurfSmooth.resetQualityStatus()
                        }
                    }
                } 
                LabeledSlider
                {
                    id: clusterSizeSlider
                    sliderText : "Cluster percentage: "
                    onSliderValueModified : 
                    {
                        if (myMeshoptimizingSurfSmooth)
                        {
                            myMeshoptimizingSurfSmooth.setThreshold(qsTr("clusterSizePerc"), sliderValue)
                            myMeshoptimizingSurfSmooth.resetQualityStatus()
                        }
                    }
                } 
                CheckBox
                {
                    Layout.fillWidth: true
                    Layout.fillHeight : true
                    id: checkboxGenBoxesAndSelect
                    text : qsTr("Generate boxes around selected elements and select points within them")
                    //apparently tooltips are not supported by all components in qt and some workaround (own implementation of tooltips using mouse events) has to be used....
                    //tooltip : qsTr("Will switch from skin to full mesh visualization.")
                    onClicked : myMeshoptimizingSurfSmooth.optionGenerateBoxesAndSelect = checkboxGenBoxesAndSelect.checked
                    Component.onCompleted : checked = false
                    Connections
                    {
                        target: myMeshoptimizingSurfSmooth
                        onOptionGenerateBoxesAndSelectChanged : checkboxGenBoxesAndSelect.checked = myMeshoptimizingSurfSmooth.optionGenerateBoxesAndSelect
                    }
                }
                CheckBox
                {
                    Layout.fillWidth: true
                    Layout.fillHeight : true
                    id: checkboxMergeBoxes
                    text : qsTr("Merge generated boxes that are overlapping each other")
                    //apparently tooltips are not supported by all components in qt and some workaround (own implementation of tooltips using mouse events) has to be used....
                    //tooltip : qsTr("Will switch from skin to full mesh visualization.")
                    onClicked : myMeshoptimizingSurfSmooth.optionMergeBoxes = checkboxMergeBoxes.checked
                    Component.onCompleted : checked = false
                    Connections
                    {
                        target: myMeshoptimizingSurfSmooth
                        onOptionGenerateBoxesAndSelectChanged : checkboxMergeBoxes.checked = myMeshoptimizingSurfSmooth.optionMergeBoxes
                    }
                }
            }
         } //rectSurfDmg
        GroupBox
        {
            Layout.fillWidth: true
            id: rectVisOptions
            title:"Visualization options"

            ColumnLayout
            {
                anchors.margins: 10
                anchors.left : parent.left
                anchors.right : parent.right
                Layout.fillWidth: true
                Layout.fillHeight : true
                CheckBox
                {
                    id: checkboxVisualizeBoxes
                    Layout.fillWidth: true
                    Layout.fillHeight : true    
                    text : qsTr("See selection boxes")                 
                    onClicked :  contextVtkDisplay.optionVisualizeBoxes = checkboxVisualizeBoxes.checked
                    Component.onCompleted : checked =  contextVtkDisplay.optionVisualizeBoxes
                    Connections
                    {
                        target: contextVtkDisplay
                        onOptionVisualizeBoxesChanged : checkboxVisualizeBoxes.checked = contextVtkDisplay.optionVisualizeBoxes
                    }
                }
            }
        }
    }
    Component.onCompleted: {
        myMeshoptimizingSurfSmooth.metric = qsTr("Crease detection");
        adjustWindowSizeToContent();
        entityBrowser.treeModel.updateEntityList();
        entityBrowser.treeView.selection.selectSingleEntity("Skin");
        Connections
        {
            target: myMeshoptimizingSurfSmooth
            onQualityStatusChanged :
            {
                dihedralAngleSlider.sliderValue = Qt.binding(function(){ return  myMeshoptimizingSurfSmooth.getThreshold(qsTr("diAngleThreshold")) })
                clusterSizeSlider.sliderValue = Qt.binding(function(){ return  myMeshoptimizingSurfSmooth.getThreshold(qsTr("clusterSizePerc")) })
            }
            onOrigModelLoadedChanged : 
            {
                computeQualityAction.enabled = Qt.binding(function(){ return  myMeshoptimizingSurfSmooth.origModelLoaded && context.hasModel})
			}
        }
    }

    Action 
    {
        id: computeQualityAction
        text: qsTr("Compute Quality")
        shortcut: StandardKey.Refresh
        onTriggered: 
        {
            myMeshoptimizingSurfSmooth.setEntitiesToProcess(entityBrowser.itemSelected)
            myMeshoptimizingSurfSmooth.computeQuality()
        }
    }
}
























