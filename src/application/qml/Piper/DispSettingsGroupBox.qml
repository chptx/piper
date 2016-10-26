import QtQuick 2.0
import QtQuick.Controls 1.4
import QtQuick.Layouts 1.0

GroupBox
{
    title: "Display settings"
    GridLayout
    {
        anchors.centerIn: parent
        Button
        {
            Layout.row: 0
            Layout.column : 0
            iconSource: "qrc:///icon/display-config.png"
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
            iconSource: "qrc:///icon/display-config.png"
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
            iconSource: "qrc:///icon/picker-node.png"
            onClicked:
            {
                if (checked) contextVtkDisplay.PickCameraFocus();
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
            Layout.row: 1
            Layout.column : 0
            iconSource: "qrc:///icon/display-config.png"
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
            Layout.column : 1
            iconSource: "qrc:///icon/display-config.png"
            tooltip: "Toggle see element normals"
            checkable: true
            checked: buttonRenderNormals.checked = contextVtkDisplay.renderNormals
            onClicked :  
            {
                var checkedBefore = checked;
                contextVtkDisplay.renderNormals = buttonRenderNormals.checked
                if (checkedBefore != contextVtkDisplay.renderNormals) // this means setting normals was unsuccessful
                    context.logWarning("Displaying normals requires a graphics hardware supporting OpenGL standard version 3.2. Such hardware was not detected, we apologize for the incovenience.")

            }
            Component.onCompleted : checked = contextVtkDisplay.renderNormals
            Connections
            {
                target: contextVtkDisplay
                onRenderNormalsChanged : buttonRenderNormals.checked = contextVtkDisplay.renderNormals
            }
        }
    }
}

