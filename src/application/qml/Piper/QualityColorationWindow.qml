import Qt.labs.settings 1.0
import QtQuick.Dialogs 1.1
import QtQuick 2.3
import QtQuick.Window 2.2
import QtQuick.Controls 1.4
import QtQuick.Layouts 1.2
import Piper 1.0
import piper.meshOptimizing 1.0
import "../../module/meshOptimizing" // TJ - I don't know what is the correct way to include this without using the direct path like this, if somebody knows, please change it

ModuleToolWindow 
{
    title: "Color by quality"
    width : childrenRect.width + 20
    height : childrenRect.height + 20

    Component.onCompleted: adjustWindowSizeToContent(20, 20)
    onClosing: contextVtkDisplay.HighlightElementsByScalarsOff("Quality")

    onVisibleChanged: {
        if (visible == false) {
            contextVtkDisplay.HighlightElementsByScalarsOff("Quality")
        }
    }
    ColumnLayout 
    {
        anchors.fill: parent
        anchors.margins : 10
        GroupBox 
        {
            title: "Quality settings"
            RowLayout 
            {
                GridLayout 
                {
                    RowLayout 
                    {                    
                        Layout.row: 0
                        Layout.columnSpan : 7
                        Label
                        { 
                            text:"Choose metric function to use: "
                        }
                        ComboBox 
                        {
                            id: chooseMetricFunction
                            model:  ["Aspect Frobenius","Min Angle","Max Angle","Condition","ScaledJacobian","Relative Size Squared","Shape","Shape and Size","Distortion", "Area", "Edge Ratio", "Aspect Ratio", "Radius Ratio"]
                            currentIndex: 4
                            onActivated:
                            {
                                chooseMetricFunction.currentIndex=index
                            }
                        }
                        Label
                        { 
                            text:" Alpha: "
                        }
                        SpinBox
                        {
                            id: alphaValue; 
                            decimals: 2
                            minimumValue: 0
                            maximumValue: 1
                            stepSize: 0.1
                            value: 1
                            enabled: true
                        }
                               
                        Button
                        {
                            id: applySaveQuality
                            action: applySaveQualityAction
                        }
                    }
                    CheckBox 
                    {
                        Layout.row: 1
                        Layout.column : 0
                        id: range1Chkbx; 
                        text: "range 1"; 
                        checked: true; 
                    }
                    SpinBox 
                    { 
                        Layout.row: 1
                        Layout.column : 1
                        id: range1Lbx; 
                        value: -1
                        decimals: 2
                        minimumValue: -999999999
                        maximumValue: 999999999
                        stepSize: 0.1
                        onValueChanged :
                        {
                            if (value >= range1Ubx.value) value = range1Ubx.value-0.01
                        }
                    }
                    Label
                    {
                        Layout.row: 1
                        Layout.column : 2
                        text:" to "
                    }
                    SpinBox 
                    { 
                        Layout.row: 1
                        Layout.column : 3
                        id: range1Ubx; 
                        decimals: 2
                        minimumValue : -999999999
                        maximumValue : 999999999    
                        stepSize: 0.1
                        value: 0.0
                        onValueChanged:
                        {
                            if (value <= range1Lbx.value) value = range1Lbx.value+0.01
                            if (value >= range3Lbx.value) value = range3Lbx.value-0.01
                            range2Lbx.value = value
                        }
                    }
                    ComboBox 
                    {
                        Layout.row: 1
                        Layout.column : 4
                        id: range1colorA
                        model:  [ "Red","Green","Blue","Cyan","Magenta","Yellow","Black","White"]
                        currentIndex: 0
                        onActivated:
                        {
                            range1colorA.currentIndex=index
                        }
                    }
                    ComboBox 
                    {
                        Layout.row: 1
                        Layout.column : 5
                        id: range1colorB
                        model:  [" ","Red","Green","Blue","Cyan","Magenta","Yellow","Black","White"]
                        currentIndex: 0
                        onActivated:
                        {
                            range1colorB.currentIndex=index
                        }
                    }
                    /*CheckBox 
                    {
                        id: range1LegendChkbx; 
                        text: "Show Legend"; 
                        checked: false; 
                        onClicked:
                        {
                            if(checked)
                            {
                                range2Offset = range2Offset + 30;
                                range3Offset = range3Offset + 30;
                            }
                            else
                            {
                                range2Offset = range2Offset - 30;
                                range3Offset = range3Offset - 30;
                            }
                        }
                    }*/
                    CheckBox 
                    {
                        Layout.row: 2
                        Layout.column : 0
                        id: range2Chkbx;
                        text: "range 2"; 
                        checked: true; 
                    }
                    SpinBox 
                    { 
                        Layout.row: 2
                        Layout.column : 1
                        id: range2Lbx; 
                        value: 0.0
                        decimals: 2
                        stepSize: 0.1
                        minimumValue : -999999999
                        maximumValue : 999999999    
                        enabled: false
                    }
                    Label
                    {
                        Layout.row: 2
                        Layout.column : 2
                        text:" to "
                    }
                    SpinBox 
                    { 
                        Layout.row: 2
                        Layout.column : 3
                        id: range2Ubx; 
                        value: 0.5
                        decimals: 2
                        stepSize: 0.1
                        minimumValue : -999999999
                        maximumValue : 999999999    
                        enabled: false
                    }
                    ComboBox 
                    {
                        Layout.row: 2
                        Layout.column : 4
                        id: range2colorA
                        model: [ "Red","Green","Blue","Cyan","Magenta","Yellow","Black","White"]
                        currentIndex: 1
                        onActivated:
                        {
                            range2colorA.currentIndex=index
                        }
                    }
                    ComboBox 
                    {
                        Layout.row: 2
                        Layout.column : 5
                        id: range2colorB
                        model: [ " " ,"Red","Green","Blue","Cyan","Magenta","Yellow","Black","White"]
                        currentIndex: 0
                        onActivated:
                        {
                            range2colorB.currentIndex=index
                        }
                    }
                    /*
                    Label
                    { 
                        text:"Alpha:"
                    }
                    SpinBox 
                    { 
                        id: alpha2bx; 
                        decimals: 2
                        minimumValue: 0
                        maximumValue: 1
                        stepSize: 0.1
                        value: 1
                        enabled: false
                        onValueChanged : 
                        {
                            updateAlpha()
                        }
                    }
                    CheckBox 
                    {
                        id: range2LegendChkbx; 
                        text: "Show Legend"; 
                        checked: false; 
                        onClicked:
                        {
                            if(checked)
                                range3Offset = range3Offset + 30;
                            else
                                range3Offset = range3Offset - 30;
                        }
                    }*/
                    CheckBox 
                    {
                        Layout.row: 3
                        Layout.column : 0
                        id: range3Chkbx; 
                        text: "range 3"; 
                        checked: true; 
                    }
                    SpinBox 
                    { 
                        Layout.row: 3
                        Layout.column : 1
                        id: range3Lbx; 
                        value: 0.5
                        decimals: 2
                        stepSize: 0.1
                        minimumValue : -999999999
                        maximumValue : 999999999   
                        onValueChanged : 
                        {
                            if (value <= range1Ubx.value) value = range1Ubx.value+0.01  
                            if (value >= range3Ubx.value) value = range3Ubx.value-0.01  
                            range2Ubx.value = value;
                        }
                    }
                    Label
                    {
                        Layout.row: 3
                        Layout.column : 2
                        text:" to "
                    }
                    SpinBox 
                    { 
                        Layout.row: 3
                        Layout.column : 3
                        id: range3Ubx; 
                        value: 1.0
                        decimals: 2
                        minimumValue : -999999999
                        maximumValue : 999999999   
                        stepSize: 0.1
                        onValueChanged : 
                        {
                            if (value <= range3Lbx.value) value = range3Lbx.value+0.01  
                        }
                    }
                    ComboBox 
                    {
                        Layout.row: 3
                        Layout.column : 4
                        id: range3colorA
                        model: [ "Red","Green","Blue","Cyan","Magenta","Yellow","Black","White"]
                        currentIndex: 2
                        onActivated:
                        {
                            range3colorA.currentIndex=index
                        }
                    }
                    ComboBox 
                    {
                        Layout.row: 3
                        Layout.column : 5
                        id: range3colorB
                        model: [" " ,"Red","Green","Blue","Cyan","Magenta","Yellow","Black","White"]
                        currentIndex: 0
                        activeFocusOnPress : true
                        onActivated:
                        {
                            range3colorB.currentIndex=index
                        }
                    }
                    /*Label
                    { 
                        text:"Alpha:"
                    }
                    SpinBox 
                    { 
                        id: alpha3bx; 
                        decimals: 2
                        minimumValue: 0
                        maximumValue: 1
                        stepSize: 0.1
                        value: 1
                        enabled: false
                        onValueChanged : 
                        {
                            updateAlpha()
                        }
                    }
                    CheckBox 
                    {
                        id: range3LegendChkbx;
                        text: "Show Legend";
                        checked: false; 
                    }*/
                    RowLayout 
                    {                    
                        Layout.row: 4
                        Layout.columnSpan : 7
                        Label
                        { 
                            text:"Select elements by quality: "
                        }
                        CheckBox
                        {
                            id: selectRange1 
                            checked: true
                            text: "Range 1"
                        }
                        CheckBox
                        {
                            id: selectRange2 
                            checked: false
                            text: "Range 2"
                        }
                        CheckBox
                        {
                            id: selectRange3
                            checked: false
                            text: "Range 3"
                        }                               
                        Button
                        {
                            id: buttonSelectByQuality
                            action : actionSelectByQuality
		                    tooltip: "Selects cells based on currently computed quality - this will not cause quality to be recomputed"
                        }
                    }
                }
                Button 
                {
		            text: "Compute"
		            tooltip: "Compute and visualize mesh quality"
                    onClicked: 
                    {
                        getLUTParametersForQuality();
                        indexOfMetricUsedForComputeQuality = chooseMetricFunction.currentIndex;
                        actionSelectByQuality.enabled = true;
		            }
		        }
            }
        }
        ColumnLayout
        {
            CheckBox
            {
                id: checkboxRelative
                checked : myMeshOptimizing.optionQualUseBase
                onClicked : myMeshOptimizing.optionQualUseBase = checked
                text: "Use relative quality - difference between this and baseline model"
            }
            BaseModelSelectGroupBox
            {
                enabled: checkboxRelative.checked
                Layout.fillWidth: true
                myMeshoptimizing: myMeshOptimizing
                onBaseModelChanged:
                {
                    adjustWindowSizeToContent(20, 20)
                }
            }
        }
    }
    property variant indexOfMetricUsedForComputeQuality: 100
	property variant ctfParamsArray: [[]]

    //Return an array to c++ with all the quality parameters setled in the GUI by the user
    function getLUTParametersForQuality()
    {

        var nbRanges = 0;

        //Count how many ranges determined by the user and send the data to c++
        if(range1Chkbx.checked)
        {
            ctfParamsArray[nbRanges] = [nbRanges, range1colorA.currentText, range1colorB.currentText, range1Lbx.value, range1Ubx.value];
            nbRanges = nbRanges + 1;
        }
        if(range2Chkbx.checked)
        {
            ctfParamsArray[nbRanges] = [nbRanges, range2colorA.currentText, range2colorB.currentText, range2Lbx.value, range2Ubx.value];
            nbRanges = nbRanges + 1;
        }
        if(range3Chkbx.checked)
        {
            ctfParamsArray[nbRanges] = [nbRanges, range3colorA.currentText, range3colorB.currentText, range3Lbx.value, range3Ubx.value];
            nbRanges = nbRanges + 1;
        }
        if (nbRanges > 0)
            myMeshOptimizing.QualityComputeAndVisualisation(ctfParamsArray, chooseMetricFunction.currentIndex, alphaValue.value)

		ctfParamsArray= [[]]
    }
    MeshOptimizing
    {
        id: myMeshOptimizing
    }
    
    Action 
    {
        id: applySaveQualityAction
        text: qsTr("Save Quality")
        onTriggered: saveQualityDialog.open()
    }

    FileDialog 
    {
        id: saveQualityDialog
        title: qsTr("Save quality as...")
        selectExisting: false
        nameFilters: ["Quality files (*.csv)"]
        onAccepted: myMeshOptimizing.exportQualityFile(saveQualityDialog.fileUrl, indexOfMetricUsedForComputeQuality)
    }

    Action 
    {
        id: actionSelectByQuality
        text: qsTr("Select")
        enabled: false
        onTriggered: 
        {      
            var parArray = [[]];
            var nbRanges = 0;
            parArray[0] = [1, -1] // by default use a range that will cause all to deselect
            //Count how many ranges determined by the user and send the data to c++
            if (selectRange1.checked)
                parArray[nbRanges++] = [range1Lbx.value, range1Ubx.value];
            if (selectRange2.checked)
                parArray[nbRanges++] = [range2Lbx.value, range2Ubx.value];
            if (selectRange3.checked)
                parArray[nbRanges] = [range3Lbx.value, range3Ubx.value];

            myMeshOptimizing.SelectByQuality(parArray)
        }
    }
 
}

       
