import QtQuick 2.3
import QtQuick.Controls 1.2
import QtQuick.Layouts 1.0
import piper.BodyDimPers 1.0
import piper.Kriging 1.0


import Qt.labs.settings 1.0

import SofaBasics 1.0
import SofaTools 1.0
import SofaWidgets 1.0


import piper.SofaDisplay 1.0

Item {

	 property string subject:"child"
	 property string equation:"age"
	 property var values:[]
	 property var valuesName:[]
	 property var initialValues:[]

 SofaDisplay {
		id: mySofaDisplay
	}
 Kriging {
        id: myKriging
    }
 	Component.onCompleted: {
        sofaScene.asynchronous = true;

        if (Qt.resolvedUrl(sofaScene.source) === "file:BodyDimDisplay.py")
			sofaScene.reload()
        else
			sofaScene.source = "file:BodyDimDisplay.py";
		visible = true;
        sofaScene.statusChanged.connect(resetScene)
        context.modelChanged.connect(resetSofa)
	}
    Component.onDestruction: {
        sofaScene.source = "";
    }


   // BodyDimPers {
    //    id: myBodyDimPers
   // }

    property int margin: 10

    	SplitView {
		id: splitViewBodyDim
		anchors.fill: parent
		orientation: Qt.Vertical

        Rectangle {

            Layout.fillWidth: true
			height:250
	   ColumnLayout{
            GroupBox {
                Layout.fillWidth: true
                RowLayout {
                       anchors.fill: parent
                    ExclusiveGroup { id: radioGroup }
                    RadioButton {id: subjectChildBtn; text: "child"; exclusiveGroup: radioGroup ; checked:true;
onClicked:{
					subject="child"
						
									varAge.enabled=true;
									varWeight.enabled=false;
									varHeight.enabled=false;
									allVarsChkbx.checked=false;
									varAgeBtn.enabled=true;
									varAgeBtn.checked=true;
									varAgeSlider.value=120;
									varWeightSlider.value=65;
									varWeightSlider.minimumValue=10.10;
									varWeightSlider.maximumValue=112.30;
									varHeightSlider.value=1360;
									varHeightSlider.minimumValue=813.05;
									varHeightSlider.maximumValue=1944;
								}
                        }
                    RadioButton {id: subjectMaleBtn; text: "male"; exclusiveGroup: radioGroup ; 
onClicked:{
					subject="male"
								varAge.enabled=false;
								varAgeBtn.enabled=false;
								varWeight.enabled=true;
								varHeight.enabled=false;
								allVarsChkbx.checked=false;
								varWeightBtn.checked=true;
								varWeightSlider.value=86;
								varWeightSlider.minimumValue=53.51;
								varWeightSlider.maximumValue=119.73;
								varHeightSlider.value=1770;
								varHeightSlider.minimumValue=1579.1;
								varHeightSlider.maximumValue=1972;
									  }
                    }
                    RadioButton {id: subjectFemaleBtn; text: "female"; exclusiveGroup: radioGroup ; 
onClicked:{
					subject="female"
					varAge.enabled=false;
					varAgeBtn.enabled=false;
					varHeight.enabled=false;
					varWeight.enabled=true;
					allVarsChkbx.checked=false;
								varWeightBtn.checked=true;
								varWeightSlider.value=64;
								varWeightSlider.minimumValue=38.55;
								varWeightSlider.maximumValue=90.71;
								varHeightSlider.value=1640;
								varHeightSlider.minimumValue=1446;
								varHeightSlider.maximumValue=1830;

									
                            }
                    }
					CheckBox {id: percentileChkbx; text: "percentile"; checked: false; 
                            onClicked:
                            {
                            } 
							enabled:false
                        }
					CheckBox {id: seatedChkbx; text: "seated posture"; checked: true; 
                            onClicked:
                            {
                            } 
							enabled:false
                        }
					CheckBox {id: relativeChkbx; text: "relative scale"; checked: false; 
                            onClicked:
                            {
                            } 
							enabled:false
                        }

                }
            }
			           GroupBox {
						   ExclusiveGroup { id: activeVariable }
						   ColumnLayout{
							   RowLayout{
								   GroupBox{ id:varAge
										RowLayout{
								   Label{
										text:"age"
								   }
								   Slider {
										id: varAgeSlider
										width:150
										minimumValue: 24
										maximumValue: 240
										value:120
										stepSize: 1.0

										updateValueWhileDragging :true
										onValueChanged:{
											varAgeTxtField.text=varAgeSlider.value
											}
									}
								   TextField{
										id: varAgeTxtField
										//displayText :
										maximumLength :6
										readOnly : true
										selectByMouse :false
										width:30
										text:varAgeSlider.value
								   }
								   Label{text:"month"}
								}
						   }
									RadioButton {id: varAgeBtn; text: ""; exclusiveGroup: activeVariable ; 
									onClicked:{
										varHeight.enabled=false
										varWeight.enabled=false
										varAge.enabled=true
										
										}
										checked : true
									}
	
							   }
							   	RowLayout{
									GroupBox{ id:varWeight
										enabled:false
										RowLayout{
								   Label{
										text:"weight"
								   }
								   Slider {
										id: varWeightSlider
										width:150
									value:65
									minimumValue:10.10
									maximumValue:112.30

										stepSize: 1.0
										updateValueWhileDragging :true
onValueChanged:{
									   varWeightTxtField.text=varWeightSlider.value
											}
									}
								   TextField{
										id: varWeightTxtField
										//displayText :
										maximumLength :6
										readOnly : true
										selectByMouse :false
										width:30
										 text:varWeightSlider.value
								   }
								   Label{text:"Kg"}
									}								
									}
									RadioButton {id: varWeightBtn; text: ""; exclusiveGroup: activeVariable ; 
onClicked:{
									varAge.enabled=false
										varHeight.enabled=false
										varWeight.enabled=true
										
										}

									}
							   }
								RowLayout{
									GroupBox{ id:varHeight
										enabled:false
										RowLayout{
								   Label{
										text:"height"
								   }
								   Slider {
										id: varHeightSlider
										width:150
										value:1360
										minimumValue:813.05
										maximumValue:1944
										stepSize: 1.0
										updateValueWhileDragging :true
										onValueChanged:{
											varHeightTxtField.text=varHeightSlider.value
											}
									}
								   TextField{
										id: varHeightTxtField
										//displayText :
										maximumLength :6
										readOnly : true
													selectByMouse :false
										width:30
											  text:varHeightSlider.value
								   }
								   Label{text:"mm"}
										}
									}
									RadioButton {id: varHeightBtn; text: ""; exclusiveGroup: activeVariable ; 
onClicked:{
									varAge.enabled=false
										varWeight.enabled=false
										varHeight.enabled=true
										
										}
									}
							   }
								RowLayout{
								   anchors.right: parent.right
								CheckBox {id: allVarsChkbx; text: "all"; checked: false; 
								anchors.right: parent.right
										onClicked:
										{
											varAge.enabled=allVarsChkbx.checked && subjectChildBtn.checked
											varWeight.enabled=allVarsChkbx.checked
											varHeight.enabled=allVarsChkbx.checked
											varAgeBtn.enabled=!allVarsChkbx.checked
											varWeightBtn.enabled=!allVarsChkbx.checked
											varHeightBtn.enabled=!allVarsChkbx.checked

											

										} 
									}
							   }

						   }
		RowLayout{	
			anchors.bottom: parent.bottom
			 Button {
					id : applyBtn
					text: "apply"
                
                    action: applyBodyDimPers
                }
			Button {
					id : krigingBtn
					text: "kriging"
                   
                    action: applyKriging
                }
			}
		}
    }
}

	//    RowLayout {
//         //   anchors.fill: parent
	//		Layout.fillWidth: true
//
  //          TextArea {
  //              id: display
  //            //  anchors.fill: parent
//			  Layout.fillWidth: true
 //               textFormat: TextEdit.RichText
  //              readOnly: true
   //             text:myBodyDimPers.info
               
    //        }
		//}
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


 Action {
        id: applyKriging
        text: qsTr("ApplyKriging")
        shortcut: StandardKey.Refresh
onTriggered: {
                myKriging.doKriging()
                mySofaDisplay.setItemProperty(sofaScene,"fullModel/loader","reloadCoords",true)
                mySofaDisplay.reinitItem(sofaScene,"fullModel/loader")
                mySofaDisplay.reinitItem(sofaScene,"fullModel/displayModel/visual")
                sofaScene.step()
            }
    }

    Action {
        id: applyBodyDimPers
        text: qsTr("applyBodyDimPers")
        shortcut: StandardKey.Refresh
onTriggered: {


		if(allVarsChkbx.checked){
			if(subjectChildBtn.checked){
				equation="ageweightheight";
				valuesName=["age","weight","height"];
				values=[varAgeSlider.value,varWeightSlider.value,varHeightSlider.value];
				initialValues=[];
			}
			else{
				equation="weightheight";
				valuesName=["weight","height"];
				values=[varWeightSlider.value,varHeightSlider.value];
			initialValues=[];}
		}
		else{
			if(varAge.enabled){
				equation="age";
				valuesName=["age"];
				values=[varAgeSlider.value];
			initialValues=[];}
			else if(varWeight.enabled){
				equation="weight";
				valuesName=["weight"];
				values=[varWeightSlider.value];
			initialValues=[];}
			else{
				equation="height";
				valuesName=["height"];
				values=[varHeightSlider.value];
			initialValues=[];}
		}
	


			myBodyDimPers.doBodyDimPers(subject,percentileChkbx.checked, !relativeChkbx.checked,seatedChkbx.checked,equation,valuesName,values, initialValues )

            mySofaDisplay.setCtrlPtItemProperty(sofaScene,"loader","reloadCtrlPtCoords",true)
            mySofaDisplay.reinitCtrlPtItem(sofaScene,"loader")

          //  sofaScene.step()
		}
	}

	function resetScene(){
         if(sofaScene && sofaScene.status == 1){
            sofaScene.initGraphics(); //otherwise the following desactivated nodes would not (used not to ? might have been fixed in sofa) be inited by sofa visitor and would lead to segfault in visualmodel 
       //     mySofaDisplay.setWriteToFileActivated(sofaScene,false)
        //    mySofaDisplay.setEntitiesActivated(sofaScene,false)
         //   mySofaDisplay.setFullModelActivated(sofaScene,true)
          ///  mySofaDisplay.setQualityActivated(sofaScene,false)
         //   mySofaDisplay.setElementDisplayActivated(sofaScene,true)
          //  mySofaDisplay.setEdgesActivated(sofaScene,true)
           // mySofaDisplay.setQualityLightActivated(sofaScene,false)
            //TODO sofaViewer.culling=false
            //  mySofaDisplay.setModelAndEntityItemProperty(sofaScene,"displayElement/visual","cullFace",0)
            //   sofaScene.reset();
            busyIndicator:false
        
		 }
	}

	function resetSofa(){
       
        if (sofaScene && Qt.resolvedUrl(sofaScene.source) === "file:BodyDimDisplay.py"){
            sofaScene.reload()}
     }

}
