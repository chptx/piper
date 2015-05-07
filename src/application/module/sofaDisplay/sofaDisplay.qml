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

 Rectangle {
                Layout.fillWidth: true
                //Layout.fillHeight: true
               // anchors.fill: parent
               
               height:childrenRect.height
        ColumnLayout {
            
            Layout.alignment: Qt.AlignTop
            Rectangle {
                Layout.fillWidth: true
                //Layout.fillHeight: true
               // anchors.fill: parent
               
               height:childrenRect.height

                GroupBox {
           
                Layout.fillWidth: true
               // anchors.fill: parent

                RowLayout {
                 //   anchors.fill: parent
                    ExclusiveGroup { id: radioGroup }

                    RadioButton { text: "Entities"; exclusiveGroup: radioGroup ; 
                        onClicked:{
                            setEntitiesActivated(true)
                            setSelectedEntitiesActivated()
                            setFullModelActivated(false)
                            listView.setEnabled(true)
                        }
                    }
                    RadioButton { text: "FullModel"; exclusiveGroup: radioGroup; checked: true ; 
                        onClicked:{
                            setEntitiesActivated(false)
                            setFullModelActivated(true)
                            listView.setEnabled(false)
                        }
                    }
                     CheckBox { text: "DisplayQuality"; checked: false; 
                        onClicked:
                        {
                                setQualityActivated(checked)
                                setElementDisplayActivated(!checked)
                        } 
                    }
                    CheckBox { text: "DisplayEdges"; checked: true; 
                        onClicked:
                        {
                                setEdgesActivated(checked)
                        } 
                    }

                }
                }
            }
		    RowLayout {
			    id: displayTools
			    Layout.alignment: Qt.AlignTop
                //anchors.fill: parent

                ColumnLayout {
                    id: buttonsColumn
                    // anchors.fill: parent
                    width:childrenRect.width
		            Button {
			            id: clearSelectionBtn
			            anchors.top: top
			            anchors.right: right
			            text: "none"
			            tooltip: "clear selection"
	  
			            onClicked: {
				            listView.selection.clear()
                            setEntitiesActivated(false)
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
                            setEntitiesActivated(true)                       
			            }
		            }
		
		            Button {
		                id: invertSelectionBtn
		                anchors.top: top
		                anchors.right: right
		                text: "invert"
		                tooltip: "invert selection"
	  
		                onClicked: {
                            invertNSetSelectedEntitiesActivated()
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

			    TableView  {
				    id : listView
				    clip: true

				//    width: 180
				//    height: 100
				    Layout.minimumHeight: 100
                    
				    Layout.fillHeight: true
				    Layout.fillWidth: true
                    anchors.right: elementBox.left
                    anchors.top: parent.top
                    anchors.bottom: parent.bottom
				    anchors.left: buttonsColumn.right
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
					    title: "Entities"
					    width: 200
				    }
                    //contentHeader :
                    //headerDelegate :
                    headerVisible:true
                //       sortIndicatorVisible:true
				    selectionMode:SelectionMode.MultiSelection
				    selection.onSelectionChanged :{
				    }
				    onClicked:processClickedItem(row)        
				    onDoubleClicked:processClickedItem(row)        
			    }

            GroupBox {
                id:elementBox
                title: "Element"
                Layout.fillWidth: true
                ColumnLayout {
                    anchors.fill: parent
                        CheckBox { text: "2d Triangles"; checked: true; 
                            onClicked:
                            {
                                    setElementTypeActivated("triangles",checked)
                            }
                    }
                    CheckBox { text: "2d Quads"; checked: true; 
                            onClicked:
                            {
                                    setElementTypeActivated("quads",checked)
                            } 
                    }
                    CheckBox { text: "3d Tetrahedra"; checked: true; 
                            onClicked:
                            {
                                setElementTypeActivated("tetrahedra",checked)
                            }
                    }
                    CheckBox { text: "3d Hexahedra"; checked: true; 
                            onClicked:
                            {
                                setElementTypeActivated("hexahedra",checked)
                            }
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
   

//	Button {
//		id: displayToolsBtn
//		anchors.top: top
//		anchors.left: left
//		text: "Display tools"
//		tooltip: "show/hide Display tools"
//		checkable: true
//		checked: displayTools.visible

//		onClicked: {
//		}
//	}
		
    function setElementTypeActivated(elemType,state){
        sofaScene.onSetDataValue("@/fullModel/"+elemType+".activated", state)
        for(var i=0;i<listView.model.length;i++){
	        sofaScene.onSetDataValue("@/"+listView.model[i]+"/"+elemType+".activated", state)
        }   
    }

    function setQualityActivated(state){
        var elementTypes = ["triangles","quads","tetrahedra","hexahedra"]
        for(var i=0;i<elementTypes.length;i++)
        {
            sofaScene.onSetDataValue("@/fullModel/"+elementTypes[i]+"/displayQuality.activated", state)
            for(var j=0;j<listView.model.length;j++){
                sofaScene.onSetDataValue("@/"+listView.model[j]+"/"+elementTypes[i]+"/displayQuality.activated", state)
            } 
        }
    }

    function setElementDisplayActivated(state){
        var elementTypes = ["triangles","quads","tetrahedra","hexahedra"]
        for(var i=0;i<elementTypes.length;i++)
        {
            sofaScene.onSetDataValue("@/fullModel/"+elementTypes[i]+"/displayElement.activated", state)
            for(var j=0;j<listView.model.length;j++){
	            sofaScene.onSetDataValue("@/"+listView.model[j]+"/"+elementTypes[i]+"/displayElement.activated", state)
            } 
        }
    }

    function setEdgesActivated(state){
        var elementTypes = ["triangles","quads","tetrahedra","hexahedra"]
        for(var i=0;i<elementTypes.length;i++)
        {
            sofaScene.onSetDataValue("@/fullModel/"+elementTypes[i]+"/displayEdge.activated", state)
            for(var j=0;j<listView.model.length;j++){
	            sofaScene.onSetDataValue("@/"+listView.model[j]+"/"+elementTypes[i]+"/displayEdge.activated", state)
            } 
        }
    }


    function setEntitiesActivated(entityState) {
        for(var i=0;i<listView.model.length;i++){
	        sofaScene.onSetDataValue("@/"+listView.model[i]+".activated", entityState)
        }                
    }

    function setFullModelActivated(modelState) {
        sofaScene.onSetDataValue("@/fullModel.activated", modelState)
    }

    function setSelectedEntitiesActivated(){
        for(var i=0;i<listView.model.length;i++){ // ou voir listView.selection.forEach(callback) 
		    if(listView.selection.contains(i)){
			    sofaScene.onSetDataValue("@/"+listView.model[i]+".activated", true)
			    }
		    else{
			    listView.selection.select(i)
			    sofaScene.onSetDataValue("@/"+listView.model[i]+".activated", false)
		    }
        }
    }

    function invertNSetSelectedEntitiesActivated(){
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
