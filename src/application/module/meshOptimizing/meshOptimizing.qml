import QtQuick 2.3
import QtQuick.Controls 1.2
import QtQuick.Layouts 1.1
import QtQuick.Dialogs 1.1
import piper.meshOptimizing 1.0
import VtkQuick 1.0
import "../check"
import Piper 1.0
import piper.VtkDisplay 1.0


Item 
{
	    objectName: "meshOptimizingRoot"
        MeshOptimizing 
        {
            id: myMeshoptimizing
        }

        Component.onCompleted: 
        {
            visible = true;
        }

        property int margin: 10

        SplitView 
        {
            anchors.fill: parent
		    orientation: Qt.Horizontal

            Rectangle
            {
                id: parentRectangle
                Layout.minimumWidth: 400
                Layout.fillHeight: true
                Layout.fillWidth: true

		         Rectangle
                 {
			        id: visDisplay
                    anchors.fill: parent
			        Layout.minimumWidth : 400
			    color : "dimgrey"
			        Component.onCompleted : 
                    {
				        visible = false;
			        }
			        VtkRenderWindow
                                {
				        id: optimizationRenderWindow
				        objectName : "meshOptimizingRenderWindow"
				        anchors.fill : parent
				        Component.onCompleted : 
				        {
			                        contextVtkDisplay.frameBuffer = optimizationRenderWindow
                        			context.loadDataIntoDisplay(true, false, false, false); // in case it were not loaded yet (if it was, context will check it and won't do it again)	
				        }
			        }
		        }
                Rectangle 
                {
                    Layout.minimumWidth: 400
                    Layout.fillHeight: true
                    Layout.fillWidth: true
			        anchors.fill: parent
			        id:rect
                    TableView 
                    {
                        id: tablevtk
                        Layout.minimumWidth: rect.width
                        Layout.fillHeight: true
                        Layout.fillWidth: true
                        anchors.fill: parent
                        selectionMode:SelectionMode.NoSelection
                        model: myMeshoptimizing.getModel()
                        visible: true
                        //itemDelegate: editableDelegate
                        TableViewColumn 
                        {
                            id: partid
                            role: "Part Id"
                            title: "Part Id"
                            movable: false
                            resizable: true
                        } // TableViewColumn
                        TableViewColumn 
                        {
                            id: partname
                            role: "Part Name"
                            title: "Part Name"
                            movable: false
                            resizable: true
                        } // TableViewColumn
                        TableViewColumn 
                        {
                            id: numbefore
                            role: "Nb Elements before Optimization"
                            title: "Nb Elements before"
                            movable: false
                            resizable: false
                        } // TableViewColumn
                        TableViewColumn 
                        {
                            id: numafter
                            role: "Nb Elements after Optimization"
                            title: "Nb Elements after"
                            movable: false
                            resizable: false
                            visible: false
                        } // TableViewColumn
                    } // TableView VTK
                    TableView 
                    {
                        id: tablemesquite
                        Layout.minimumWidth: rect.width
                        Layout.fillHeight: true
                        Layout.fillWidth: true
                        anchors.fill: rect
                        selectionMode:SelectionMode.NoSelection
                        model: myMeshoptimizing.getModel()
                        visible: false
                        //itemDelegate: editableDelegate
                        TableViewColumn 
                        {
                            id: partidmes
                            role: "Part Id"
                            title: "Part Id"
                            movable: false
                            resizable: true
                        } // TableViewColumn
                        TableViewColumn 
                        {
                            id: partnamemes
                            role: "Part Name"
                            title: "Part Name"
                            movable: false
                            resizable: true
                        } // TableViewColumn
                        TableViewColumn 
                        {
                            id: invbefore
                            role: "Nb Elements Inverted before Optimization"
                            title: "Nb Elements Inverted before"
                            movable: false
                            resizable: false
                        } // TableViewColumn
                        TableViewColumn 
                        {
                            id: meanrationbefore
                            role: "MeanRatio before Optimization"
                            title: "MeanRatio before"
                            movable: false
                            resizable: false
                        } // TableViewColumn
                        TableViewColumn 
                        {
                            id: invafter
                            role: "Nb Elements Inverted after Optimization"
                            title: "Nb Elements Inverted after"
                            movable: false
                            resizable: false
                            visible: false
                        } // TableViewColumn
                        TableViewColumn 
                        {
                            id: meanrationafter
                            role: "MeanRatio after Optimization"
                            title: "MeanRatio after"
                            movable: false
                            resizable: false
                            visible: false
                        } // TableViewColumn
                    } // TableView Mesquite
			        TableView 
                    {
				        id: tablesurfsmooth
				        Layout.minimumWidth : rect.width
				        Layout.fillHeight : true
				        Layout.fillWidth : true
				        anchors.fill : rect
				        selectionMode : SelectionMode.NoSelection
				        model : myMeshoptimizing.getModel()
				        visible : false
				          //itemDelegate: editableDelegate
				        TableViewColumn
                        {
					        id: partidsurfsmooth
					        role: "Part Id"
					        title: "Part Id"
					        movable: false
					        resizable: true
				        } // TableViewColumn
				        TableViewColumn
                        {
					        id: partnamesurfsmooth
					        role : "Part Name"
					        title : "Part Name"
					        movable : false
					        resizable : true
				        } // TableViewColumn
			        } // TableView surfsmooth
                }//Rectangle
            }//ParentRectangle

		    Rectangle 
            {
                id: optimGUI
                width: 300
                color: "#aaa2a2"
                Layout.minimumWidth: 300
                Layout.fillHeight: true
                anchors.top: parent.top
                anchors.right: parent.right

			    Button
                {
				    id: switchVisPanel
				    anchors.top : optimGUI.top
				    anchors.topMargin : 10
				    anchors.right : optimGUI.right
				    anchors.rightMargin : 10
				    anchors.left : optimGUI.left
				    anchors.leftMargin : 10
				    action : switchVisPanelAction
			    }

                ComboBox 
                {
                    id: selectMetric
                    model: [ "VTK", "Mesquite", "Surface smoothing" ]
				    anchors.top : switchVisPanel.bottom
                    anchors.topMargin: 10
                    anchors.right: optimGUI.right
                    anchors.rightMargin: 10
                    anchors.left: optimGUI.left
                    anchors.leftMargin: 10
                    Component.onCompleted: 
                    {
                        //console.info(myMeshoptimizing.metric)
                        if(myMeshoptimizing.metric==="VTK")
                            selectMetric.currentIndex=0
                        else if (myMeshoptimizing.metric==="Mesquite")
						    selectMetric.currentIndex=1
					    else if (myMeshoptimizing.metric==="Surface smoothing")
						    selectMetric.currentIndex=2
                    }

               
                    Connections
                    {
                        target: myMeshoptimizing
                        onMetricChanged: 
                        {
                            if(myMeshoptimizing.metric==="VTK")
                                selectMetric.currentIndex=0
                            else if (myMeshoptimizing.metric==="Mesquite")
                                selectMetric.currentIndex=1
						    else if (myMeshoptimizing.metric==="Surface smoothing")
							    selectMetric.currentIndex=2
                        }
                    }
                    onCurrentIndexChanged: 
                    {
                        myMeshoptimizing.metric = model[currentIndex]
                        if (currentIndex===0) 
                        {
                            tablevtk.model=myMeshoptimizing.getModel()
                            tablemesquite.visible=false
						    tablesurfsmooth.visible = false
                            tablevtk.visible=true
						    rectSurfDmgDet.visible = false
                            rectVisOptions.visible = false
                            tablevtk.width=tablemesquite.width
                        }
                        else if (currentIndex===1) 
                        {
                            tablemesquite.model=myMeshoptimizing.getModel()
                            tablemesquite.visible=true
                            tablevtk.visible=false
						    tablesurfsmooth.visible=false
						    rectSurfDmgDet.visible = false
                            rectVisOptions.visible = false
                            tablemesquite.width=tablevtk.width
                        }
					    else if (currentIndex===2) 
                        {
						    tablesurfsmooth.model=myMeshoptimizing.getModel()
						    tablesurfsmooth.visible=true
						    rectSurfDmgDet.visible = true
                            rectVisOptions.visible = true
						    tablemesquite.visible=false
						    tablevtk.visible=false
						    tablemesquite.width=tablevtk.width
					    }
                    }
                } // Button
                     
                ModuleToolWindowButton 
                {
                    id: compQualButton
                    text:"\&Compute Quality"
                    anchors.top: selectMetric.bottom
                    anchors.topMargin: 10
                    anchors.right: optimGUI.right
                    anchors.rightMargin: 10
                    anchors.left: optimGUI.left
                    anchors.leftMargin: 10
                    toolWindow: qualityColorationWindow
                    shortcutChar: "Q"
                }
    /*
   
                CheckBox 
                {
                    id: optionbones
                    anchors.top: compQualButton.bottom
                    anchors.topMargin: 10
                    anchors.right: optimGUI.right
                    anchors.rightMargin: 10
                    anchors.left: optimGUI.left
                    anchors.leftMargin: 10
                    text: qsTr("Compute Quality for Skeleton")
                    onClicked: myMeshoptimizing.optionBone=checked
                    Component.onCompleted: checked = myMeshoptimizing.optionBone
                    Connections 
                    {
                        target: myMeshoptimizing
                        onOptionBoneChanged: optionbones.checked = myMeshoptimizing.optionBone
                    }
                }
                }*/
            
             
         
                Button 
                {
			        id: computeQuality
				    anchors.top : compQualButton.bottom
				    anchors.topMargin : 10
				    anchors.right : optimGUI.right
				    anchors.rightMargin : 10
				    anchors.left : optimGUI.left
				    anchors.leftMargin : 10
				    action : computeQualityAction
				    visible: ((myMeshoptimizing.metric === "Surface smoothing") ? false : true)

				     Connections
                     {
					    target: myMeshoptimizing
					    onOrigModelLoadedChanged : 
                        {
						    if (myMeshoptimizing.metric === qsTr("Surface smoothing"))
							    computeQuality.visible = myMeshoptimizing.origModelLoaded // why does not the same thing work for "enabled" instead of "visible"? TJ
					    }
				    }
                } // Button
            
			    Button
                {
				    id: loadOriginalMesh
				    anchors.top : computeQuality.bottom
				    anchors.topMargin : 10
				    anchors.right : optimGUI.right
				    anchors.rightMargin : 10
				    anchors.left : optimGUI.left
				    anchors.leftMargin : 10
				    action : loadOriginalMeshAction
				    visible : myMeshoptimizing.metric === qsTr("Surface smoothing")
			    } // Button
                Button 
                {
                    id: applyMeshOptim
                    anchors.top: applySaveQuality.bottom
                    anchors.topMargin: 10
                    anchors.right: optimGUI.right
                    anchors.rightMargin: 10
                    anchors.left: optimGUI.left
                    anchors.leftMargin: 10
                    action: applyMeshOptimAction
                    Component.onCompleted: visible = myMeshoptimizing.qualityStatus
                    Connections 
                    {
                        target: myMeshoptimizing
                        onQualityStatusChanged: 
                        {
                            if (myMeshoptimizing.metric===qsTr("Mesquite"))
                                applyMeshOptim.visible = myMeshoptimizing.qualityStatus
                            else
                                applyMeshOptim.visible = false
                        }
                    }
			    } // Button
			    Button
                {
				    id: smoothMesh
				    anchors.top : applySaveQuality.bottom
				    anchors.topMargin : 10
				    anchors.right : optimGUI.right
				    anchors.rightMargin : 10
				    anchors.left : optimGUI.left
				    anchors.leftMargin : 10
				    action : smoothMeshAction
				    Component.onCompleted : visible = myMeshoptimizing.qualityStatus
				    Connections
                    {
					    target: myMeshoptimizing
					    onQualityStatusChanged : 
                        {
					        if (myMeshoptimizing.metric===qsTr("Surface smoothing"))
						        smoothMesh.visible = myMeshoptimizing.qualityStatus
					        else
						        smoothMesh.visible = false
					    }
				    }
			    } // Button
                Button 
                {
                    id: applySaveQuality
                    anchors.top: rectVTK.bottom
                    anchors.topMargin: 10
                    anchors.right: optimGUI.right
                    anchors.rightMargin: 10
                    anchors.left: optimGUI.left
                    anchors.leftMargin: 10
                    action: applySaveQualityAction
                    Component.onCompleted: visible = myMeshoptimizing.qualityStatus
                    Connections 
                    {
                        target: myMeshoptimizing
                        onQualityStatusChanged: applySaveQuality.visible = myMeshoptimizing.qualityStatus
                    }
                } // Button


                property double valueSlider : 50
                Rectangle 
                {
                    id: rectVTK
                    border.color: "black"
                    anchors.top: computeQuality.bottom
                    anchors.topMargin: 10
                    anchors.bottom: optimGUI.bottom
                    anchors.bottomMargin: 80
                    anchors.right: optimGUI.right
                    anchors.rightMargin: 5
                    anchors.left: optimGUI.left
                    anchors.leftMargin: 5
                    Component.onCompleted: visible = myMeshoptimizing.qualityStatus
                    Connections 
                    {
                        target: myMeshoptimizing
                        onQualityStatusChanged: 
                        {
                            //console.log(" qualityStatus : " + myMeshoptimizing.qualityStatus)
                            if (myMeshoptimizing.metric===qsTr("VTK")) 
                            {
                                rectVTK.visible = myMeshoptimizing.qualityStatus
                                if (myMeshoptimizing.qualityStatus) 
                                {
                                    vtkjacobian.maximumValue=myMeshoptimizing.getMaxMetricValue(qsTr("scaledjacobian"))
                                    vtkjacobian.minimumValue=myMeshoptimizing.getMinMetricValue(qsTr("scaledjacobian"))
                                    vtkjacobian.value=myMeshoptimizing.getThreshold(qsTr("scaledjacobian"))
                                }
                            }
                            else
                                rectVTK.visible = false
                        }
                    }
                    Text 
                    {
                        id: thresholdmetric
                        text:"Scaled Jacobian Threshold: "
                        font.pointSize: 9
                        horizontalAlignment: Text.AlignLeft
                        width: 2*rectVTK.width/3
                        anchors.top: rectVTK.top
                        anchors.topMargin: 10
                        anchors.left: rectVTK.left
                        anchors.leftMargin: 10
                    }

                    TextInput 
                    {
                        id: thresholdjaco
                        text:vtkjacobian.value.toPrecision(5)
                        font.pointSize: 9
                        //width: parent.width/3
                        anchors.top: rectVTK.top
                        anchors.topMargin: 10
                        anchors.right: rectVTK.right
                        anchors.rightMargin: 10
                        anchors.left: thresholdmetric.right
                        anchors.leftMargin: 10
                        horizontalAlignment: Text.AlignLeft
                    }
                    Slider 
                    {
                        id: vtkjacobian
                        stepSize: 0
                        anchors.top: rectVTK.top
                        anchors.topMargin: 50
                        anchors.right: rectVTK.right
                        anchors.rightMargin: 10
                        anchors.left: rectVTK.left
                        anchors.leftMargin: 10
                        maximumValue: 1.0
                        minimumValue: 0.0
                        //value: 0.15
                        updateValueWhileDragging: true
                        onPressedChanged: 
                        {
                            if (pressed==false) 
                            {
                                myMeshoptimizing.setThreshold(qsTr("scaledjacobian"),value)
                                myMeshoptimizing.computeQuality()
                            }
                        }
                    }
                }//rectMES
                Rectangle 
                {
                    id: rectMES
                    border.color: "black"
                    anchors.top: computeQuality.bottom
                    anchors.topMargin: 10
                    anchors.bottom: optimGUI.bottom
                    anchors.bottomMargin: 80
                    anchors.right: optimGUI.right
                    anchors.rightMargin: 5
                    anchors.left: optimGUI.left
                    anchors.leftMargin: 5
                    Component.onCompleted: visible = myMeshoptimizing.qualityStatus
                    Connections 
                    {
                        target: myMeshoptimizing
                        onQualityStatusChanged: 
                        {
                            if (myMeshoptimizing.metric===qsTr("Mesquite")) 
                            {
                                rectMES.visible = myMeshoptimizing.qualityStatus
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
                        width: 2*rectMES.width/3
                        anchors.top: rectMES.top
                        anchors.topMargin: 10
                        anchors.left: rectMES.left
                        anchors.leftMargin: 10
                    }
                    TextInput 
                    {
                        id: thresholdmeanratio
                        text:mesmeanratio.value.toPrecision(5)
                        font.pointSize: 9
                        width: parent.width
                        anchors.top: rectMES.top
                        anchors.topMargin: 10
                        anchors.right: rectMES.right
                        anchors.rightMargin: 10
                        anchors.left: thresholdmetricMes.right
                        anchors.leftMargin: 10
                        horizontalAlignment: Text.AlignHCenter
                    }
                    Slider 
                    {
                        id: mesmeanratio
                        stepSize: 0
                        //tickmarksEnabled: true
                        anchors.top: rectMES.top
                        anchors.topMargin: 50
                        anchors.right: rectMES.right
                        anchors.rightMargin: 10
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
                        anchors.leftMargin: 5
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
			    Rectangle
                {
				    id: rectSurfDmgDet
				    border.color : "black"
				    anchors.top : loadOriginalMesh.bottom
				    anchors.topMargin : 10
				    anchors.right : optimGUI.right
				    anchors.rightMargin : 5
				    anchors.left : optimGUI.left
				    anchors.leftMargin : 5
				    height: 150
				    Connections
                    {
					    target: myMeshoptimizing
					    onQualityStatusChanged : 
                        {
					        if (myMeshoptimizing.metric===qsTr("Surface smoothing")) 
                            {
						        rectSurfDmgDet.visible = true
						        diAngleThresholdSlider.value = myMeshoptimizing.getThreshold(qsTr("diAngleThreshold"))
						        clusterSizePercSlider.value = myMeshoptimizing.getThreshold(qsTr("clusterSizePerc"))
					        }
					    else 
                        {
						    rectSurfDmgDet.visible = false
					    }
				    }
			    }
                Text{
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
						    myMeshoptimizing.resetQualityStatus()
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
            Rectangle
            {
                id: rectVisOptions
                border.color : "black"
                anchors.top : rectSurfDmgDet.bottom
                anchors.topMargin : 10
                anchors.right : optimGUI.right
                anchors.rightMargin : 5
                anchors.left : optimGUI.left
                anchors.leftMargin : 5
                height : 150
                Connections
                {
                    target: myMeshoptimizing
                    onQualityStatusChanged : 
                    {
                        if (myMeshoptimizing.metric === qsTr("Surface smoothing")) 
                        {
                            rectVisOptions.visible = true
                            optionVisualizeBoxes.checked = myMeshoptimizing.optionVisualizeBoxes
                            optionVisualizeBoxSelection.checked = myMeshoptimizing.optionVisualizeBoxSelection
                            optionVisualizeSkinOnly.checked = myMeshoptimizing.optionVisualizeSkinOnly
                        }
                        else 
                        {
                            rectVisOptions.visible = false
                        }
                    }
                }
                Text
                {
                    id: visualizationOptions
                    text : qsTr("Visualization options")
                    font.pointSize : 12
                    width : rectVisOptions.width
                    horizontalAlignment : Text.AlignHCenter
                    anchors.top : rectVisOptions.top
                    anchors.topMargin : 10
                }
                CheckBox
                {
                    id: optionVisualizeBoxes
                    anchors.top : visualizationOptions.bottom
                    anchors.topMargin : 10
                    anchors.right : rectVisOptions.right
                    anchors.rightMargin : 10
                    anchors.left : rectVisOptions.left
                    anchors.leftMargin : 10
                    text : qsTr("See bounding boxes of damaged areas")
                    onClicked : myMeshoptimizing.optionVisualizeBoxes = checked
                    Component.onCompleted : checked = myMeshoptimizing.optionVisualizeBoxes
                    Connections
                    {
                        target: myMeshoptimizing
                        onOptionVisualizeBoxesChanged : optionVisualizeBoxes.checked = myMeshoptimizing.optionVisualizeBoxes
                    }
                }
                CheckBox
                {
                    id: optionVisualizeBoxSelection
                    anchors.top : optionVisualizeBoxes.bottom
                    anchors.topMargin : 10
                    anchors.right : rectVisOptions.right
                    anchors.rightMargin : 10
                    anchors.left : rectVisOptions.left
                    anchors.leftMargin : 10
                    text : qsTr("See selection by boxes instead of by damage detector")
                    //apparently tooltips are not supported by all components in qt and some workaround (own implementation of tooltips using mouse events) has to be used....
                    //tooltip : qsTr("Warning - ~10s might be needed to setup the visualization if you want to see the selection by bounding boxes. This option visualizes all nodes selected in the mesh by bounding boxes. If it is turned off, elements of the skin evaluated as damaged are instead visualized.")
                    onClicked :  myMeshoptimizing.optionVisualizeBoxSelection = checked
                    Component.onCompleted : checked = myMeshoptimizing.optionVisualizeBoxSelection
                    Connections
                    {
                        target: myMeshoptimizing
                        onOptionVisualizeBoxSelectionChanged : 
                        {
                            optionVisualizeBoxSelection.checked = myMeshoptimizing.optionVisualizeBoxSelection
                        }
                    }
                }
                CheckBox
                {
                    id: optionVisualizeSkinOnly
                    anchors.top : optionVisualizeBoxSelection.bottom
                    anchors.topMargin : 10
                    anchors.right : rectVisOptions.right
                    anchors.rightMargin : 10
                    anchors.left : rectVisOptions.left
                    anchors.leftMargin : 10
                    text : qsTr("See skin only instead of whole mesh")
                    // apparently tooltips are not supported by all components in qt and some workaround (own implementation of tooltips using mouse events) has to be used....
                    // tooltip : qsTr("Only skin will be visualized, with the damaged elements colored in red. Note that if you want to visualize the vertices selected by bounding boxes of the damage, the whole model (and not only the skin) must be visualized. And on the other hand, skin damaged is not visualized on the whole model - only on the simplified skin model.")
                    onClicked : myMeshoptimizing.optionVisualizeSkinOnly = checked
                    Component.onCompleted : checked = myMeshoptimizing.optionVisualizeSkinOnly
                    Connections
                    {
                        target: myMeshoptimizing
                        onOptionVisualizeSkinOnlyChanged : 
                        {
                            optionVisualizeSkinOnly.checked = myMeshoptimizing.optionVisualizeSkinOnly
                        }
                    }
                }
            }
		    ComboBox
            {
			    id: smoothAlg
			    model : ["Taubin FIR-like smooth", "Kriging in box"]//, "Inverted elements removal by kriging"] not working correctly right now
			    anchors.bottom : applySaveQuality.top
			    anchors.bottomMargin : 20
			    anchors.right : optimGUI.right
			    anchors.rightMargin : 5
			    anchors.left : optimGUI.left
			    anchors.leftMargin : 5
			    Component.onCompleted : 
                {
				    if (myMeshoptimizing.optionTaubinFIR === true)
					    smoothAlg.currentIndex = 0
				    else if (myMeshoptimizing.optionKrigBox === true)
					    smoothAlg.currentIndex = 1
				    else if (myMeshoptimizing.optionElementInvertedKriging === true)
					    smoothAlg.currentIndex = 2
				    if (myMeshoptimizing.metric === qsTr("Surface smoothing"))
					    smoothAlg.visible = myMeshoptimizing.qualityStatus
				    else
					    smoothAlg.visible = false
			    }
			    Connections
                {
				    target: myMeshoptimizing
				    onOptionTaubinFIRChanged : 
                    {
					    if (myMeshoptimizing.optionTaubinFIR === true)
						    smoothAlg.currentIndex = 0
					    else if (myMeshoptimizing.optionKrigBox === true)
						    smoothAlg.currentIndex = 1
					    else if (myMeshoptimizing.optionElementInvertedKriging === true)
						    smoothAlg.currentIndex = 2
				    }
				    onQualityStatusChanged: 
                    {
					    if (myMeshoptimizing.metric === qsTr("Surface smoothing"))
						    smoothAlg.visible = myMeshoptimizing.qualityStatus
					    else
						    smoothAlg.visible = false
				    }
			    }
			    onCurrentIndexChanged: 
                {
				    if (currentIndex === 0) 
                    {
					    myMeshoptimizing.optionTaubinFIR = true
					    myMeshoptimizing.optionKrigBox = false
					    myMeshoptimizing.optionElementInvertedKriging = false
				    }
				    else if (currentIndex === 1) 
                    {
					    myMeshoptimizing.optionTaubinFIR = false
					    myMeshoptimizing.optionKrigBox = true
					    myMeshoptimizing.optionElementInvertedKriging = false
				    }
				    else if (currentIndex === 2) 
                    {
					    myMeshoptimizing.optionTaubinFIR = false
					    myMeshoptimizing.optionKrigBox = false
					    myMeshoptimizing.optionElementInvertedKriging = true
				    }
			    }
		    }//rectMES
        } // Rectangle
    } // SplitViewVertical

    QualityColorationWindow
    {
        id: qualityColorationWindow
    }

    Action {
        id: computeQualityAction
        text: qsTr("Compute Quality")
        shortcut: StandardKey.Refresh
        onTriggered: myMeshoptimizing.computeQuality()
    }
	
    Action {
        id: applyMeshOptimAction
        text: qsTr("Apply Mesh Optimization")
        shortcut: StandardKey.Refresh
        onTriggered: myMeshoptimizing.optimMesh()
    }

    Action{
	    id: smoothMeshAction
	    text : qsTr("Smooth surfaces")
	    shortcut : StandardKey.Refresh
	    onTriggered : myMeshoptimizing.smoothSurface()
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
		    myMeshoptimizing.loadOriginalMesh(openDialog.fileUrl)
	    }
    }

    Action {
        id: applySaveQualityAction
        text: qsTr("Save Quality")
        shortcut: StandardKey.Refresh
        onTriggered: saveQualityDialog.open()
    }

    FileDialog {
        id: saveQualityDialog
        title: qsTr("Save quality as...")
        selectExisting: false
        nameFilters: ["Quality files (*.csv)"]
        onAccepted: myMeshoptimizing.exportQuality(saveQualityDialog.fileUrl)
    }

	
    Action{
	    id: switchVisPanelAction
	    text : qsTr("Switch between text and 3D visualization")
	    onTriggered : {
		    rect.visible = !(rect.visible);
		    visDisplay.visible = !(rect.visible);
	    }
    }
}
