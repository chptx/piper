import QtQuick 2.3
import QtQuick.Controls 1.4
import QtQuick.Layouts 1.2
import QtQuick.Dialogs 1.1
import Piper 1.0
import piper.meshOptimizing 1.0

import VtkQuick 1.0


ModuleToolWindow 
{
    title: "Surface smoothing"
    width : childrenRect.width + 20
    height : childrenRect.height + 20
    property MeshOptimizing myMeshoptimizingSurfSmooth

    ColumnLayout 
    {
        anchors.fill: parent
        anchors.margins : 10

        Button
        {
            id: smoothSurface
            Layout.fillWidth : true
            action : smoothMeshAction
        } // Button
        GroupBox
        {
		    id: rectSurfSmoothOpt
		    title: "Surface smoothing options"
            Layout.fillWidth: true

            ColumnLayout
            {
                id: smoothOptions
                anchors.left : parent.left
                anchors.right : parent.right
                Layout.fillWidth: true
                EntityTreeBrowser
                {
                    id: entityBrowser
                    selectMode:SelectionMode.SingleSelection 
                    defaultEntity: "Skin"
                    treeViewTitle: "Choose entity to process"
                    Connections{
                        target: entityBrowser.treeView.selection
                        onCurrentChanged : 
                        {
                            var validEntity = current
                            var list = entityBrowser.treeModel.model.getLeafIndexes(validEntity)
                            while (list.length > 0) // if it is not a leaf, get the first leaf child - only that can be a single valid entity
                            {
                                validEntity = list[0]
                                list = entityBrowser.treeModel.model.getLeafIndexes(validEntity)
                            }
                            myMeshoptimizingSurfSmooth.entityToProcess = entityBrowser.treeView.selection.model.data(validEntity);
                        }
                    }
                }
                RowLayout
                {
                    Layout.fillWidth: true
                    Layout.fillHeight : true
    	            Text
                    {
    		            id: noOfIterations
    		            text : qsTr("Number of iterations: ")
    		            fontSizeMode : Text.Fit;
                        minimumPixelSize: 9;
    		            horizontalAlignment : Text.AlignLeft
    	            }
                    TextField
                    {
    		            id: noOfIterationsInput
                        inputMask : qsTr("999")
    		            font.pointSize : 9
    		            horizontalAlignment : Text.AlignRight
                        onEditingFinished: {
                            myMeshoptimizingSurfSmooth.setSmoothOptionInt(sTr("numberOfIterations"), parseInt(text, 10)) // the 10 specifies it is a decadic number
                        }
    	            }
                }
                LabeledSlider
                {
                    id: passBand
                    sliderMaxValue: 2.0
                    sliderMinValue: 0.0
                    sliderStep: 0.01
                    sliderText: "Pass band value: "
    		        onSliderValueModified : if (myMeshoptimizingSurfSmooth) myMeshoptimizingSurfSmooth.setSmoothOptionDouble(qsTr("passBandValue"), sliderValue)
                } 
                CheckBox
                {
                    Layout.fillWidth: true
                    Layout.fillHeight : true
                    id: optionSmoothSelected
                    text : qsTr("Smooth only selected")
                    onClicked : myMeshoptimizingSurfSmooth.setSmoothOptionBool(qsTr("smoothSelectedOnly"), checked)
                }
            }
        } //rectSurfSmoothOpt
    }
    Component.onCompleted: {
        entityBrowser.treeModel.updateEntityList();
        entityBrowser.treeView.selection.selectSingleEntity("Skin");
        myMeshoptimizingSurfSmooth.metric = qsTr("Surface smoothing")
        myMeshoptimizingSurfSmooth.optionTaubinFIR = true
        myMeshoptimizingSurfSmooth.optionKrigBox = false
        // set the default parameters
        optionSmoothSelected.checked = true
        myMeshoptimizingSurfSmooth.setSmoothOptionBool(qsTr("smoothSelectedOnly"), true)
        passBand.sliderValue = 0.1
        myMeshoptimizingSurfSmooth.setSmoothOptionDouble(qsTr("passBandValue"), 0.1)
        noOfIterationsInput.text = qsTr("20")
        myMeshoptimizingSurfSmooth.setSmoothOptionInt(qsTr("numberOfIterations"), 20)
        adjustWindowSizeToContent(20, 20)
    }

	Action{
		id: smoothMeshAction
		text : qsTr("Smooth surface")
	    shortcut : StandardKey.Refresh
        enabled: context.hasModel
        onTriggered : myModelValidator.open()
	}

    ModelHistoryNameDialog{
        id: myModelValidator
        onAccepted : myMeshoptimizingSurfSmooth.smoothSurface(text)
        Component.onCompleted : text = context.getValidHistoryName("Skin smooth - Taubin FIR")
    }

}
























