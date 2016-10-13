import QtQuick 2.3
import QtGraphicalEffects 1.0
import VtkQuick 1.0

Rectangle {
    anchors.fill: parent
    RadialGradient
    {
        anchors.fill: parent
        gradient: Gradient
        {
            GradientStop { position: 0.0; color: "#2980b9" }
            GradientStop { position: 0.5; color: "#2c3e50" }
        }
        verticalRadius: horizontalRadius
    }
    VtkRenderWindow
    {
        id: renderWindow
        objectName : "metadataEditorRenderWindow"
        anchors.fill : parent
        Component.onCompleted :
        {
            contextVtkDisplay.frameBuffer = renderWindow
            context.loadDataIntoDisplay(true, true, true, true); // in case it were not loaded yet (if it was, context will check it and won't do it again)
        }
    }
}
