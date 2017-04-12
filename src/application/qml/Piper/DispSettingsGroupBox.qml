import QtQuick 2.0
import QtQuick.Controls 1.4
import QtQuick.Layouts 1.0

GroupBox
{
    title: "Viewer settings"
	flat: true
    GridLayout
    {
        anchors.centerIn: parent
        Button
        {
            Layout.row: 0
            Layout.column : 0
            iconSource: "qrc:///icon/reset-camera.png"
            tooltip: "Reset Camera"
            onClicked:
            {
                contextVtkDisplay.ResetCamera();
            }
        }
        Button
        {
            id: buttonUseParallel
            Layout.row: 0
            Layout.column : 1
            iconSource: "qrc:///icon/parallel-projection.png"
            tooltip: "Toggle use parallel projection"
            checkable: true
            onClicked :  contextVtkDisplay.useParallelProjection = buttonUseParallel.checked
            Component.onCompleted : checked = contextVtkDisplay.useParallelProjection
            Connections
            {
                target: contextVtkDisplay
                onUseParallelProjectionChanged : buttonUseParallel.checked = contextVtkDisplay.useParallelProjection
            }
        }
        Button
        {
            id: buttonPickCenter
            Layout.row: 0
            Layout.column : 2
            tooltip: "Click on a surface of a mesh to set the clicked point as camera rotation center"
            checkable: true
            iconSource: "qrc:///icon/rotation-center.png"
            onClicked:
            {
                if (checked) 
                {
                    contextVtkDisplay.SetPickingType(-1);
                    checked = true; // setting pick type will reset it
                    contextVtkDisplay.PickCameraFocus();
                }
                else contextVtkDisplay.SetPickingType(-1);
            }            
            Connections
            {
                target: contextVtkDisplay
                onPickTargetChanged: buttonPickCenter.checked = false
            }
        }    
        Button
        {
            id: buttonRenderEdges
            Layout.row: 0
            Layout.column : 3
            iconSource: "qrc:///icon/element-edges.png"
            tooltip: "Toggle see element edges"
            checkable: true
            onClicked :  contextVtkDisplay.renderEdges = buttonRenderEdges.checked
            Component.onCompleted : checked = contextVtkDisplay.renderEdges
            Connections
            {
                target: contextVtkDisplay
                onRenderEdgesChanged : buttonRenderEdges.checked = contextVtkDisplay.renderEdges
            }
        }
        Button
        {
            id: buttonRenderNormals
            Layout.row: 1
            Layout.column : 0
            iconSource: "qrc:///icon/element-normal.png"
            tooltip: "Toggle see element normals"
            checkable: true
            checked: buttonRenderNormals.checked = contextVtkDisplay.renderNormals
            onClicked : context.ShowNormals(buttonRenderNormals.checked)
            Component.onCompleted : checked = contextVtkDisplay.renderNormals
            Connections
            {
                target: contextVtkDisplay
                onRenderNormalsChanged : buttonRenderNormals.checked = contextVtkDisplay.renderNormals
            }
        }
        Button
        {
            id: buttonDisplayOriginAxis
            Layout.row: 1
            Layout.column : 1
            iconSource: "qrc:///icon/origin-axis.png"
            tooltip: "Toggle see origin axis"
            checkable: true
            onClicked :  {
                contextMetaManager.displayOriginAxis(buttonDisplayOriginAxis.checked);
                if(checked)
                {
                    contextMetaManager.setDisplayModeActive(64, true); // turn on axes display
                }
            }

            Component.onCompleted : checked = contextVtkDisplay.renderEdges
        }
        Button
        {
            Layout.row: 1
            Layout.column : 2
            iconSource: "qrc:///icon/reset-camera-x.png"
            tooltip: "Set Camera in X Direction"
            onClicked:
            {
                contextVtkDisplay.SetCamera(0);
            }
        }
        Button
        {
            Layout.row: 1
            Layout.column : 3
            iconSource: "qrc:///icon/reset-camera-y.png"
            tooltip: "Set Camera in Y Direction"
            onClicked:
            {
                contextVtkDisplay.SetCamera(1);
            }
        }
        Button
        {
            Layout.row: 2
            Layout.column : 1
            iconSource: "qrc:///icon/reset-camera-z.png"
            tooltip: "Set Camera in Z Direction"
            onClicked:
            {
                contextVtkDisplay.SetCamera(2);
            }
        }
        ModuleToolWindowButton
        {
            Layout.row: 2
            Layout.column : 2
            iconSource: "qrc:///icon/clip.png"
            tooltip: "Clipping Plane"
            toolWindow: clippingPlaneWindow
        }
    }

    ClippingPlaneWindow
    {
        id: clippingPlaneWindow
    }
}

