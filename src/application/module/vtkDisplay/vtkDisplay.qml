import QtQuick 2.0
import QtQuick.Controls 1.2
import VtkQuick 1.0
import piper.VtkDisplay 1.0

Rectangle {
	objectName: "VtkDisplayModuleRoot"
    id: root
    anchors.fill: parent
    color: "black"

    VtkRenderWindow {
		objectName: "VtkDisplayRenderWindow"
        id: myVtkRenderWindow
        anchors.fill: parent
		Component.onCompleted : {
			myVtkDisplay.initialize()
			myVtkDisplay.loadContextData()
			myVtkDisplay.display()
		}
    }

	VtkDisplay{
		id: myVtkDisplay
	}

}
