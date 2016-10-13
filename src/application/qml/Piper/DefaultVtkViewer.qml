import QtQuick 2.3
import VtkQuick 1.0

Rectangle {
    anchors.fill: parent
    color: "dimgray"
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
