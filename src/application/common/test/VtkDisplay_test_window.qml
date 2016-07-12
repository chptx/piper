import QtQuick 2.3
import QtQml 2.2
import VtkQuick 1.0
import piper.VtkDisplay 1.0


    Rectangle
    {
        id: rect
        width : 800; height: 800; color: "red"
        VtkRenderWindow{
            id: framebuffer
            objectName : "framebuffer"
            anchors.fill : parent
            Component.onCompleted : {
                test_display.frameBuffer = framebuffer
            }
        }
    }