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
    
    Component 
    {
        id: mesquiteTableContent
        Rectangle 
        {
            Layout.minimumWidth: 400
            Layout.fillHeight: true
            Layout.fillWidth: true
		    anchors.fill: parent
		    id:rect            
            TableView 
            {
                id: tablemesquite
                Layout.minimumWidth: rect.width
                Layout.fillHeight: true
                Layout.fillWidth: true
                anchors.fill: rect
                selectionMode:SelectionMode.NoSelection
                visible: true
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
            Component.onCompleted : tablemesquite.model = myMeshoptimizing.m_tablemodel
        }//Rectangle         
    }
    Component 
    {
        id: surfSmoothTableContent
        Rectangle 
        {
            Layout.minimumWidth: 400
            Layout.fillHeight: true
            Layout.fillWidth: true
		    anchors.fill: parent
		    id:rect            
		    TableView 
            {
			    id: tablesurfsmooth
			    Layout.minimumWidth : rect.width
			    Layout.fillHeight : true
			    Layout.fillWidth : true
			    anchors.fill : rect
			    selectionMode : SelectionMode.NoSelection
			    model : myMeshoptimizing.m_tablemodel
			    visible : true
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
                objectName: "MeshOptimizingRenderWindow"
                anchors.fill: parent
                Component.onCompleted: 
	            {
		            contextVtkDisplay.frameBuffer = vtkRenderWindow
                    context.loadDataIntoDisplay(true, true, true, true); // in case it were not loaded yet (if it was, context will check it and won't do it again)	
                    myMeshoptimizing.optionVisualizationOn = true // calling this here makes sure that visualization is on only after the framebuffer is set
                }
            }
        }
    }
    Component
    {
        id: diagnosticToolbox
            
        ColumnLayout 
        {
            GroupBox 
            {
                id: groupBoxMethods
                anchors.top: parent.top
                Layout.fillWidth: true
                title: qsTr("Method")
                ColumnLayout 
                {
                    ModuleToolWindowButton 
                    {
                        text:"\&Mesquite"
                        toolWindow: mesquiteOptionWindow
                        shortcutChar: "M"
                        checkable: true
                        exclusiveGroup: exclusiveButtonGroup
                        onCheckedChanged : {
                            if (checked) {
                                myMeshoptimizing.metric = qsTr("Mesquite")
                                if (myMeshoptimizing.optionVisualizationOn === false) {
                                    root.content = mesquiteTableContent
                                }
                            }
                        }
                    }
                    ModuleToolWindowButton 
                    {
                        text:"\&Crease Detection"
                        toolWindow: creaseDetOptionWindow
                        shortcutChar: "C"
                        checkable: true
                        exclusiveGroup: exclusiveButtonGroup
                        onCheckedChanged : {
                            if (checked) {
                                myMeshoptimizing.metric = qsTr("Crease detection")
                                if (myMeshoptimizing.optionVisualizationOn === false) {
                                    root.content = surfSmoothTableContent
                                }
                            }
                        }
                    }                
                    ModuleToolWindowButton 
                    {
                        id: surfSmoothButton
                        text:"\&Smooth Surface"
                        toolWindow: surfSmoothOptionWindow
                        shortcutChar: "S"
                        checkable: true
                        exclusiveGroup: exclusiveButtonGroup
                        onCheckedChanged : {
                            if (checked) {
                                myMeshoptimizing.metric = qsTr("Surface smoothing")
                                myMeshoptimizing.optionTaubinFIR = true
                                myMeshoptimizing.optionKrigBox = false
                                if (myMeshoptimizing.optionVisualizationOn === false) {
                                    root.content = surfSmoothTableContent
                                }
                            }
                        }
                    }  
                    ModuleToolWindowButton 
                    {
                        text:"\&Kriging in a box"
                        toolWindow: krigingBoxOptionWindow
                        shortcutChar: "K"
                        checkable: true
                        exclusiveGroup: exclusiveButtonGroup
                        onCheckedChanged : {
                            if (checked) {
                                myMeshoptimizing.metric = qsTr("Surface smoothing")
                                myMeshoptimizing.optionKrigBox = true
                                myMeshoptimizing.optionTaubinFIR = false
                                if (myMeshoptimizing.optionVisualizationOn === false) {
                                    root.content = surfSmoothTableContent
                                }
                            }
                        }
                    }                
                    ExclusiveGroup 
                    {
                        id: exclusiveButtonGroup
                    }
                }
            }
            PickersGroupBox
            {
                id: pickersButtons
                Layout.fillWidth: true
                visible: false
                Connections
                {
                    target: myMeshoptimizing
                    onOptionVisualizationOnChanged : { pickersButtons.visible = myMeshoptimizing.optionVisualizationOn }
                }
            }
            DisplayGroupBox
            {
                id: displayButtons
                Layout.fillWidth: true
                visible: false
                Connections
                {
                    target: myMeshoptimizing
                    onOptionVisualizationOnChanged: { displayButtons.visible = myMeshoptimizing.optionVisualizationOn }
                }
            }
            ModuleToolWindowButton 
            {
                id: qualButton
                text:"\&Compute Quality"
                toolWindow: qualityColorationWindow
                shortcutChar: "Q"
                visible: false
                Connections
                {
                    target: myMeshoptimizing
                    onOptionVisualizationOnChanged: { qualButton.visible = myMeshoptimizing.optionVisualizationOn }
                }
            }
        }
    }
    content: mesquiteTableContent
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
                            myMeshoptimizing.optionVisualizationOn = false
                            if (myMeshoptimizing.metric === qsTr("Mesquite")) {
                                root.content = mesquiteTableContent
                            }
                            else {
                                root.content = surfSmoothTableContent
                            }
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
    QualityColorationWindow 
    {
        id: qualityColorationWindow
    }
    MesquiteOptionWindow
    {
        id: mesquiteOptionWindow
    }
    CreaseDetectionOptionWindow
    {
        id: creaseDetOptionWindow
    }
    SurfaceSmoothingOptionWindow
    {
        id: surfSmoothOptionWindow
    }
    KrigingInABoxOptionWindow
    {
        id: krigingBoxOptionWindow
    }    

    Item
    {
        MeshOptimizing 
        {
            id: myMeshoptimizing
        }
        Component.onCompleted: {
            mesquiteOptionWindow.myMeshoptimizingMes = myMeshoptimizing
            creaseDetOptionWindow.myMeshoptimizingSurfSmooth = myMeshoptimizing
            surfSmoothOptionWindow.myMeshoptimizingSurfSmooth = myMeshoptimizing
            krigingBoxOptionWindow.myMeshoptimizingSurfSmooth = myMeshoptimizing
        }
    }
}
