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
    title: "Surface smoothing"
    width : childrenRect.width + 20
    height : childrenRect.height + 20
    property MeshOptimizing myMeshoptimizingSurfSmooth

    ColumnLayout 
    {
        anchors.fill: parent
        anchors.margins : 10

        RowLayout
        {
            id: buttonsLayout
            Layout.fillWidth: true
            Button{
                Layout.fillWidth : true
                id: smoothSurface
                action : smoothMeshAction
            } // Button
        }
        Rectangle
        {
		    id: rectSurfSmoothOpt
		    border.color : "black"
            anchors.top : buttonsLayout.bottom
            anchors.topMargin : 10
            implicitWidth : childrenRect.width + 20
            implicitHeight : childrenRect.height + 20
            Layout.fillWidth: true

            ColumnLayout
            {
                id: smoothOptions
                anchors.left : parent.left
                anchors.leftMargin : 10
                anchors.rightMargin : 10
                anchors.right : parent.right
                Layout.fillWidth: true
                Text
                {
                    Layout.fillWidth: true
                    Layout.fillHeight : true
                    text : qsTr("Surface smoothing options")
                    fontSizeMode : Text.Fit
                    font.weight: Font.Bold
                    minimumPixelSize: 11
                    horizontalAlignment : Text.AlignHCenter
                }
                ListModel
                {
                    id:listModel
                }
                TableView
                {
                    id: tableView
                    Layout.minimumHeight: 100
                    Layout.fillHeight: true
                    Layout.fillWidth: true
                    clip: true
                    focus: false
                    headerVisible:true
                    selectionMode:SelectionMode.SingleSelection 
                    model: listModel
                    TableViewColumn
                    {
                        role: "role"
                        title: "Choose entity to process"
                    }
                    onModelChanged : {
                        if (tableView.rowCount > 0)
                        {
                            var defaultEntityIndex = 0;

                            for (var i = 0; i < tableView.rowCount; i++)
                            {
                                if (tableView.model.get(i).role === qsTr("Skin"))
                                    defaultEntityIndex = i;
                            }
                            tableView.currentRow = defaultEntityIndex
                            tableView.selection.select(defaultEntityIndex)
                            tableView.focus = true
                        }
                    }
                    Connections{
                        target: tableView.selection
                        onSelectionChanged : {
                            if (tableView.currentRow >= 0)
                                myMeshoptimizingSurfSmooth.entityToProcess = listModel.get(tableView.currentRow).role;
                        }
                    }
                }
                function initList()
                {
                    listModel.clear();
                    var vals = contextMetaManager.getEntityList();
                    for(var i =0; i<vals.length; i++)
                    {
                        listModel.append({role: vals[i]});
                    }
                    tableView.model = listModel
                    listModel.dataChanged(0, vals.length - 1);
                }
                Component.onCompleted:
                {
                    smoothOptions.initList();
                }
                Connections{
                    target: context
                    onModelChanged : {
                        smoothOptions.initList();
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
                RowLayout
                {
                    Layout.fillWidth: true
                    Layout.fillHeight : true
    	            Text
                    {
    		            id: passBandValue
                        text : qsTr("Pass band value: ")
                        fontSizeMode : Text.Fit;
    		            font.pointSize : 9
    		            horizontalAlignment : Text.AlignLeft
    	            }
    	            TextInput
                    {
    		            id: passBandValueInput
    		            text : passBandValueSlider.value.toPrecision(5)
    		            font.pointSize : 9
    		            horizontalAlignment : Text.AlignRight
    	            }
                }
    	        Slider
                {
                    Layout.fillWidth: true
                    Layout.fillHeight : true
    		        id: passBandValueSlider
    		        stepSize : 0.01
    		        maximumValue : 2.0
    		        minimumValue : 0.0
    		        //value: 0.15
    		        updateValueWhileDragging : true
    		        onPressedChanged : 
                    {
    			        if (pressed == false)
                        {
                            myMeshoptimizingSurfSmooth.setSmoothOptionDouble(sTr("passBandValue"), value)
    			        }
    		        }
    	        }                
                CheckBox
                {
                    Layout.fillWidth: true
                    Layout.fillHeight : true
                    id: optionSmoothSelected
                    text : qsTr("Smooth only selected")
                    onClicked : myMeshoptimizingSurfSmooth.setSmoothOptionBool(qsTr("smoothSelectedOnly"), checked)
                    Connections
                    {
                        target: myMeshoptimizingSurfSmooth
                        onOptionGenerateBoxesChanged : optionSmoothSelected.checked = myMeshoptimizingSurfSmooth.optionSmoothSelectedOnly
                    }
                }
            }
        } //rectSurfSmoothOpt
    }
    Component.onCompleted: {
        myMeshoptimizingSurfSmooth.metric = qsTr("Surface smoothing")
        myMeshoptimizingSurfSmooth.optionTaubinFIR = true
        myMeshoptimizingSurfSmooth.optionKrigBox = false
        // set the default parameters
        optionSmoothSelected.checked = true
        myMeshoptimizingSurfSmooth.setSmoothOptionBool(qsTr("smoothSelectedOnly"), true)
        passBandValueSlider.value = 0.1
        myMeshoptimizingSurfSmooth.setSmoothOptionDouble(qsTr("passBandValue"), 0.1)
        noOfIterationsInput.text = qsTr("20")
        myMeshoptimizingSurfSmooth.setSmoothOptionInt(qsTr("numberOfIterations"), 20)
        width = 400
    }

	Action{
		id: smoothMeshAction
		text : qsTr("Smooth surface")
	    shortcut : StandardKey.Refresh
		onTriggered : myMeshoptimizingSurfSmooth.smoothSurface()
	}
}
























