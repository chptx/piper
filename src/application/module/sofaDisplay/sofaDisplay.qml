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
	//	sofaScene.statusChanged.connect(update)
    }

//	function sendToPost(newstatus) {
 //        console.log("Sending to post: " +newstatus)
  //   }

	SplitView {
		id: splitViewDisplayTools
		anchors.fill: parent
        orientation: Qt.Vertical
		RowLayout {
			id: displayTools
			Layout.alignment: Qt.AlignTop
			  		  
		//    ScrollView {
		//		Layout.fillWidth: true
		//		Layout.preferredHeight: 100

				TableView  {
					id : listView
					clip: true
					//Component.onCompleted: myListModel.selectedId = currentIndex
					//onCurrentIndexChanged: myListModel.selectedId = currentIndex

				//	onCountChanged: {
				//		if(currentIndex >= count)
				//			currentIndex = -1;
				//	 }
					width: 180
					height: 100
					Layout.minimumHeight: 100
					Layout.fillHeight: true
					Layout.fillWidth: true
					anchors.fill: parent
					model: mySofaDisplay.SofaEntities(sofaScene)
					//highlight: Rectangle { color: "lightsteelblue"; radius: 5 }
					focus: true
					
						function sendToPost(newstatus) {
							 listView.model=mySofaDisplay.SofaEntities(sofaScene);
						   }

					 Component.onCompleted: {
						sofaScene.statusChanged.connect(sendToPost)
						}
						 TableViewColumn {
                            role: "text"
                            title: "Title"
                            width: 100
                        }
                        headerVisible:false
                        selectionMode:SelectionMode.MultiSelection
                        
                        onActivated:{
                            console.log("item activated : "+index)
                            console.log("item activated name :"+listView.model.data(index))
                            console.log("item activated name :"+listView.model.getData(index))
                            sofaScene.onSetDataValue("@/"+listView.model.getData(index)+".activated", true)
                        }
                        onClicked:{
                            console.log("item activated : "+index)
                            console.log("item activated name :"+listView.model.data(index))
                            console.log("item activated name :"+listView.model.getData(index))
                            if(listView.selection.contains(index)):
                                sofaScene.onSetDataValue("@/"+listView.model.getData(index)+".activated", false)
                        }                     
                        onSelectionChanged() :{
                            console.log("selection changed")
                        }
		//			delegate: Item {
		//			Layout.fillWidth: true
		//				anchors.left: parent.left
		//				anchors.right: parent.right
		//				//anchors.leftMargin: depth * rowHeight
		//				height: 40
						

					

//						Text {
//							text: name 
//							Layout.fillWidth: true
//							Layout.preferredHeight: 40

//							MouseArea {
//								anchors.fill: parent
//								onClicked: listView.currentIndex = index
//							}
			//			}
						
			//		}

				}
			//}
                columnLayout {    
        Button {
            id: displayToolsBtn
            anchors.top: top
            anchors.right: right
            text: "none"
            tooltip: "clear selection"
      
                    onClicked: {
                        console.log("clear selection")
                        listView.selection.clear()
                        for(int i=0;i<listView.model.size();i++){
                            sofaScene.onSetDataValue("@/"+listView.model.getData(i)+".activated", false)
                        }
                    }
        }

            Button {
            id: displayToolsBtn
            anchors.top: top
            anchors.right: right
            text: "all"
            tooltip: "select all"
      
                    onClicked: {
                        console.log("select all")
                        listView.selection.selectAll()
                        for(int i=0;i<listView.model.size();i++){
                            sofaScene.onSetDataValue("@/"+listView.model.getData(i)+".activated", true)
                        }                        
                    }
        }
        
            Button {
            id: displayToolsBtn
            anchors.top: top
            anchors.right: right
            text: "invert"
            tooltip: "invert selection"
      
                    onClicked: {
                        console.log("invert selection")
                        for(int i=0;i<listView.model.size();i++){ // ou voir listView.selection.forEach(callback) 
                            if(listView.selection.contains(i)):
                                listView.selection.deselect(i)
                            else:
                                listView.selection.select(i)
                            //sofaScene.onSetDataValue("@/"+listView.model.getData(i)+".activated", false)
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
       // onClicked: {
            //displayTools.visible = !displayTools.visible;
	//		console.log("toto")
		//	console.log(sofaScene.onDataValue("@/origin.name"))
	//		console.log(sofaScene.onDataValue("@/origin.id"))
		//	console.log(sofaScene.onDataValue("@/saloute.id"))
      //  }

                onClicked: {
					console.log("taaaaa taaaaaaaa")
				//	console.log(mySofaDisplay.test(sofaScene))
				//	console.log(mySofaDisplay.SofaEntities(sofaScene))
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
