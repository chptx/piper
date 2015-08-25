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
        busyIndicator:true
        sofaScene.asynchronous = true;

		if (Qt.resolvedUrl(sofaScene.source) === "file:sceneDisplay.py"){
            //context.unloadSofa()
			sofaScene.reload()
        }
		else
			sofaScene.source = "file:sceneDisplay.py";
		visible = true;
        sofaScene.statusChanged.connect(resetScene)
        context.modelChanged.connect(resetSofa)

	}
    Component.onDestruction: {
        sofaScene.source = "file:empty.scn";
    }

	SplitView {
		id: splitViewDisplayTools
		anchors.fill: parent
		orientation: Qt.Vertical

        Rectangle {

            Layout.fillWidth: true
            height:250
                   
            TabView {
                id: tabView
                anchors.fill: parent
           //     anchors.margins: UI.margin
            //    tabPosition: UI.tabPosition
                Layout.fillWidth: true
                Layout.minimumHeight: 250
                Layout.preferredHeight: 250
                Tab {
                    title: "Display Options"
                    Layout.fillWidth: true
                    //  anchors.fill: parent
                     id: tab1
                    DisplayOptionsTab {
                        id: myDisplayOptionsTab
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
                    title: "Quality Options"
                    Layout.fillWidth: true
                        //         anchors.fill: parent
                    QualityOptionsTab {
                    id: myQualityOptionsTab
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
                        properties: {"scene": sofaScene, "culling": false, "defaultCameraOrthographic": true}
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
            busyIndicator:true
            mySofaDisplay.setSaveQualityPath(sofaScene,saveQualityDialog.fileUrl)
            mySofaDisplay.setWriteToFileActivated(sofaScene,true)
            sofaScene.reset() //reset de t=0 ; writestate enregistre sinon a chaque iteration ; ici on set volontairement des valeurs de time et period permetant de n'enregistrer que a la premiere iteration
            sofaScene.step()
            mySofaDisplay.setWriteToFileActivated(sofaScene,false)
            mySofaDisplay.setSaveQualityPath(sofaScene,"") //hack : will call reinitcomponent on writestate that will close the fileHandle 
            context.logDone("Saved quality metric values to "+saveQualityDialog.fileUrl);
            busyIndicator:false
        }
    }

     function resetScene(){
         if(sofaScene && sofaScene.status == 1){
            sofaScene.initGraphics(); //otherwise the following desactivated nodes would not (used not to ? might have been fixed in sofa) be inited by sofa visitor and would lead to segfault in visualmodel 
            mySofaDisplay.setWriteToFileActivated(sofaScene,false)
            mySofaDisplay.setEntitiesActivated(sofaScene,false)
            mySofaDisplay.setFullModelActivated(sofaScene,true)
            mySofaDisplay.setQualityActivated(sofaScene,false)
            mySofaDisplay.setElementDisplayActivated(sofaScene,true)
            mySofaDisplay.setEdgesActivated(sofaScene,true)
            mySofaDisplay.setQualityLightActivated(sofaScene,false)
            //TODO sofaViewer.culling=false
            //  mySofaDisplay.setModelAndEntityItemProperty(sofaScene,"displayElement/visual","cullFace",0)
            //   sofaScene.reset();
            busyIndicator:false
        }

     }
     function resetSofa(){
       
        if (sofaScene && Qt.resolvedUrl(sofaScene.source) === "file:sceneDisplay.py"){
            sofaScene.reload()}
     }
}
