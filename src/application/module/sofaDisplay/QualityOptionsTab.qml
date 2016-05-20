import QtQuick 2.0
import QtQuick.Layouts 1.0
import Qt.labs.settings 1.0
import QtQuick.Controls 1.2
import QtQuick.Dialogs 1.1

ScrollView {
    id: displayToolsTab
    horizontalScrollBarPolicy: Qt.ScrollBarAlwaysOff
    Layout.fillWidth: true

    Component.onCompleted: {
        sofaScene.statusChanged.connect(resetQualityMenus)
        sofaScene.statusChanged.connect(updateSofa)
	}

    Rectangle {
        Layout.fillWidth: true
        height:childrenRect.height
        ColumnLayout {
        Layout.fillWidth: true
        height:childrenRect.height
        GroupBox {
            title: " "
            Layout.fillWidth: true
            // anchors.fill: parent
            ColumnLayout{
            RowLayout {
                CheckBox {id: lightChkbx; text: "draw quality with lights"; checked: false; 
                    onClicked:
                    {
                        mySofaDisplay.setQualityLightActivated(sofaScene,checked)
                    } 
                }
                CheckBox {id: alphaChkbx; text: "draw quality with transparency"; checked: false; 
                    onClicked:
                    {
                        mySofaDisplay.setQualityAlphaActivated(sofaScene,checked)
                        sofaScene.step()
                        mySofaDisplay.setStepNeeded(sofaScene);
                    } 
                }
            }
                Button {
		            id: saveQualityToFile
		            text: "save Quality to File"
		            tooltip: "save Quality to File"
	  	            onClicked: {
                        //mySofaDisplay.setQualityActivated(sofaScene,true)
                        //tabView.displayOptionsTab.displayQualityChkBx.checked=true
                        //mySofaDisplay.setElementDisplayActivated(sofaScene,false)
                        saveQualityDialog.open()
		            }
		        }
             /*   
                Button {
		            id: computeQuality
                    anchors.right: saveQualityToFile.right
                    anchors.left: saveQualityToFile.left
		            text: "Compute Quality"
                    //onClicked: myVtkDisplay.QualityComputeAndVisualisation([[0.0, 1.0, 0.0, 0.0, 1.0, -1.0], [1.0,  1.0, 1.0, 0.0, 1.0, -0.5], [2.0,  0.0, 1.0, 0.0, 1.0, 0.0], [3.0, 0.0, 0.0, 1.0, 0.3, 0.5]])//, [4.0, 1.0, 1.0, 1.0, 1.0, 1.1]])
                    //property variant qualityArray: 
                    //onClicked: myVtkDisplay.QualityComputeAndVisualisation();
                    //onClicked: getLUTParametersForQuality()
                }*/
            }
        }
        RowLayout {
            Layout.fillWidth: true
            height:childrenRect.height
            GroupBox {
                title: " "
                Layout.fillWidth: true
                // anchors.fill: parent
                RowLayout {
                ColumnLayout {
                     RowLayout {
                        CheckBox {id: range1Chkbx; text: "range1"; checked: true; 
                            onClicked:
                            {
                                mySofaDisplay.setModelAndEntityItemProperty(sofaScene,"displayQuality/dataDisplayTopo","displayRange1",checked)
                                sofaScene.step()
                                mySofaDisplay.setStepNeeded(sofaScene);
                            } 
                        }
                        Label{ text:" ["}
                        SpinBox { 
                            id: range1Lbx; 
                            value: -1
                            decimals: 2
                            minimumValue: -99
                            maximumValue: range1Ubx.value-0.01
                            stepSize: 0.1
                            onValueChanged:
                            {
                                updateRanges()
                            }
                        }
                        SpinBox { id: range1Ubx; 
                            decimals: 2
                            minimumValue: range1Lbx.value+0.01
                            maximumValue:range3Lbx.value
                            stepSize: 0.1
                            value: 0.2
                            onEditingFinished:{
                                range2Lbx.value = value
                            }
                            onValueChanged:{
                                range2Lbx.value = value
                                updateRanges()
                            }
                        }
                        Label{ text:"[ "}
                        ComboBox {
                            id: range1color
                            width: 200
                            model: [ "Red","RedInv","Green","GreenInv","Blue","BlueInv","Red to Blue","Blue to Red","Yellow to Cyan","Cyan to Yellow","Red to Yellow","Yellow to Red","Yellow to Green","Green to Yellow","Green to Cyan","Cyan to Green","Cyan to Blue","Blue to Cyan","HSV"]
                            currentIndex: 0
                            onActivated:{
                                range1color.currentIndex=index
                                updateColor()
                                updateRanges()
                            }

                        }
                        Label{ text:"Alpha:"}
                        SpinBox { id: alpha1bx; 
                            decimals: 2
                            minimumValue: 0
                            maximumValue: 1
                            stepSize: 0.1
                            value: 1
                            onValueChanged:{
                                updateAlpha()
                            }
                        }
                        CheckBox {id: range1LegendChkbx; text: "Show Legend"; checked: false; 
                            onClicked:
                            {
                                mySofaDisplay.setItemProperty(sofaScene,"legend/ColorMap1","showLegend",checked)
                                if(checked){
                                    range2Offset = range2Offset + 30;
                                    range3Offset = range3Offset + 30;
                                }
                                else{
                                    range2Offset = range2Offset - 30;
                                    range3Offset = range3Offset - 30;
                                }
                                mySofaDisplay.setItemProperty(sofaScene,"legend/ColorMap2","legendOffset",[[[range2Offset,0.0]]])
                                mySofaDisplay.setItemProperty(sofaScene,"legend/ColorMap3","legendOffset",[[[range3Offset,0.0]]])
                                updateRanges()
                            }
                        }
                    }
                    RowLayout {
                        CheckBox {id: range2Chkbx; text: "range2"; checked: true; 
                            onClicked:
                            {
                                mySofaDisplay.setModelAndEntityItemProperty(sofaScene,"displayQuality/dataDisplayTopo","displayRange2",checked)
                                sofaScene.step()
                                mySofaDisplay.setStepNeeded(sofaScene);
                            } 
                        }
                        Label{ text:" ["}
                        SpinBox { id: range2Lbx; 
                            decimals: 2
                            minimumValue: -99
                            stepSize: 0.1
                            value: 0.2
                            enabled: false
                        }
                        SpinBox { id: range2Ubx; 
                            decimals: 2
                            minimumValue: -99
                            stepSize: 0.1
                            value: 0.5
                            enabled: false

                        }
                        Label{ text:"] "}
                        ComboBox {
                            id: range2color
                            width: 200
                            model: [ "Red","RedInv","Green","GreenInv","Blue","BlueInv","Red to Blue","Blue to Red","Yellow to Cyan","Cyan to Yellow","Red to Yellow","Yellow to Red","Yellow to Green","Green to Yellow","Green to Cyan","Cyan to Green","Cyan to Blue","Blue to Cyan","HSV"]
                            currentIndex: 2
                            onActivated:{
                                range2color.currentIndex=index
                                updateColor()
                                updateRanges()
                            }
                        }
                        Label{ text:"Alpha:"}
                        SpinBox { id: alpha2bx; 
                            decimals: 2
                            minimumValue: 0
                            maximumValue: 1
                            stepSize: 0.1
                            value: 1
                            onValueChanged : 
                            {
                                updateAlpha()
                            }
                        }
                        CheckBox {id: range2LegendChkbx; text: "Show Legend"; checked: false; 
                            onClicked:
                            {
                                mySofaDisplay.setItemProperty(sofaScene,"legend/ColorMap2","showLegend",checked)
                                if(checked)
                                    range3Offset = range3Offset + 30;
                                else
                                    range3Offset = range3Offset - 30;
                                mySofaDisplay.setItemProperty(sofaScene,"legend/ColorMap3","legendOffset",[[[range3Offset,0.0]]])
                                updateRanges()
                            }
                        }
                    }
                    RowLayout {
                        CheckBox {id: range3Chkbx; text: "range3"; checked: true; 
                        onClicked:
                        {
                            mySofaDisplay.setModelAndEntityItemProperty(sofaScene,"displayQuality/dataDisplayTopo","displayRange3",checked)
                            sofaScene.step()
                            mySofaDisplay.setStepNeeded(sofaScene);
                        } 
                    }
                    Label{ text:" ]"}
                    SpinBox { 
                        id: range3Lbx; 
                        decimals: 2
                        minimumValue: range1Ubx.value
                        maximumValue: range3Ubx.value-0.01
                        stepSize: 0.1
                        value: 0.5
                        onEditingFinished:{
                            range2Ubx.value = value;
                        }
                        onValueChanged : {
                            range2Ubx.value = value;
                            updateRanges()
                        }
                    }
                    SpinBox { id: range3Ubx; 
                        decimals: 2
                        minimumValue: range3Lbx.value+0.01
                        stepSize: 0.1
                        value: 1
                        onEditingFinished:{
                        }
                        onValueChanged : {     
                            updateRanges()
                        }
                    }
                    Label{ text:"] "}
                    ComboBox {
                        id: range3color
                        width: 200
                        model: [ "Red","RedInv","Green","GreenInv","Blue","BlueInv","Red to Blue","Blue to Red","Yellow to Cyan","Cyan to Yellow","Red to Yellow","Yellow to Red","Yellow to Green","Green to Yellow","Green to Cyan","Cyan to Green","Cyan to Blue","Blue to Cyan","HSV"]
                        currentIndex: 5
                        onActivated:{
                            range3color.currentIndex=index
                            updateColor()
                            updateRanges()
                        }
                    }
                    Label{ text:"Alpha:"}
                    SpinBox { 
                        id: alpha3bx; 
                        decimals: 2
                        minimumValue: 0
                        maximumValue: 1
                        stepSize: 0.1
                        value: 1
                        onValueChanged : {
                            updateAlpha()
                        }
                    }
                    CheckBox {id: range3LegendChkbx; text: "Show Legend"; checked: false; 
                        onClicked:
                        {
                            mySofaDisplay.setItemProperty(sofaScene,"legend/ColorMap3","showLegend",checked)
                            updateRanges()
                        }
                    }
                }
            }
            Button {
		        text: "ok"
		        tooltip: "update range values"
	  
                onClicked: {
                    //updateSofa()
                    onClicked: getLUTParametersForQuality()
		        }
		    }
        }
   }
    GroupBox {
        Layout.fillWidth: true
        title: "Quality Metric"
        ColumnLayout {
            RowLayout {
                TextField{
                    text: "1d Bars"
                    enabled: false
                }
                ComboBox {
                    id: barQualityMetric
                    width: 200
                    enabled: false
                    model: ["-"]
                    currentIndex: 0
                    onActivated:{
                    }
                }
            }
            RowLayout {
                TextField{
                    text: "2d Triangles"
                    enabled: false
                }
                ComboBox {
                    id: trianglesQualityMetric
                    width: 200
                    enabled: false
                    model: ["ScaledJacobian","ShapeNSize","Warpage","Aspect ratio","Skew","Shape Factor","Jacobian","min angle","max angle", "side length"]
                    currentIndex: 0
                    onActivated:{
                    }
                }
            }
            RowLayout {
                TextField{
                    text: "2d Quads"
                    enabled: false
                }
                ComboBox {
                    id: quadsQualityMetric
                    width: 200
                    enabled: false
                    model: ["ScaledJacobian","ShapeNSize","Warpage","Aspect ratio","Skew","Jacobian","min angle","max angle", "side length"]
                    currentIndex: 0
                    onActivated:{
                    }
                }
            }
            RowLayout {
                TextField{
                    text: "3d Tetrahedra"
                    enabled: false
                }
                ComboBox {
                    id: tetrasQualityMetric
                    width: 200
                    enabled: false
                    model: ["ScaledJacobian","ShapeNSize","Warpage","Aspect ratio","Skew","Tet collapse","Vol skew","Vol aspect ratio","Tri faces min angle", "Tri faces max angle", "side length"]
                    currentIndex: 0
                    onActivated:{
                    }
                }
            }
            RowLayout {
                TextField{
                    text: "3d Pentahedra"
                    enabled: false
                }
                ComboBox {
                    id: pentasQualityMetric
                    width: 200
                    enabled: false
                    model: ["-"]
                    currentIndex: 0
                    onActivated:{
                    }
                }
            }
            RowLayout {
                TextField{
                    text: "3d Hexahedra"
                    enabled: false
                }
                ComboBox {
                    id: hexasQualityMetric
                    width: 200
                    enabled: false
                    model: ["ScaledJacobian","ShapeNSize","Warpage","Aspect ratio","Skew","Quad faces min angle", "Quad faces max angle", "Jacobian","Tri faces min angle", "Tri faces max angle", "side length"]
                    currentIndex: 0
                    onActivated:{
                    }
                }
            }
            RowLayout {
                TextField{
                    text: "3d Pyramids"
                    enabled: false
                }
                ComboBox {
                    id: pyramidsQualityMetric
                    width: 200
                    enabled: false
                    model: ["-"]
                    currentIndex: 0
                    onActivated:{
                    }
                }
            }
        }
        }
    }
}
}
    function resetQualityMenus(){
       lightChkbx.checked = false
       alphaChkbx.checked = false
       range1Chkbx.checked = true
       range2Chkbx.checked = true
       range3Chkbx.checked = true
       range1LegendChkbx.checked = false
       range2LegendChkbx.checked = false
       range3LegendChkbx.checked = false

    }

    function updateSofa(){
        range2Lbx.value = range1Ubx.value;
        range2Ubx.value = range3Lbx.value;
        updateRanges()
        updateColor()
        updateAlpha()
        mySofaDisplay.setStepNeeded(sofaScene);
        sofaScene.step()
    }

    function updateRanges(){
        mySofaDisplay.setModelAndEntityItemProperty(sofaScene,"displayQuality/dataDisplayTopo","userRange",[[[range1Lbx.value,range1Ubx.value,range3Lbx.value,range3Ubx.value]]])
        mySofaDisplay.setItemProperty(sofaScene,"legend/ColorMap1","min",range1Lbx.value)
        mySofaDisplay.setItemProperty(sofaScene,"legend/ColorMap1","max",range1Ubx.value)
        mySofaDisplay.setItemProperty(sofaScene,"legend/ColorMap2","min",range2Lbx.value)
        mySofaDisplay.setItemProperty(sofaScene,"legend/ColorMap2","max",range2Ubx.value)
        mySofaDisplay.setItemProperty(sofaScene,"legend/ColorMap3","min",range3Lbx.value)
        mySofaDisplay.setItemProperty(sofaScene,"legend/ColorMap3","max",range3Ubx.value)
        mySofaDisplay.reinitItem(sofaScene,"legend/ColorMap1")
        mySofaDisplay.reinitItem(sofaScene,"legend/ColorMap2")
        mySofaDisplay.reinitItem(sofaScene,"legend/ColorMap3")
    }

    function updateAlpha(){
        mySofaDisplay.setModelAndEntityItemProperty(sofaScene,"displayQuality/dataDisplayTopo","userAlpha",[[[alpha1bx.value,alpha2bx.value,alpha3bx.value]]])
    }

    function updateColor(){
        mySofaDisplay.setItemProperty(sofaScene,"legend/ColorMap1","colorScheme",range1color.currentText)
        mySofaDisplay.setItemProperty(sofaScene,"legend/ColorMap2","colorScheme",range2color.currentText)
        mySofaDisplay.setItemProperty(sofaScene,"legend/ColorMap3","colorScheme",range3color.currentText)
        mySofaDisplay.setModelAndEntityItemProperty(sofaScene,"displayQuality/ColorMap2","colorScheme",range1color.currentText)
        mySofaDisplay.setModelAndEntityItemProperty(sofaScene,"displayQuality/ColorMap1","colorScheme",range2color.currentText)
        mySofaDisplay.setModelAndEntityItemProperty(sofaScene,"displayQuality/ColorMap3","colorScheme",range3color.currentText)
        mySofaDisplay.reinitModelAndEntityItem(sofaScene,"displayQuality/ColorMap1")
        mySofaDisplay.reinitModelAndEntityItem(sofaScene,"displayQuality/ColorMap2")
        mySofaDisplay.reinitModelAndEntityItem(sofaScene,"displayQuality/ColorMap3")
        mySofaDisplay.reinitItem(sofaScene,"legend/ColorMap1")
        mySofaDisplay.reinitItem(sofaScene,"legend/ColorMap2")
        mySofaDisplay.reinitItem(sofaScene,"legend/ColorMap3")

    }

    property var range2Offset:0
    property var range3Offset:0
    property variant lutParamsArray: [[]]

    function getLUTParametersForQuality()
    {

        var nbRanges = 0;
         
        if(range1Chkbx.checked){
            nbRanges = nbRanges + 1;
        }
        if(range2Chkbx.checked){
            nbRanges = nbRanges + 1;
        }
        if(range3Chkbx.checked){
            nbRanges = nbRanges + 1;
        }
        for(var i=0; i<nbRanges; i++)
        {
                 
             if(i == 0){
                var color1 = getRGBTripletFromColorName(range1color.currentText);
                lutParamsArray[i] = [i, color1[0], color1[1], color1[2], alpha1bx.value, range1Lbx.value];
             }
             if(i == 1){
                 var color2 = getRGBTripletFromColorName(range2color.currentText);
                 lutParamsArray[i] = [i,  color2[0], color2[1], color2[2], alpha2bx.value, range2Lbx.value];
             }
             if(i == 2){
                 var color3 = getRGBTripletFromColorName(range3color.currentText);
                 lutParamsArray[i] = [i,  color3[0], color3[1], color3[2], alpha3bx.value, range3Lbx.value];
             }
             if(i == 3){
                    lutParamsArray[i] = [i, 0.0, 0.0, 1.0, 0.3, 0.5];
             } 
        }
       myVtkDisplay.QualityComputeAndVisualisation(lutParamsArray)
    }
  


     function getRGBTripletFromColorName(colorName){          
        if(colorName == "Red"){
            return [1.0, 0.0, 0.0];
        }
        if(colorName == "Blue"){
            return [0.0, 0.0, 1.0];
        }
        if(colorName == "Green"){
            return [0.0, 1.0, 0.0];
        }
    }
    
    

}