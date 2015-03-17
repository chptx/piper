import QtQuick 2.0
import QtQuick.Layouts 1.0
import Qt.labs.settings 1.0
import QtQuick.Controls 1.2

import SofaBasics 1.0
import SofaTools 1.0
import SofaWidgets 1.0

import piper.SofaDisplay 1.0

Item {

 SofaDisplay {
        id: mySofaDisplay
    }

    layer.enabled: true

    Component.onCompleted: {
        sofaScene.source = "file:sceneDisplay.py";
        visible = true;
    }



    DynamicSplitView {
        id: dynamicSplitView
        anchors.fill: parent
        uiId: 1
        sourceComponent: Component {
            DynamicContent {
                defaultContentName: "Viewer"
                sourceDir: "qrc:/SofaWidgets"
                properties: {"scene": sofaScene}
            }
        }
    }


	 Button {
                id: applyButton
                Layout.alignment: Qt.AlignRight
                text: "Apply"
                onClicked: {
					console.log(mySofaDisplay.test(sofaScene))
                    //console.log(sofaScene.dumpGraph())
					//console.log(sofaScene.onDataValue("@/smoother/smoother.activated"))
					//console.log(sofaScene.onDataValue("@/smoother.activated"))
					//sofaScene.setDataValue("@/smoother.activated", false);
					//console.log(sofaScene.onDataValue("@/smoother/smoother.nb_iterations"))
					
                }
            }
        


//    RowLayout {
//        anchors.fill: parent
//        spacing: 0

//        Viewer {
//            Layout.fillWidth: true
//            Layout.fillHeight: true
//            scene: sofaScene
//        }

//        ToolPanel {
//            Layout.preferredWidth: 300
//            Layout.fillHeight: true
//            scene: sofaScene
//        }

//    }

}
