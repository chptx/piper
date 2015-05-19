import QtQuick 2.0
import QtQuick.Layouts 1.0
import Qt.labs.settings 1.0
import QtQuick.Controls 1.2
import QtQuick.Dialogs 1.1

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

        sofaScene.statusChanged.connect(updateListViewModelNSelection)
        sofaScene.statusChanged.connect(resetSceneAndMenus)
        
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
                            listView.enabled = true
                            entitiesButtonsColumn.enabled = true
                        }
                    }
                    RadioButton { text: "FullModel"; exclusiveGroup: radioGroup; checked: true ; 
                        onClicked:{
                            setEntitiesActivated(false)
                            setFullModelActivated(true)
                            listView.enabled = false
                            entitiesButtonsColumn.enabled = false
                        }
                    }
                     CheckBox { id: displayQualityChkBx ; text: "DisplayQuality"; checked: false; 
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
                    CheckBox { text: "DrawQualityWithLight"; checked: false; 
                        onClicked:
                        {
                                setQualityLightActivated(checked)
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
                    ColumnLayout {
                        id: entitiesButtonsColumn
                        // anchors.fill: parent
                        enabled:false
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
                    }
		            Button {
			            id: clipPlaneBtn
			            anchors.top: top
			            anchors.right: right
			            text: "clipPlane"
                        tooltip: "activate ClippingPlane"
                        checkable : true
                        checked: true

			            onClicked: {
				            if(sofaScene && sofaScene.status == 1 && sofaScene.onDataValue("@/Clip.name")){
					            sofaScene.onSetDataValue("@/Clip.active",!sofaScene.onDataValue("@/Clip.active"))
                                clipPlaneBtn.checked=sofaScene.onDataValue("@/Clip.active")
				            }

			            }
		            }
                     Button {
		                    id: saveQualityToFile
		                    anchors.top: top
		                    anchors.right: right
		                    text: "saveQualityToFile"
		                    tooltip: "saveQualityToFile"
	  
		                    onClicked: {
                                setQualityActivated(true)
                                displayQualityChkBx.checked=true
                                setElementDisplayActivated(false)
                                saveQualityDialog.open()
		                    }
		                }
	            }

			    TableView  {
				    id : listView
				    clip: true

				//    width: 180
				//    height: 100
				    Layout.minimumHeight: 100
                    enabled: false
				    Layout.fillHeight: true
				    Layout.fillWidth: true
                    anchors.right: elementBox.left
                    anchors.top: parent.top
                    anchors.bottom: parent.bottom
				    anchors.left: buttonsColumn.right
				    model: mySofaDisplay.SofaEntities(sofaScene)

				    focus: false
					

				    function activateItem(index) {
                        if(sofaScene && sofaScene.status == 1 && sofaScene.onDataValue("@/"+listView.model[index]+".name")){
					        sofaScene.onSetDataValue("@/"+listView.model[index]+".activated", true)
                        }
				    }
				    function processClickedItem(index) {
                        if(sofaScene && sofaScene.status == 1 && sofaScene.onDataValue("@/"+listView.model[index]+".name")){
					        if(listView.selection.contains(index)){
    						    sofaScene.onSetDataValue("@/"+listView.model[index]+".activated", true)
                            }
					        else {
						        sofaScene.onSetDataValue("@/"+listView.model[index]+".activated", false)
					        }
                        }
				    }

				    Component.onCompleted: {
				     //  sofaScene.statusChanged.connect(updateListViewModelNSelection)
                      //  if(sofaScene && sofaScene.status == 1){ 
				      //      for(var i=0;i<listView.model.length;i++){ 
					//	            if(sofaScene.onDataValue("@/"+listView.model[i]+".activated")){
					//		            listView.selection.select(i)
					//		            }
					//	            }
                    //    }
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
                ColumnLayout {
                    anchors.fill: parent
                    CheckBox { text: "1d Bars"; checked: true; 
                            onClicked:
                            {
                                setElementTypeActivated("bars",checked)
                            }
                    }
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
                    CheckBox { text: "3d Pentahedra"; checked: true; 
                            onClicked:
                            {
                                setElementTypeActivated("pentahedra",checked)
                            }
                    }
                    CheckBox { text: "3d Pyramids"; checked: true; 
                            onClicked:
                            {
                                setElementTypeActivated("pyramids",checked)
                            }
                    }
                }
            }
            GroupBox {
                id:items
                title: "items"
                ColumnLayout {
                    anchors.fill: parent
                    CheckBox { text: "ControlPoints"; checked: true; 
                            onClicked:
                            {
                                setItemActivated("controlPoints",checked)
                            }
                    }
                    CheckBox { text: "Landmarks"; checked: true; 
                            onClicked:
                            {
                                    setItemActivated("landmarks",checked)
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
   

     FileDialog {
        id: saveQualityDialog
        title: qsTr("save quality in directory")
		selectMultiple: false
        selectExisting: true
		selectFolder: true
        onAccepted: {
            mySofaDisplay.setSaveQualityPath(sofaScene,saveQualityDialog.fileUrl)
            setWriteToFileActivated(true)
            sofaScene.reset() //reset de t=0 ; writestate enregistre sinon a chaque iteration ; ici on set volontairement des valeurs de time et period permetant de n'enregistrer que a la premiere iteration
            sofaScene.step()
            setWriteToFileActivated(false)
        }
    }


    function resetSceneAndMenus(){
        sofaScene.init(); //otherwise the following desactivated nodes would not be inited by sofa visitor and would lead to segfault in visualmodel 
        setEntitiesActivated(false)
        setFullModelActivated(true)
        listView.enabled = false
        entitiesButtonsColumn.enabled = false
        setQualityActivated(false)
        setElementDisplayActivated(true)
        setEdgesActivated(true)
        setQualityLightActivated(false)
        setWriteToFileActivated(false)
     //   sofaScene.reset();
    }

    function updateListViewModelNSelection(newstatus) {
	if(sofaScene){
	listView.model=mySofaDisplay.SofaEntities(sofaScene);
		for(var i=0;i<listView.model.length;i++){ 
			if(sofaScene.status == 1 && sofaScene.onDataValue("@/"+listView.model[i]+".activated")){
				listView.selection.select(i)
				}
			}
	}
}
    function setElementTypeActivated(elemType,state){
        if(sofaScene && sofaScene.status == 1){
            if(sofaScene.onDataValue("@/fullModel/"+elemType+".name"))
                sofaScene.onSetDataValue("@/fullModel/"+elemType+".activated", state)
            for(var i=0;i<listView.model.length;i++){
                if(sofaScene.onDataValue("@/"+listView.model[i]+"/"+elemType+".name"))
	                sofaScene.onSetDataValue("@/"+listView.model[i]+"/"+elemType+".activated", state)
            }   
        }
    }

     function setItemActivated(item,state){
        if(sofaScene && sofaScene.status == 1){
            if(sofaScene.onDataValue("@/"+item+".name"))
                sofaScene.onSetDataValue("@/"+item+".activated", state)
        }
    }

             
   /*  function setSaveQualityPath(path){
         console.log(toLocalFile(path))
        if(sofaScene && sofaScene.status == 1){
            for(var i=0;i<mySofaDisplay.elementTypes().length;i++)
            {
                if(sofaScene.onDataValue("@/fullModel/"+mySofaDisplay.elementTypes()[i]+"/QualityMetricCompute/writeToFile/WriteState.name")){
                    sofaScene.onSetDataValue("@/fullModel/"+mySofaDisplay.elementTypes()[i]+"/QualityMetricCompute/writeToFile/WriteState.filename", path.toLocalFile()+"/"+mySofaDisplay.elementTypes()[i]+".txt")
                    sofaScene.reinitComponent("@/fullModel/"+mySofaDisplay.elementTypes()[i]+"/QualityMetricCompute/writeToFile/WriteState") //prise en compte du nouveau path par le composant writestate
                }
            }
        }
    }*/

    function setQualityActivated(state){
        if(sofaScene && sofaScene.status == 1){
            for(var i=0;i<mySofaDisplay.elementTypes().length;i++)
            {
                if(sofaScene.onDataValue("@/fullModel/"+mySofaDisplay.elementTypes()[i]+"/displayQuality.name"))
                    sofaScene.onSetDataValue("@/fullModel/"+mySofaDisplay.elementTypes()[i]+"/displayQuality.activated", state)
                for(var j=0;j<listView.model.length;j++){
                    if(sofaScene.onDataValue("@/"+listView.model[j]+"/"+mySofaDisplay.elementTypes()[i]+"/displayQuality.name"))
                        sofaScene.onSetDataValue("@/"+listView.model[j]+"/"+mySofaDisplay.elementTypes()[i]+"/displayQuality.activated", state)
                } 
            }
        }
    }

    
    function setQualityLightActivated(state){
        if(sofaScene && sofaScene.status == 1){
            for(var i=0;i<mySofaDisplay.elementTypes().length;i++)
            {
                if(sofaScene.onDataValue("@/fullModel/"+mySofaDisplay.elementTypes()[i]+"/displayQuality/dataDisplayTopo.name"))
                    sofaScene.onSetDataValue("@/fullModel/"+mySofaDisplay.elementTypes()[i]+"/displayQuality/dataDisplayTopo.drawWithLight", state)
                for(var j=0;j<listView.model.length;j++){
                    if(sofaScene.onDataValue("@/"+listView.model[j]+"/"+mySofaDisplay.elementTypes()[i]+"/displayQuality/dataDisplayTopo.name"))
                        sofaScene.onSetDataValue("@/"+listView.model[j]+"/"+mySofaDisplay.elementTypes()[i]+"/displayQuality/dataDisplayTopo.drawWithLight", state)
                } 
            }
        }
    }

    function setElementDisplayActivated(state){
        if(sofaScene && sofaScene.status == 1){
            for(var i=0;i<mySofaDisplay.elementTypes().length;i++)
            {
                if(sofaScene.onDataValue("@/fullModel/"+mySofaDisplay.elementTypes()[i]+"/displayElement.name"))
                    sofaScene.onSetDataValue("@/fullModel/"+mySofaDisplay.elementTypes()[i]+"/displayElement.activated", state)
                for(var j=0;j<listView.model.length;j++){
                    if(sofaScene.onDataValue("@/"+listView.model[j]+"/"+mySofaDisplay.elementTypes()[i]+"/displayElement.name"))
	                    sofaScene.onSetDataValue("@/"+listView.model[j]+"/"+mySofaDisplay.elementTypes()[i]+"/displayElement.activated", state)
                } 
            }
        }
    }

    function setEdgesActivated(state){
        if(sofaScene && sofaScene.status == 1){
            for(var i=0;i<mySofaDisplay.elementTypes().length;i++)
            {
                if(sofaScene.onDataValue("@/fullModel/"+mySofaDisplay.elementTypes()[i]+"/displayEdge.name"))
                    sofaScene.onSetDataValue("@/fullModel/"+mySofaDisplay.elementTypes()[i]+"/displayEdge.activated", state)
                for(var j=0;j<listView.model.length;j++){
                    if(sofaScene.onDataValue("@/"+listView.model[j]+"/"+mySofaDisplay.elementTypes()[i]+"/displayEdge.name"))
	                    sofaScene.onSetDataValue("@/"+listView.model[j]+"/"+mySofaDisplay.elementTypes()[i]+"/displayEdge.activated", state)
                } 
            }
        }
    }

    function setWriteToFileActivated(state){
        if(sofaScene && sofaScene.status == 1){
            for(var i=0;i<mySofaDisplay.elementTypes().length;i++)
            {
                if(sofaScene.onDataValue("@/fullModel/"+mySofaDisplay.elementTypes()[i]+"/QualityMetricCompute/writeToFile.name"))
                    sofaScene.onSetDataValue("@/fullModel/"+mySofaDisplay.elementTypes()[i]+"/QualityMetricCompute/writeToFile.activated", state)
            }
        }
    }

    function setEntitiesActivated(entityState) {
        if(sofaScene && sofaScene.status == 1){
            for(var i=0;i<listView.model.length;i++){
                if(sofaScene.onDataValue("@/"+listView.model[i]+".name"))
	                sofaScene.onSetDataValue("@/"+listView.model[i]+".activated", entityState)
            }         
        }
    }

    function setFullModelActivated(modelState) {
        if(sofaScene && sofaScene.status == 1 && sofaScene.onDataValue("@/fullModel.name")){
            sofaScene.onSetDataValue("@/fullModel.activated", modelState)
        }
    }

    function setSelectedEntitiesActivated(){
        if(sofaScene && sofaScene.status == 1){
            for(var i=0;i<listView.model.length;i++){ // ou voir listView.selection.forEach(callback)
                if(sofaScene.onDataValue("@/"+listView.model[i]+".name")){
		        if(listView.selection.contains(i)){
			        sofaScene.onSetDataValue("@/"+listView.model[i]+".activated", true)
			        }
		        else{
			        sofaScene.onSetDataValue("@/"+listView.model[i]+".activated", false)
		        }
            }
            }
        }
    }

    function invertNSetSelectedEntitiesActivated(){
        if(sofaScene && sofaScene.status == 1){
            for(var i=0;i<listView.model.length;i++){ // ou voir listView.selection.forEach(callback) 
                if(sofaScene.onDataValue("@/"+listView.model[i]+".name")){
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
    }
}
