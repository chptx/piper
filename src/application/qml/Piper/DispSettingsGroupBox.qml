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
            tooltip: "Use parallel projection"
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
            id: buttonRenderEdges
            Layout.row: 1
            Layout.column : 0
            iconSource: "qrc:///icon/display-config.png"
            tooltip: "See element edges"
            checkable: true
            onClicked :  contextVtkDisplay.renderEdges = buttonRenderEdges.checked
            Component.onCompleted : checked = contextVtkDisplay.renderEdges
            Connections
            {
                target: contextVtkDisplay
                onRenderEdgesChanged : buttonRenderEdges.checked = contextVtkDisplay.renderEdges
            }
        }
    }
}

