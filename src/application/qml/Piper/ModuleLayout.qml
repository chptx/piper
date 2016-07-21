import QtQuick 2.3
import QtQuick.Controls 1.3
import QtQuick.Layouts 1.2
import QtGraphicalEffects 1.0
import Piper 1.0
import VtkQuick 1.0
import piper.VtkDisplay 1.0

RowLayout {
    property Component content : Label {text:"No content"}
    property Component toolbar : Label {text:"No toolbar"}
    property Component defaultViewerContent : // default viewer content using VtkDisplay
    Component
    {
        Rectangle
        {
            anchors.fill: parent
            id: splitViewDisplayTools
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
                id: metaEditorRenderWindow
                objectName : "metadataEditorRenderWindow"
                anchors.fill : parent
                Component.onCompleted :
                {
                    contextVtkDisplay.frameBuffer = metaEditorRenderWindow
                    context.loadDataIntoDisplay(true, true, true, true); // in case it were not loaded yet (if it was, context will check it and won't do it again)
                }
            }
        }
    }

    Loader {
        Layout.fillWidth: true
        Layout.fillHeight: true
        sourceComponent: content
    }

    Loader {
        Layout.rightMargin: 5
        Layout.minimumWidth: 80
        Layout.fillHeight: true
        anchors.top: parent.top
        sourceComponent: toolbar
    }
}


