import QtQuick 2.0
import QtQuick.Controls 1.2
import VtkQuick 1.0
import piper.VtkDisplay 1.0

Rectangle {
    id: root
    anchors.fill: parent
    color: "black"

    VtkDisplay {
        id: myVtkDisplay
    }

    VtkRenderWindow {
        id: myVtkRenderWindow
        anchors.fill: parent
        Component.onCompleted: myVtkDisplay.displayEntitybasedHBM()
    }

}
