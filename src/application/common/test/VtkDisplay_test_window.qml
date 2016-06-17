import QtQuick 2.3
import QtQml 2.2
import QtQuick.Controls 1.4
import QtQuick.Controls.Styles 1.3
import QtQuick.Layouts 1.1
import QtQuick.Dialogs 1.1
import Qt.labs.settings 1.0

ApplicationWindow
{
   width: 800
   height: 800

    Rectangle
    {
        id: rect
        anchors.fill: parent

        VtkRenderWindow{
            id: framebuffer
            objectName : "framebuffer"
            anchors.fill : parent
            Component.onCompleted : {
                test_display.frameBuffer = framebuffer
            }
        }
    }
}