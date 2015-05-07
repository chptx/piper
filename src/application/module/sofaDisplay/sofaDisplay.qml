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
		if (Qt.resolvedUrl(sofaScene.source) === "file:sceneDisplay.py")
			sofaScene.reload()
		else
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

				TableView  {
					id : listView
					clip: true

					width: 180
					height: 100
					Layout.minimumHeight: 100
					Layout.fillHeight: true
					Layout.fillWidth: true
					anchors.fill: parent
					model: mySofaDisplay.SofaEntities(sofaScene)

					focus: true
					
						function sendToPost(newstatus) {
							if(sofaScene){
							listView.model=mySofaDisplay.SofaEntities(sofaScene);
								for(var i=0;i<listView.model.length;i++){ 
									if(sofaScene.onDataValue("@/"+listView.model[i]+".activated")){
										listView.selection.select(i)
										}
									}
							}
						   }
						function activateItem(index) {
							sofaScene.onSetDataValue("@/"+listView.model[index]+".activated", true)
						}
						function processClickedItem(index) {
							if(listView.selection.contains(index)){
								sofaScene.onSetDataValue("@/"+listView.model[index]+".activated", true)
								}
							else {
							   sofaScene.onSetDataValue("@/"+listView.model[index]+".activated", false)
							}
						}

					 Component.onCompleted: {
						sofaScene.statusChanged.connect(sendToPost)
						for(var i=0;i<listView.model.length;i++){ 
								if(sofaScene.onDataValue("@/"+listView.model[i]+".activated")){
									listView.selection.select(i)
									}
								}
						}
						 TableViewColumn {
							role: "text"
							title: "Title"
							width: 100
						}
						headerVisible:false
						selectionMode:SelectionMode.MultiSelection
						selection.onSelectionChanged :{
						}
						onClicked:processClickedItem(row)        
						onDoubleClicked:processClickedItem(row)        
				}

	ColumnLayout {    
		Button {
			id: clearSelectionBtn
			anchors.top: top
			anchors.right: right
			text: "none"
			tooltip: "clear selection"
	  
					onClicked: {
						listView.selection.clear()
						for(var i=0;i<listView.model.length;i++){
							sofaScene.onSetDataValue("@/"+listView.model[i]+".activated", false)
						}
					}
		}

			Button {
			id: selectAllBtn
			anchors.top: top
			anchors.right: right
			text: "all"
			tooltip: "select all"
	  
					onClicked: {
						listView.selection.selectAll()
						for(var i=0;i<listView.model.length;i++){
							sofaScene.onSetDataValue("@/"+listView.model[i]+".activated", true)
						}                        
					}
		}
		
			Button {
			id: invertSelectionBtn
			anchors.top: top
			anchors.right: right
			text: "invert"
			tooltip: "invert selection"
	  
					onClicked: {
						for(var i=0;i<listView.model.length;i++){ // ou voir listView.selection.forEach(callback) 
							if(listView.selection.contains(i)){
								listView.selection.deselect(i)
								sofaScene.onSetDataValue("@/"+listView.model[i]+".activated", false)
								}
							else{
								listView.selection.select(i)
								sofaScene.onSetDataValue("@/"+listView.model[i]+".activated", true)
							}
						}
					}
		}
		Button {
			id: clipPlaneBtn
			anchors.top: top
			anchors.right: right
			text: "clipPlane"
			tooltip: "activate ClippingPlane"
					onClicked: {
					  if(sofaScene.status == 1 && sofaScene.onDataValue("@/Clip.name")){
						 sofaScene.onSetDataValue("@/Clip.active",!sofaScene.onDataValue("@/Clip.active"))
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
				}
	}
		
}
