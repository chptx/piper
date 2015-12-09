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
	 property var subjectsName:[]
	 property var subjectsWidget:[]
	 property var variablesName:[]
	 property var variablesWidget:[]
	 property var mywidget;


 	Component.onCompleted: {
        width=500;
        context.modelChanged.connect(resetProperties);  //TODOThomasD : create signal  bodyDbChange
        createGUI();
	}

    Component.onDestruction: {
        
    }

    onApply: {
        mywidget.generateTarget();
    }

        property int margin: 10

    Rectangle {

        Layout.fillWidth: true
        height:250
        ColumnLayout {
            id:widgetLayout
        }
    }
  /*          GroupBox {
                Layout.fillWidth: true
                RowLayout {
                       anchors.fill: parent
                       ExclusiveGroup { id: radioGroup }
*/
             /*          RowLayout{
                           id: subjectLayout

                      }*/
//                    RadioButton {id: subjectChildBtn; text: "child"; exclusiveGroup: radioGroup ; checked:true;
//onClicked:{
//					subject="child"
//						
//									varAge.enabled=true;
//									varWeight.enabled=false;
//									varHeight.enabled=false;
/*									allVarsChkbx.checked=false;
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
                    }*/
			/*		CheckBox {id: percentileChkbx; text: "percentile"; checked: false; 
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
            }*/
	/*		           GroupBox {
						   ExclusiveGroup { id: activeVariable }
						   ColumnLayout{
						       ColumnLayout{
						           id:variableSliderLayout
						       }*/
							/*   RowLayout{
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
							   }*/
		/*						RowLayout{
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
                               */
				//		   }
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
//		}
 //   }
//}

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

        function subjectRadioBtnWidget(index,name)
        {
            var widget = "";
            widget+='        RadioButton {id: subjectBtn'+String(index)+'\n';
            widget+='           text: "'+name+'"\n';
            widget+='           exclusiveGroup: radioGroup \n';
            if(index==0){
                widget+='           checked:true\n';
            }
            widget+='           onClicked:{\n';
            widget+='               subject="'+name+'"\n';
            var equationsName = myBodyDimTargetGen.equationsName(name);
            var setVarChecked = false;
            for(var i=0;i<variablesName.length;i++){
                if(myBodyDimTargetGen.subjectHasVariable(name,variablesName[i])){
                    widget+='               varLayout'+String(i)+'.enabled=true\n';
                    if(!setVarChecked){
                        for(var k=0 ; k<variablesName.length;k++){
                            widget+='               varBtn'+String(k)+'.enabled=true\n';
                            if(k!=i)
                                widget+='                   varBox'+String(k)+'.enabled=false\n';
                            else
                                widget+='                   varBox'+String(k)+'.enabled=true\n';
                        }
                        
                        widget+='               varBtn'+String(i)+'.checked=true\n';
                        setVarChecked=true;
                    }
                }
                else{
                    widget+='               varLayout'+String(i)+'.enabled=false\n';
                }
            }    						
            widget+='               allVarsChkbx.checked=false\n';
            

            for(var j=0;j<equationsName.length;j++){
                for(var i=0;i<variablesName.length;i++){
                    if(myBodyDimTargetGen.equationHasVariable(name,equationsName[j],variablesName[i]) && myBodyDimTargetGen.equationNBVariables(name,equationsName[j])==1) {
                        var range = myBodyDimTargetGen.variableRange(name,equationsName[j],variablesName[i]);
                        widget+='               varSlider'+String(i)+'.value='+String((range[1]+range[0])/2)+'\n';
                        widget+='               varSlider'+String(i)+'.minimumValue='+String(range[0])+'\n';
                        widget+='               varSlider'+String(i)+'.maximumValue='+String(range[1])+'\n';
                        widget+='               varSlider'+String(i)+'.stepSize='+String(((range[1]-range[0])/1000).toExponential(0))+'\n';
                        var unitLabel = myBodyDimTargetGen.variableUnit(name,equationsName[j],variablesName[i]);
                        widget+='               varUnitLabel'+String(i)+'.text="'+unitLabel+'"\n';
                        widget+='               varNameLabel'+String(i)+'.text="'+equationsName[j]+'"\n';
                    }
                }
            }
            widget+='           }\n';
            widget+='       }\n';
            return widget;
        }

        function variableSliderWidget(index,name){
            var widget = "";
            widget+='       RowLayout{\n';
            widget+='           id:varLayout'+String(index)+'\n';
            widget+='           GroupBox{ id:varBox'+String(index)+'\n';
            if(index==0){
                widget+='           enabled:true\n';
            }
            else
                widget+='               enabled:false\n';
            widget+='               RowLayout{\n';
            widget+='                   Label{\n';
            widget+='                       id:varNameLabel'+String(index)+'\n';
            widget+='                       text:"'+name+'"\n';
            widget+='                   }\n';
            widget+='                   Slider {\n';
            widget+='                       id: varSlider'+String(index)+'\n';


            widget+='                       width:150\n';
 
            var equationsName = myBodyDimTargetGen.equationsName(myBodyDimTargetGen.SubjectsName()[0]);
            var unitLabel;
            for(var j=0;j<equationsName.length;j++){
                if(myBodyDimTargetGen.equationHasVariable(myBodyDimTargetGen.SubjectsName()[0],equationsName[j],variablesName[index]) && myBodyDimTargetGen.equationNBVariables(myBodyDimTargetGen.SubjectsName()[0],equationsName[j])==1) {
                    var range = myBodyDimTargetGen.variableRange(myBodyDimTargetGen.SubjectsName()[0],equationsName[j],variablesName[index]);
                    widget+='                       value:'+String((range[1]+range[0])/2)+'\n';
                    widget+='                       minimumValue:'+String(range[0])+'\n';
                    widget+='                       maximumValue:'+String(range[1])+'\n';
                    unitLabel = myBodyDimTargetGen.variableUnit(myBodyDimTargetGen.SubjectsName()[0],equationsName[j],variablesName[index]);
                    widget+='                       stepSize: '+String(((range[1]-range[0])/1000).toExponential(0))+'\n';
                }
            }



            
            widget+='                       updateValueWhileDragging :true\n';
            widget+='                       onValueChanged:{\n';
            widget+='                           if(varTxtField'+String(index)+' != null){\n';
            widget+='                               varTxtField'+String(index)+'.text=varSlider'+String(index)+'.value}\n';
            widget+='                           }\n';
            widget+='                       }\n';
            widget+='                       TextField{\n';
            widget+='                           id: varTxtField'+String(index)+'\n';
            //displayText :
            widget+='                           maximumLength :6\n';
            widget+='                           readOnly : true\n';
            widget+='                           selectByMouse :false\n';
            widget+='                           width:30\n';
            widget+='                           text:varSlider'+String(index)+'.value\n';
            widget+='                       }\n';


            widget+='                       Label{id: varUnitLabel'+String(index)+' ; text:"'+unitLabel+'"}\n';


            widget+='                   }\n';								
            widget+='               }\n';
            widget+='               RadioButton {id: varBtn'+String(index)+'; text: ""; exclusiveGroup: activeVariable ;\n';
            if(index==0){
                widget+='                   checked:true\n';
            }
            widget+='                   onClicked:{\n';
            for(var i=0 ; i<variablesName.length;i++){
                if(i!=index)
                    widget+='                       varBox'+String(i)+'.enabled=false\n';
                else
                    widget+='                       varBox'+String(i)+'.enabled=true\n';
            }
            widget+='                   }\n';
            widget+='               }\n';
            widget+='           }\n';
           
            return widget;
        }

        function createGUIWidget(){
            var widget=""

            subjectsName = myBodyDimTargetGen.SubjectsName();
            variablesName = myBodyDimTargetGen.variablesName();

            widget+='import QtQuick 2.0\n';
            widget+='import QtQuick.Controls 1.2\n';
            widget+='import QtQuick.Layouts 1.0\n';

            widget+='ColumnLayout {\n';
            widget+='GroupBox {\n';
            widget+='    Layout.fillWidth: true\n';
            widget+='    RowLayout {\n';
            widget+='        anchors.fill: parent\n';
            widget+='        ExclusiveGroup { id: radioGroup }\n';

            for(var i=0;i<subjectsName.length;i++){
                widget+=subjectRadioBtnWidget(i, subjectsName[i])
            }
            
            widget+='               CheckBox {id: percentileChkbx; text: "percentile"; checked: false; \n';
            widget+='                   onClicked:\n';
            widget+='                       {\n';
            widget+='                       } \n';
            widget+='                   enabled:false\n';
            widget+='               }\n';
            widget+='               CheckBox {id: seatedChkbx; text: "seated posture"; checked: true; \n';
            widget+='                   onClicked:\n';
            widget+='                       {\n';
            widget+='                       }\n';
            widget+='                   enabled:false\n';
            widget+='               }\n';
            widget+='               CheckBox {id: relativeChkbx; text: "relative scale"; checked: false; \n';
            widget+='                   onClicked:\n';
            widget+='                       {\n';
            widget+='                   } \n';
            widget+='               enabled:false\n';
            widget+='           }\n';

            widget+='    }\n';
            widget+='}\n';
            widget+='GroupBox {\n';
            widget+='    ExclusiveGroup { id: activeVariable }\n';
            widget+='    ColumnLayout{\n';
            
            for(var i=0;i<variablesName.length;i++){
                widget+=variableSliderWidget(i, variablesName[i])
            }
                       
            widget+='RowLayout{\n';
            widget+='    anchors.right: parent.right\n';
            widget+='    CheckBox {id: allVarsChkbx; text: "all"; checked: false; \n';
            widget+='        anchors.right: parent.right\n';
            widget+='        onClicked:\n';
            widget+='            {\n';

            for(var i=0;i<variablesName.length;i++){
                widget+='    if(myBodyDimTargetGen.subjectHasVariable(subject,"'+variablesName[i]+'")){\n';
                widget+='varBox'+String(i)+'.enabled=allVarsChkbx.checked\n';
                widget+='varBtn'+String(i)+'.enabled=!allVarsChkbx.checked\n';
                widget+='            } \n';
            }
            widget+='    }\n';
            widget+='    }\n';
            widget+='}\n';

            widget+='       }\n';
            widget+='       }\n';
            widget+='function generateTarget(){\n';
            widget+='   if(allVarsChkbx.checked){\n';
            
            for(var j=0;j<subjectsName.length;j++){
                var equationsName = myBodyDimTargetGen.equationsName(subjectsName[j]);
                widget+='       if(subjectBtn'+String(j)+'.checked){\n';

                    for(var k=0;k<equationsName.length;k++){
                        if(myBodyDimTargetGen.equationNBVariables(subjectsName[j],equationsName[k])>1) {
                            widget+='           equation = "'+equationsName[k]+'";\n';
                            widget+='           valuesName=[];\n';
                            widget+='           values=[];\n';
                            for(var i=0;i<variablesName.length;i++){

                                if(myBodyDimTargetGen.equationHasVariable(subjectsName[j],equationsName[k],variablesName[i])){
                                    widget+='           valuesName.push("'+variablesName[i]+'");\n';
                                    widget+='           values.push(varSlider'+String(i)+'.value);\n';
                                }
                            }
                            widget+='           initialValues=[];\n';
                        }
                    }
                    widget+='       }\n';// subjectBtn
                }
            widget+='   }\n';// allVarsChkbx
            

            
            widget+='   else{\n';// allVarsChkbx
            for(var j=0;j<subjectsName.length;j++){
                var equationsName = myBodyDimTargetGen.equationsName(subjectsName[j]);
                widget+='       if(subjectBtn'+String(j)+'.checked){\n';
                for(var i=0;i<variablesName.length;i++){
                    widget+='           if(varBox'+String(i)+'.enabled){\n';
            
                    for(var k=0;k<equationsName.length;k++){
                        if(myBodyDimTargetGen.equationHasVariable(subjectsName[j],equationsName[k],variablesName[i]) && myBodyDimTargetGen.equationNBVariables(subjectsName[j],equationsName[k])==1) {
                            widget+='               equation = "'+equationsName[k]+'";\n';
                            widget+='               valuesName = ["'+variablesName[i]+'"];\n';
                            widget+='               values = [varSlider'+String(i)+'.value];\n';
                            widget+='               initialValues=[];\n';
                        }
                    }
                    widget+='           }\n'; //varBox
                }
                widget+='       }\n';//subjectBtn
            }

            widget+='   }\n';// allVarsChkbx
                             
            widget+='myBodyDimTargetGen.generateTarget(subject,percentileChkbx.checked, !relativeChkbx.checked,seatedChkbx.checked,equation,valuesName,values, initialValues );\n';
            widget+='}\n';
            widget+='       }\n';
            console.log(widget);
            return widget
        }

        function createGUI()
        {
           mywidget=Qt.createQmlObject(createGUIWidget(), widgetLayout, "mywidget");
        }

        function clearGUI()
        {
            mywidget.destroy();
        } 

        function resetProperties(){
            clearGUI();
            createGUI();
        }
}
