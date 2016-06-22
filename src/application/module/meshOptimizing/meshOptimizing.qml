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

ModuleLayout 
{
    id: root
    anchors.fill: parent
    
    MeshOptimizing 
    {
        id: myMeshoptimizing
    }
    VtkDisplay 
    {
        id: vtkDisplay
    }

    Check 
    {
        id: myCheck
    }
    Component.onCompleted: 
    {
        visible = true;
    }
    Component 
    {
        id: diagnosticContent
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
    }
    Component 
    {
        id: viewerContent
        Rectangle 
        {
            anchors.fill: parent
            color : "dimgrey"

            VtkRenderWindow 
            {
                id: vtkRenderWindow
                objectName: "CheckRenderWindow"
                anchors.fill: parent
                Component.onCompleted : 
                {
                    vtkDisplay.frameBuffer= vtkRenderWindow
                    vtkDisplay.initialize();
                    vtkDisplay.loadContextData();
                    vtkDisplay.Refresh();
                }
            }
        }
    }
    Component
    {
        id: diagnosticToolbox
        ColumnLayout 
        {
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
                } // Combo
                Button 
                {
			        id: computeQuality
				    anchors.topMargin : 10
				    anchors.right : optimGUI.right
				    anchors.rightMargin : 10
				    anchors.left : optimGUI.left
				    anchors.leftMargin : 10
				    action : computeQualityAction

				    Connections
                    {
					    target: myMeshoptimizing
					    onOrigModelLoadedChanged : 
                        {
						    if (myMeshoptimizing.metric === qsTr("Surface smoothing"))
                            {
                                 computeQuality.visible = myMeshoptimizing.origModelLoaded // why does not the same thing work for "enabled" instead of "visible"? TJ
                            }
						
					    }
				    }
                }// Button
                ModuleToolWindowButton 
                {
                    text:"\&VTK"
                    toolWindow: vtkOptionWindow
                    shortcutChar: "V"
                }
            }
        }
        Component 
        {
            id: viewerToolbox
            ColumnLayout 
            {
                ModuleToolWindowButton 
                {
                    text:"\&Display Options"
                    toolWindow: displayToolWindow
                    shortcutChar: "D"
                }
                ModuleToolWindowButton 
                {
                    text:"\&Compute Quality"
                    toolWindow: qualityColorationWindow
                    shortcutChar: "Q"
                }
                

           
            }
        }
        content: diagnosticContent
        toolbar:
        ColumnLayout 
        {
            anchors.fill: parent
            GroupBox 
            {
                id: groupBox1
                anchors.top: parent.top
                Layout.fillWidth: true
                title: qsTr("Mode")
                ColumnLayout 
                {
                    id: columnLayout1
                    anchors.top: parent.top

                    ExclusiveGroup 
                    { 
                        id: displayModeGroup 
                    }
                    Button 
                    {
                        id: buttonDiagnostic
                        anchors.right: parent.right
                        anchors.left: parent.left
                        text: qsTr("Information grid")
                        checkable: true
                        checked: true
                        exclusiveGroup: displayModeGroup
                        onCheckedChanged: 
                        {
                            if (checked) 
                            {
                                root.content = diagnosticContent
                                subModuleControl.sourceComponent = diagnosticToolbox
                            }
                        }
                    }
                    Button 
                    {
                        id: button3dView
                        anchors.right: parent.right
                        anchors.left: parent.left
                        text: qsTr("3D view")
                        checkable: true
                        exclusiveGroup: displayModeGroup
                        onCheckedChanged: 
                        {
                            if (checked) 
                            {
                                root.content = viewerContent
                                subModuleControl.sourceComponent = viewerToolbox
                            }
                        }
                    }
                }
            }
            Loader 
            {
                id: subModuleControl
                Layout.fillWidth: true
                sourceComponent: diagnosticToolbox
            }

            Item
            {
                 Layout.fillHeight: true
            }
        }
        DisplayToolWindow 
        {
            id: displayToolWindow
        }
       Action 
       {
            id: computeQualityAction
            text: qsTr("Compute Quality")
            shortcut: StandardKey.Refresh
            onTriggered: myMeshoptimizing.computeQuality()
        }
        QualityColorationWindow 
        {
            id: qualityColorationWindow
        }
        
        VtkOptionWindow 
        {
            id: vtkOptionWindow
        }
}
























