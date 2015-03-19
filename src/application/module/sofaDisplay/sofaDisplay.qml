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

	ListModel {
	id : myListModel
    ListElement {
        name: "Bill Smith"
        number: "555 3264"
    }
    ListElement {
        name: "John Brown"
        number: "555 8426"
    }
    ListElement {
        name: "Sam Wise"
        number: "555 0473"
    }
}

    layer.enabled: true

    Component.onCompleted: {
        sofaScene.source = "file:sceneDisplay.py";
        visible = true;
    }

	SplitView {
		id: splitViewDisplayTools
		anchors.fill: parent
        orientation: Qt.Vertical
		RowLayout {
			id: displayTools
			Layout.alignment: Qt.AlignTop

		  
		    ScrollView {
				Layout.fillWidth: true
				Layout.preferredHeight: 100

				ListView {
					id : listView
					clip: true
					//Component.onCompleted: myListModel.selectedId = currentIndex
					//onCurrentIndexChanged: myListModel.selectedId = currentIndex

					onCountChanged: {
						if(currentIndex >= count)
							currentIndex = -1;
					 }
					width: 180
					height: 100
					Layout.minimumHeight: 100
					Layout.fillHeight: true
					Layout.fillWidth: true
					anchors.fill: parent
					model: myListModel
					highlight: Rectangle { color: "lightsteelblue"; radius: 5 }
					focus: true
					delegate: Item {
					Layout.fillWidth: true
						anchors.left: parent.left
						anchors.right: parent.right
						//anchors.leftMargin: depth * rowHeight
						height: 40
						

					

						Text {
							text: name 
							Layout.fillWidth: true
							Layout.preferredHeight: 40

							MouseArea {
								anchors.fill: parent
								onClicked: listView.currentIndex = index
							}
						}
						
					}

				}
			}
		}
		RowLayout {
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
		}
	}
   

	Button {
		id: displayToolsBtn
		anchors.top: top
        anchors.left: left
        text: "Display tools"
        tooltip: "show/hide Display tools"
        checkable: true
        checked: displayTools.visible
        onClicked: {
            //displayTools.visible = !displayTools.visible;
			console.log("toto")
			console.log(sofaScene.onDataValue("@/origin.name"))
			console.log(sofaScene.onDataValue("@/origin.id"))
		//	console.log(sofaScene.onDataValue("@/saloute.id"))
        }

              //  onClicked: {
			//		console.log(mySofaDisplay.test(sofaScene))
                    //console.log(sofaScene.dumpGraph())
					//console.log(sofaScene.onDataValue("@/smoother/smoother.activated"))
					//console.log(sofaScene.onDataValue("@/smoother.activated"))
					//sofaScene.setDataValue("@/smoother.activated", false);
					//console.log(sofaScene.onDataValue("@/smoother/smoother.nb_iterations"))
					
             //   }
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
