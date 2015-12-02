import QtQuick 2.3
import QtQuick.Controls 1.2
import QtQuick.Layouts 1.0
//import piper.BodyDimTargetGen 1.0
import QtQuick.Dialogs 1.2


//import Qt.labs.settings 1.0


Dialog {
    // BodyDimPers {
    //    id: myBodyDimPers
    // }
    title: "Body Dimensions Target Generator"
    standardButtons: StandardButton.Close | StandardButton.Cancel | StandardButton.Apply | StandardButton.Reset
    visible: false

	 property string subject:"child"
	 property string equation:"age"
	 property var values:[]
	 property var valuesName:[]
	 property var initialValues:[]


 	Component.onCompleted: {
        width=500;
    //    context.modelChanged.connect(resetPropertyWindow);

	}

    Component.onDestruction: {
        
    }

    onApply: {
        generateTarget();
    }

        property int margin: 10

        Rectangle {

            Layout.fillWidth: true
			height:250
	   ColumnLayout {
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
									varWeightSlider.minimumValue=10.11;
									varWeightSlider.maximumValue=112.29;
									varHeightSlider.value=1360;
									varHeightSlider.minimumValue=814;
									varHeightSlider.maximumValue=1943;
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
								varWeightSlider.minimumValue=53.53;
								varWeightSlider.maximumValue=119.73;
								varHeightSlider.value=1770;
								varHeightSlider.minimumValue=1580;
								varHeightSlider.maximumValue=1971;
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
								varWeightSlider.minimumValue=38.56;
								varWeightSlider.maximumValue=90.70;
								varHeightSlider.value=1640;
								varHeightSlider.minimumValue=1447;
								varHeightSlider.maximumValue=1829;

									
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
									minimumValue:10.11
									maximumValue:112.29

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
										minimumValue:814
										maximumValue:1943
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
		//RowLayout{	
		//	anchors.bottom: parent.bottom
			// Button {
			//		id : applyBtn
			//		text: "apply"
            //        action: applyBodyDimPers
            //    }
			//Button {
			//		id : krigingBtn
			//		text: "kriging"
            //        action: applyKriging
            //    }
		//	}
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
	  


// Action {
 //       id: applyKriging
  //      text: qsTr("ApplyKriging")
   //     shortcut: StandardKey.Refresh
//onTriggered: {
 //               myKriging.doKriging()
  //              mySofaDisplay.setItemProperty(sofaScene,"fullModel/loader","reloadCoords",true)
   //             mySofaDisplay.reinitItem(sofaScene,"fullModel/loader")
    //            mySofaDisplay.reinitItem(sofaScene,"fullModel/displayModel/visual")
     //           sofaScene.step()
      //      }
    //}

//    Action {
 //       id: applyBodyDimPers
  //      text: qsTr("applyBodyDimPers")
   //     shortcut: StandardKey.Refresh
//onTriggered: {


	
	


	//		myBodyDimPers.doBodyDimPers(subject,percentileChkbx.checked, !relativeChkbx.checked,seatedChkbx.checked,equation,valuesName,values, initialValues )

    //        mySofaDisplay.setCtrlPtItemProperty(sofaScene,"loader","reloadCtrlPtCoords",true)
     //       mySofaDisplay.reinitCtrlPtItem(sofaScene,"loader")

          //  sofaScene.step()
//		}
//	}
        function generateTarget(){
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
            myBodyDimTargetGen.generateTarget(subject,percentileChkbx.checked, !relativeChkbx.checked,seatedChkbx.checked,equation,valuesName,values, initialValues )
        }
}
