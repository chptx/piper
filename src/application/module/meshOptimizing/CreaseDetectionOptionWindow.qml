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
    title: "Crease detection"
    width : childrenRect.width + 20
    height : childrenRect.height + 20
    property MeshOptimizing myMeshoptimizingSurfSmooth

    ColumnLayout {
        id: mainLayout
        anchors.fill: parent
        anchors.margins : 10

        RowLayout
        {
            id: buttonsLayout
            Layout.fillWidth: true
            Button{
                Layout.fillWidth : true
                id: loadOriginalMesh
                action : loadOriginalMeshAction
            } // Button

            Button 
            {
                Layout.fillWidth : true
		        id: computeQuality
		        action : computeQualityAction
            }// Button
        }
        Rectangle
        {
		    id: rectSurfDmgDet
		    border.color : "black"
            anchors.top : buttonsLayout.bottom
            anchors.topMargin : 10
            implicitWidth : childrenRect.width + 20
            implicitHeight : childrenRect.height + 20
            Layout.fillWidth: true

            ColumnLayout
            {
                id: creaseDetOptions
                anchors.left : parent.left
                anchors.leftMargin : 10
                anchors.rightMargin : 10
                anchors.right : parent.right
                Layout.fillWidth: true
                Text
                {
                    Layout.fillWidth: true
                    Layout.fillHeight : true
                    id: damageDetectorOptions
                    text : qsTr("Crease detection options")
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
                                var defaultEntityIndex = 5;

                    //            for (var i = 0; i < tableView.rowCount; i++)
                   //             {
                   //                 if (tableView.model.get(i).role === qsTr("Skin"))
                  //                      defaultEntityIndex = i;
                 //               }
                                tableView.currentRow = 5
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
                    creaseDetOptions.initList();
                }
                Connections{
                    target: context
                    onModelChanged : {
                        creaseDetOptions.initList();
                    }
                }
                RowLayout
                {
                    Layout.fillWidth: true
                    Layout.fillHeight : true
    	            Text
                    {
    		            id: thresholdmetricDiAngle
    		            text : qsTr("Dihedral angle threshold: ")
    		            fontSizeMode : Text.Fit;
                        minimumPixelSize: 9;
    		            horizontalAlignment : Text.AlignLeft
    	            }
    	            TextInput
                    {
    		            id: thresholdmetricDiAngleInput
    		            text : diAngleThresholdSlider.value.toPrecision(5)
    		            font.pointSize : 9
    		            horizontalAlignment : Text.AlignRight
    	            }
                }
    	        Slider
                {
                    Layout.fillWidth: true
                    Layout.fillHeight : true
    		        id: diAngleThresholdSlider
    		        stepSize : 0.5
    		        maximumValue : 90
    		        minimumValue : 0.0
    		        //value: 0.15
    		        updateValueWhileDragging : true
    		        onPressedChanged : 
                    {
    			        if (pressed == false) 
                        {
    				        myMeshoptimizingSurfSmooth.setThreshold(qsTr("diAngleThreshold"), value)
    				        myMeshoptimizingSurfSmooth.resetQualityStatus()
    			        }
    		        }
    	        }
                RowLayout
                {
                    Layout.fillWidth: true
                    Layout.fillHeight : true
    	            Text
                    {
    		            id: thresholdmetricClusterSize
                        text : qsTr("Cluster Percentage: ")
                        fontSizeMode : Text.Fit;
    		            font.pointSize : 9
    		            horizontalAlignment : Text.AlignLeft
    	            }
    	            TextInput
                    {
    		            id: thresholdmetricClusterSizeInput
    		            text : clusterSizePercSlider.value.toPrecision(5)
    		            font.pointSize : 9
    		            horizontalAlignment : Text.AlignRight
    	            }
                }
    	        Slider
                {
                    Layout.fillWidth: true
                    Layout.fillHeight : true
    		        id: clusterSizePercSlider
    		        stepSize : 0.01
    		        maximumValue : 1.0
    		        minimumValue : 0.0
    		        //value: 0.15
    		        updateValueWhileDragging : true
    		        onPressedChanged : 
                    {
    			        if (pressed == false)
                        {
    				        myMeshoptimizingSurfSmooth.setThreshold(qsTr("clusterSizePerc"), value)
    				        myMeshoptimizingSurfSmooth.resetQualityStatus()
    			        }
    		        }
    	        }
            }
         } //rectSurfDmg
        Rectangle
        {
            Layout.fillWidth: true
            Layout.fillHeight : true
            id: rectVisOptions
            border.color : "black"
            anchors.top : rectSurfDmgDet.bottom
            anchors.margins : 10
            implicitWidth: childrenRect.width + 20
            implicitHeight : childrenRect.height + 20
        //    Layout.preferredWidth: 400
          //  Layout.preferredHeight: 100

            Connections
            {
                target: myMeshoptimizingSurfSmooth
                onQualityStatusChanged : 
                {
                    if (myMeshoptimizingSurfSmooth.qualityStatus)
                    {
                        rectVisOptions.visible = true
                        optionVisualizeBoxes.checked = myMeshoptimizingSurfSmooth.optionVisualizeBoxes
                        optionVisualizeBoxSelection.checked = myMeshoptimizingSurfSmooth.optionVisualizeBoxSelection
                        optionVisualizeSkinOnly.checked = myMeshoptimizingSurfSmooth.optionVisualizeSkinOnly
                    }
                    else 
                    {
                        rectVisOptions.visible = false
                    }
                }
            }
            ColumnLayout
            {
                anchors.margins: 10
                anchors.left : parent.left
                anchors.right : parent.right
                
                implicitWidth: childrenRect.width + 20
                Layout.fillWidth: true
                Layout.fillHeight : true
                Text
                {
                    Layout.fillWidth: true
                    Layout.fillHeight : true
                    id: visualizationOptions
                    text : qsTr("Visualization options")
                    fontSizeMode : Text.Fit
                    font.weight: Font.Bold
                    minimumPixelSize: 11
                    horizontalAlignment : Text.AlignHCenter
                }
                CheckBox
                {
                    Layout.fillWidth: true
                    Layout.fillHeight : true
                    id: optionVisualizeBoxes
                    text : qsTr("See bounding boxes of damaged areas")
                    onClicked : myMeshoptimizingSurfSmooth.optionVisualizeBoxes = checked
                    Component.onCompleted : checked = false
                    Connections
                    {
                        target: myMeshoptimizingSurfSmooth
                        onOptionVisualizeBoxesChanged : optionVisualizeBoxes.checked = myMeshoptimizingSurfSmooth.optionVisualizeBoxes
                    }
                }
                CheckBox
                {
                    Layout.fillWidth: true
                    Layout.fillHeight : true
                    id: optionVisualizeBoxSelection
                    text : qsTr("Select points by boxes around selected cells")
                    //apparently tooltips are not supported by all components in qt and some workaround (own implementation of tooltips using mouse events) has to be used....
                    //tooltip : qsTr("Warning - ~10s might be needed to setup the visualization if you want to see the selection by bounding boxes. This option visualizes all nodes selected in the mesh by bounding boxes. If it is turned off, elements of the skin evaluated as damaged are instead visualized.")
                    onClicked :  myMeshoptimizingSurfSmooth.optionVisualizeBoxSelection = checked
                    Component.onCompleted : checked = false
                    Connections
                    {
                        target: myMeshoptimizingSurfSmooth
                        onOptionVisualizeBoxSelectionChanged : 
                        {
                            optionVisualizeBoxSelection.checked = myMeshoptimizingSurfSmooth.optionVisualizeBoxSelection
                        }
                    }
                }
                CheckBox
                {
                    Layout.fillWidth: true
                    Layout.fillHeight : true
                    id: optionVisualizeSkinOnly
                    text : qsTr("See skin only instead of whole mesh")
                    // apparently tooltips are not supported by all components in qt and some workaround (own implementation of tooltips using mouse events) has to be used....
                    // tooltip : qsTr("Only skin will be visualized, with the damaged elements colored in red. Note that if you want to visualize the vertices selected by bounding boxes of the damage, the whole model (and not only the skin) must be visualized. And on the other hand, skin damaged is not visualized on the whole model - only on the simplified skin model.")
                    onClicked : myMeshoptimizingSurfSmooth.optionVisualizeSkinOnly = checked
                    Component.onCompleted : checked = true
                    Connections
                    {
                        target: myMeshoptimizingSurfSmooth
                        onOptionVisualizeSkinOnlyChanged : 
                        {
                            optionVisualizeSkinOnly.checked = myMeshoptimizingSurfSmooth.optionVisualizeSkinOnly
                        }
                    }
                }
            }
        }
    }
    Component.onCompleted: {
        myMeshoptimizingSurfSmooth.metric = qsTr("Surface smoothing")
        width = 400
        Connections
        {
            target: myMeshoptimizingSurfSmooth
            onQualityStatusChanged :
            {
                diAngleThresholdSlider.value = Qt.binding(function(){ return  myMeshoptimizingSurfSmooth.getThreshold(qsTr("diAngleThreshold")) })
                clusterSizePercSlider.value = Qt.binding(function(){ return  myMeshoptimizingSurfSmooth.getThreshold(qsTr("clusterSizePerc")) })
            }
        }
        Connections
        {
            target: myMeshoptimizingSurfSmooth
            onOrigModelLoadedChanged : 
            {
                computeQuality.visible = Qt.binding(function(){ return  myMeshoptimizingSurfSmooth.origModelLoaded }) // why does not the same thing work for "enabled" instead of "visible"? TJ
			}
        }
    }

    Action{
        id: loadOriginalMeshAction
        text : qsTr("Load the model before deformation")
        shortcut : StandardKey.Refresh
        onTriggered : openDialog.open()
    }
    FileDialog{
        id: openDialog
        title : qsTr("Load the model before deformation")
        nameFilters : ["Piper model files (*.pmd)"]
        onAccepted : {
            myMeshoptimizingSurfSmooth.loadOriginalMesh(openDialog.fileUrl)
        }
    }

    Action 
    {
        id: computeQualityAction
        text: qsTr("Compute Quality")
        shortcut: StandardKey.Refresh
        onTriggered: myMeshoptimizingSurfSmooth.computeQuality()
    }
}
























