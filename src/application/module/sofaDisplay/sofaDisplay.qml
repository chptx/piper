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
        sofaScene.statusChanged.connect(resetScene)
	}

	SplitView {
		id: splitViewDisplayTools
		anchors.fill: parent
		orientation: Qt.Vertical

        Rectangle {

            Layout.fillWidth: true
            height:150
                   
            TabView {
                id: tabView
                anchors.fill: parent
           //     anchors.margins: UI.margin
            //    tabPosition: UI.tabPosition
                Layout.fillWidth: true
                Layout.minimumHeight: 150
                Layout.preferredHeight: 150

                Tab {
title: "Quality Options"
                               Layout.fillWidth: true
                        //         anchors.fill: parent
                    QualityOptionsTab {
                        id: myQualityOptionsTab
                    }
                }
                Tab {
title: "Tools"
                               Layout.fillWidth: true
                      //           anchors.fill: parent
                    DisplayToolsTab {
                        id: myDisplayToolsTab
                    }
                }
                Tab {
                    title: "Display Options"
                    Layout.fillWidth: true
                    //  anchors.fill: parent
                    DisplayOptionsTab {
                        id: myDisplayOptionsTab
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
            mySofaDisplay.setWriteToFileActivated(true)
            sofaScene.reset() //reset de t=0 ; writestate enregistre sinon a chaque iteration ; ici on set volontairement des valeurs de time et period permetant de n'enregistrer que a la premiere iteration
            sofaScene.step()
            mySofaDisplay.setWriteToFileActivated(false)
        }
    }

     function resetScene(){
        sofaScene.init(); //otherwise the following desactivated nodes would not be inited by sofa visitor and would lead to segfault in visualmodel 
        mySofaDisplay.setEntitiesActivated(sofaScene,false)
        mySofaDisplay.setFullModelActivated(sofaScene,true)
        mySofaDisplay.setQualityActivated(sofaScene,false)
        mySofaDisplay.setElementDisplayActivated(sofaScene,true)
        mySofaDisplay.setEdgesActivated(sofaScene,true)
        mySofaDisplay.setQualityLightActivated(sofaScene,false)
        mySofaDisplay.setWriteToFileActivated(sofaScene,false)
     //   sofaScene.reset();
    }
/*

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
    */
             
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
     /*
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
    }*/
}
