import QtQuick 2.0
import QtQuick.Controls 1.2
import VtkQuick 1.0
import piper.VtkDisplay 1.0
import QtQuick.Layouts 1.0
import Qt.labs.settings 1.0

import "../sofaDisplay"

import piper.VtkDisplay 1.0

SplitView {
    anchors.fill: parent
	orientation: Qt.Vertical

	Rectangle{
		id: controlPanel
        anchors.top: parent.top
        height: 300
		Layout.maximumHeight : 300
		color : "grey"

    TabView {
            //color: "grey"
            id: tabView
            anchors.fill: parent
            Layout.fillWidth: true

            Tab {
                title: "Display Options"
                    Layout.fillWidth: true
            }
            Tab {
                title: "Tools"
                    Layout.fillWidth: true
                   
            }
            Tab {
            title: "Quality Options"
                    Layout.fillWidth: true
            
            
        Button{
                id: computeQual
               
            }
            QualityOptionsTab {
                id: myQualityOptionsTab
            }
       }

    }
}
            
    Rectangle {
        anchors.top: controlPanel.bottom
        Layout.minimumHeight: 500
		id: vtkRenderer
        color: "black"

        VtkRenderWindow {
		    objectName: "VtkDisplayRenderWindow"
            id: myVtkRenderWindow
            anchors.fill: parent
        }

	    VtkDisplay{
		    id: myVtkDisplay
		    frameBuffer: myVtkRenderWindow
		    Component.onCompleted : {
			    myVtkDisplay.initialize()
			    myVtkDisplay.loadContextData()
			    myVtkDisplay.display()
		    }
	    }
     }//vtkRenderer
}//Splitview

