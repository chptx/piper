import QtQuick 2.5

import QtQuick.Dialogs 1.2
import QtQuick.Controls 1.4
import QtQuick.Layouts 1.2

import QtQml.Models 2.2

import VtkQuick 1.0
import Piper 1.0

import piper.AnthropometryModule 1.0

Item 
{
    id: root
    Layout.fillWidth: true
    property var rootPath: ""

    //Selected items in predictor list
    property var selectedPredictorItemsArray: [] 
    property var selectedPredictorItemsList

    //Selected items in measureOfInterest list
    property var selectedMoiItemsArray: [] 
    property var selectedMoiItemsList

    AnthropometryModule 
    {
        id:myAnthropometryModule
    }

    GridLayout 
    {
        rows: 4
        columns: 2
        Component.onCompleted:
        {
            rootPath = "file:/"+context.applicationDirPath
        }
        RowLayout 
        { 
            Layout.row: 0
            GroupBox
            {   
                Layout.column: 0
                title: "Parameter"   
                id: paramBox
                GridLayout 
                {
                    rows: 4
                    columns: 3
                    anchors.fill: parent
                    RowLayout 
                    { 
                        Layout.row: 0
                        Label 
                        {
                            id: resultDirLabel
                            Layout.column: 0
                            anchors.top: root.botom
                            anchors.topMargin: 10
                            Layout.fillWidth: true
                            Layout.alignment: Qt.AlignRight
                            text: "Result Dir :"
                        }
                        TextField 
                        {
                            Layout.column: 1
                            id: resultDirText
                            anchors.top: root.botom
                            anchors.topMargin: 10
                            width: 600
                            placeholderText: qsTr("Select result folder")
                            readOnly: true
                            Component.onCompleted: 
                            {
                               selectResultDir.folder = rootPath+"/../share/octave/anthropoPerso/result"
                               resultDirText.text = selectResultDir.folder
                            }
                        }
                        Button 
                        {
                            Layout.column: 2
                            tooltip: qsTr("Select sample folder")
                            anchors.top: root.botom
                            anchors.topMargin: 10
                            anchors.leftMargin: 10
                            anchors.left: resultDirText.right
                            iconSource: "qrc:///icon/document-open.png"
                            onClicked: selectResultDir.open()
                        }
                    }
                    RowLayout 
                    { 
                        Layout.row: 1
                        Label 
                        {
                            id: sampleDirLabel
                            Layout.column: 0
                            anchors.top: resultDirText.botom
                            anchors.topMargin: 10
                            Layout.fillWidth: true
                            Layout.alignment: Qt.AlignRight
                            text: "Sample Dir :"
                        }
                        TextField 
                        {
                            Layout.column: 1
                            id: sampleDirText
                            anchors.top: resultDirText.botom
                            anchors.topMargin: 10
                            width: 600
                            placeholderText: qsTr("Select sample folder")
                            readOnly: true
                            Component.onCompleted: 
                            {
                               selectSampleDir.folder = rootPath+"/../share/octave/anthropoPerso/result/sample"
                               sampleDirText.text = selectSampleDir.folder
                            }
                        }
                        Button 
                        {
                            Layout.column: 2
                            anchors.top: resultDirText.botom
                            anchors.topMargin: 10
                            tooltip: qsTr("Select database file")
                            anchors.leftMargin: 10
                            anchors.left: sampleDirText.right
                            iconSource: "qrc:///icon/document-open.png"
                            onClicked: selectSampleDir.open()
                        }
                    }
                    RowLayout 
                    {
                        Layout.row: 2
                        Label 
                        {
                            Layout.column: 0
                            anchors.top: sampleDirText.botom
                            anchors.topMargin: 10
                            Layout.fillWidth: true
                            Layout.alignment: Qt.AlignRight
                            text: "Regression Dir :"
                        }
                        TextField 
                        {
                            Layout.column: 1
                            id: regressDirText
                            anchors.top: sampleDirText.botom
                            anchors.topMargin: 10
                            width: 600
                            placeholderText: qsTr("Select regression folder")
                            readOnly: true
                            Component.onCompleted: 
                            {
                               selectRegressDir.folder = rootPath+"/../share/octave/anthropoPerso/result/regression"
                               regressDirText.text = selectRegressDir.folder
                            }
                        }
                        Button 
                        {
                            Layout.column: 2
                            anchors.top: sampleDirText.botom
                            anchors.topMargin: 10
                            tooltip: qsTr("Select database file")
                            anchors.leftMargin: 10
                            anchors.left: regressDirText.right
                            iconSource: "qrc:///icon/document-open.png"
                            onClicked: selectRegressDir.open()
                        }                           
                    }
                }
            }
        }
        RowLayout
        {
            Layout.row: 1
            GroupBox
            {
                id: criteriaBox
                title: "Population Criterias"
                anchors.top: paramBox.botom
                anchors.topMargin: 10

                Label 
                {
                    id: nbBinsLabel
                    anchors.leftMargin: 10        
                    text: "Number of bins :"
                }
                ComboBox
                {
                    id: nbBinsCombo
                    currentIndex: 0
                    model: [1,2,3]
                    anchors.left: nbBinsLabel.right
                    anchors.leftMargin: 10
                }

                Grid
                {
                    rows: 1  
                    columns: 3
                    anchors.top: nbBinsCombo.bottom
                    anchors.topMargin: 10   
                    Repeater
                    {
                        id: rectNbBinsRepeat
                        model: nbBinsCombo.currentText
                        visible: false

                          Rectangle
                          {
                            id: popCriteriasParams
                            width: 250
                            height: 120

                            Label
                            {
                                id: popPorcentageLabel
                                anchors.top: popCriteriasParams.top
                                anchors.topMargin: 14
                                anchors.left: popCriteriasParams.left
                                anchors.leftMargin: 10
                                text: "% of population :"
                            }
                            TextField 
                            {
                                id: popPorcentageTxt
                                anchors.top: popCriteriasParams.top
                                anchors.topMargin: 8
                                anchors.left: popPorcentageLabel.right
                                anchors.leftMargin: 10
                                placeholderText: qsTr("% of population")
                                readOnly: false
                                //inputMask : qsTr("9")
                                Component.onCompleted:
                                {
                                    if(nbBinsCombo.currentText ==1)
                                    {
                                        text= 100
                                        readOnly= true
                                    }
                                    if(nbBinsCombo.currentText ==2)
                                    {
                                        text= 50
                                        readOnly= false
                                    }
                                    if(nbBinsCombo.currentText ==3)
                                    {
                                        text= 33.333
                                        readOnly= false
                                    }
                                }
                            }
                            Label
                            {
                                id: genderLabel
                                anchors.top: popPorcentageLabel.bottom
                                anchors.topMargin: 14
                                anchors.left: popCriteriasParams.left
                                anchors.leftMargin: 10
                                text: "Gender :"
                            }
                            ComboBox 
                            {
                                id: genderCombo
                                anchors.top: popPorcentageTxt.bottom
                                anchors.topMargin: 8
                                anchors.left: popPorcentageLabel.right
                                anchors.leftMargin: 10
                                //Layout.column: 1
                                currentIndex: -10
                                model: [ "Male", "Female" ]
                            }
                            Label 
                            {
                                id: raceLabel 
                                anchors.top: genderLabel.bottom
                                anchors.topMargin: 14
                                anchors.left: popCriteriasParams.left
                                anchors.leftMargin: 10
                                text: "Race :"
                            }
                            ComboBox 
                            {
                                id: raceCombo
                                anchors.top: genderCombo.bottom
                                anchors.topMargin: 8
                                anchors.left: popPorcentageLabel.right
                                anchors.leftMargin: 10
                                currentIndex: -10
                                model: [ "Hispanic", "Black", "White", "Other" ]
                            }

                            Label 
                            {
                                id: ageLabel
                                anchors.top: raceLabel.bottom
                                anchors.topMargin: 14
                                anchors.left: popCriteriasParams.left
                                anchors.leftMargin: 10
                                text: "Age range :"
                            }
                            ComboBox 
                            {
                                id: ageRangeCombo
                                anchors.top: raceCombo.bottom
                                anchors.topMargin: 8
                                anchors.left: popPorcentageLabel.right
                                anchors.leftMargin: 10
                                currentIndex: -10
                                model: [ "[17,24]","[25,34]","[35,44]","[45,51]"]
                            }
                        }
                    }
                }
            }
        }
        RowLayout 
        { 
            Layout.row: 2
            GroupBox
            {
                title: "Regression Information"
                anchors.top: criteriaBox.botom
                anchors.topMargin: 10
                GridLayout 
                {
                    rows: 5
                    columns: 3
                    RowLayout 
                    { 
                        Layout.row: 0
                        Label 
                        {
                            id: anthroDataLabel
                            Layout.column: 0
                            text: "Anthropometric Dataset :"
                            anchors.top: anthroDataLabel.botom
                            anchors.topMargin: 10
                        }
                        ComboBox 
                        {
                            id: anthroDataCombo
                            Layout.column: 1
                            anchors.top: anthroDataLabel.botom
                            anchors.topMargin: 10
                            Layout.fillWidth: true
                            currentIndex: 0
                            model: ["ANSUR"]
                            Component.onCompleted:
                            {
                                if(currentIndex ==0)
                                {
                                    predictorList.setDataList(myAnthropometryModule.getDataBaseMemberList(anthroDataCombo.currentIndex))
                                    measureOfInterestTree.setDataList(myAnthropometryModule.getDataBaseMemberList(anthroDataCombo.currentIndex))
                                }
                            }
                            onCurrentIndexChanged:
                            {
                                //if(currentIndex ==0)
                                //{
                                //    predictorList.setDataList(myAnthropometryModule.getDataBaseMemberList(anthroDataCombo.currentIndex))
                                //    measureOfInterestTree.setDataList(myAnthropometryModule.getDataBaseMemberList(anthroDataCombo.currentIndex))
                                //}
                            }
                        }
                    }
                    RowLayout 
                    { 
                        Layout.row: 1
                        GroupBox
                        {
                            id: predictorBox
                            Layout.column: 0
                            title: "Predictor"   
                            anchors.top: anthroDataCombo.botom
                            anchors.topMargin: 10

                            //AnthropometryTreeBrowser
                            EntityTreeBrowser
                            {
                                anchors.top: predictorBox.botom
                                anchors.topMargin: 10
                                id: predictorList
                                visualizeSelected : false
                                Component.onCompleted: 
                                {
                                    visible = true
                                }
                            } 
                        }
                        GroupBox
                        {
                            title: "Measure of Interest"   
                            Layout.column: 1
                            anchors.left: predictorBox.right
                            anchors.leftMargin: 15

                            //AnthropometryTreeBrowser
                            EntityTreeBrowser
                            {
                                anchors.top: predictorBox.botom
                                anchors.topMargin: 10
                                id: measureOfInterestTree
                                visualizeSelected : false
                                Component.onCompleted: 
                                {
                                    visible = true
                                }
                            }
                        }
                    }
                    RowLayout
                    {
                        Layout.row: 3
                        Label 
                        {
                            Layout.column: 0
                            anchors.top: measureOfInterestTree.botom
                            anchors.topMargin: 10
                            Layout.alignment: Qt.AlignRight
                            text: "Regression mat file:"
                        }
                        TextField 
                        {
                            Layout.column: 1
                            id: regressionMatFileText
                            Layout.fillWidth: true
                            width: 600
                            placeholderText: qsTr("Define regression mat file")
                            readOnly: true
                        }
                        Button 
                        {
                            id: regressionDirButton
                            Layout.column: 2
                            anchors.top: measureOfInterestTree.botom
                            anchors.topMargin: 10
                            tooltip: qsTr("Select regression mat file")
                            anchors.leftMargin: 10
                            anchors.left: regressionMatFileText.right
                            iconSource: "qrc:///icon/document-open.png"
                            onClicked: selectRegressionMatFile.open()
                        }  
                    }
                }
            }
            GroupBox
            {
                id: repeaterGroupBox
                title: "Set predictors values"
                Layout.column: 2
                visible: false
                Rectangle
                {
                    id: repeaterRect
                    visible: false
                    Grid 
                    {
                        id: repeaterGrid
                        rows: selectedPredictorItemsArray.length;  
                        columns: 2
                        Repeater 
                        { 
                            id: fixedRepeat
                            model:0
                            Rectangle
                            { 
                                id: rectRepeatFixed
                                height: 25
                                width: 500;
                                Label
                                {
                                    id: labRepeat
                                    anchors.left: rectRepeatFixed.left
                                    anchors.leftMargin: 5
                                    text: selectedPredictorItemsList[index]
                                    Layout.fillWidth: true
                                }
                                TextField 
                                {
                                    anchors.left: rectRepeatFixed.left
                                    anchors.leftMargin: 210
                                    placeholderText: qsTr("Predictor input value")
                                    readOnly: false
                                    inputMask : qsTr("999")
                                    Layout.fillWidth: true
                                }
                            }
                        }
                    }
                }
            }
            Label
            {
                id: nbSamplesFixedValueLabel
                text: "Size of samples :"
                anchors.left: repeaterGroupBox.right
                anchors.leftMargin: 20
                anchors.bottom: repeaterGroupBox.bottom
                anchors.bottomMargin: 10
                visible: false
            }
            Slider 
            {   
                id: nbSamplesFixedValueSlider
                width: 50;
                maximumValue: 1000
                stepSize: 2.0
                anchors.bottom: repeaterGroupBox.bottom
                anchors.bottomMargin: 10
                anchors.left: nbSamplesFixedValueLabel.right
                anchors.leftMargin: 20
                Layout.fillWidth: true
                value: 100
                visible: false
            }
            Label 
            {
                id: nbSamplesFixedValueText
                anchors.bottom: repeaterGroupBox.bottom
                anchors.left: nbSamplesFixedValueSlider.rightv
                anchors.bottomMargin: 10
                anchors.leftMargin: 20
                text: nbSamplesFixedValueSlider.value
                visible: false
            }
        }
        GridLayout
        {
            rows: 3
            columns: 5
            RowLayout 
            { 
                Layout.row: 0
                Label 
                {
                    id: sampleInputLabel
                    Layout.column: 0
                    text: "Sample input type :"
                    anchors.top: sampleInputValueLabel.botom
                    anchors.topMargin: 10
                    visible: false
                }
                ComboBox
                {
                    id: sampleInputCombo
                    Layout.column: 1
                    anchors.top: sampleInputValueLabel.botom
                    anchors.topMargin: 10
                    currentIndex: -10
                    model: [ "Normal" ]
                    visible: false
                }
            }
            RowLayout 
            { 
                Layout.row: 1
                Label
                {
                    id: nbSamplesSampledLabel 
                    Layout.column: 2
                    text: "Size of samples :"
                    visible: false
                }
                Slider 
                {
                    id: nbSamplesSampledValueSlider  
                    Layout.column: 3
                    maximumValue: 1000
                    stepSize: 2.0
                    visible: false
                    value: 100
                    updateValueWhileDragging : true
                }
                Label 
                {
                    id: nbSamplesSampledValueText
                    anchors.left: nbSamplesSampledValueSlider.right
                    anchors.leftMargin: 10
                    text: nbSamplesSampledValueSlider.value
                    visible: false
                    Layout.column: 4
                }
            }
            RowLayout 
            { 
                Layout.row: 2
                Label 
                {
                    id: sampleInRefPopMatFileLabel
                    Layout.column: 0
                    anchors.top: sampleOutputLabel.botom
                    anchors.topMargin: 10
                    Layout.alignment: Qt.AlignRight
                    text: "Sample input reference population mat file :"
                    visible: false
                }
                TextField 
                {
                    Layout.column: 1
                    id: sampleInRefPopMatFileText
                    anchors.top: sampleOutputLabel.botom
                    anchors.topMargin: 10
                    placeholderText: qsTr("Sample input reference population mat file")
                    readOnly: true
                    visible: false
                }
                Button 
                {
                    id: sampleInRefPopMatFileButton
                    Layout.column: 2
                    anchors.topMargin: 10
                    tooltip: qsTr("Select database file")
                    anchors.leftMargin: 10
                    iconSource: "qrc:///icon/document-open.png"
                    onClicked: selectSampleInRefPopMatFile.open()
                    visible: false
                } 
            }
        }
        RowLayout
        {
            Layout.row: 3
            GroupBox
            {
                id: sampleInfoBox
                title: "Sample Information :"
                anchors.top: paramBox.botom
                anchors.topMargin: 10
                GridLayout
                {
                    rows: 8
                    columns: 2
                    RowLayout 
                    { 
                        Layout.row: 0

                        Label 
                        {
                            id: sampleTypeLabel
                            Layout.column: 0
                            text: "Sample Type :"
                            Layout.fillWidth: true
                            anchors.topMargin: 10
                        }
                        ComboBox 
                        {
                            id: sampleTypeCombo
                            Layout.column: 1
                            anchors.top: sampleInfoBox.botom
                            anchors.topMargin: 10
                            currentIndex: -10
                            width: 200
                            model: [ "MeanOnly", "SampledOutput", "MeanOnly/SampledOutput" ]
                            onCurrentIndexChanged:
                            {
                               showHideItemsSampledOutputCombo(currentIndex)
                            }
                        }
                    }
                    RowLayout
                    {
                        Layout.row: 1
                        Label 
                        {
                            id: meanOnlyFileLabel
                            Layout.column: 0
                            anchors.topMargin: 10
                            anchors.leftMargin: 10
                            Layout.fillWidth: true
                            Layout.alignment: Qt.AlignRight
                            text: "MeanOnly file:"
                            visible: false
                        }
                        TextField 
                        {
                            id: meanOnlyFileText
                            Layout.column: 1
                            anchors.top: sampleTypeLabel.botom
                            anchors.topMargin: 10
                            placeholderText: qsTr("Select meanOnly file")
                            readOnly: true
                            visible: false
                        }
                        Button 
                        {
                            id: meanOnlyFileButton
                            Layout.column: 2
                            anchors.top: sampleTypeLabel.botom
                            anchors.topMargin: 10
                            tooltip: qsTr("Select sampledOut file")
                            iconSource: "qrc:///icon/document-open.png"
                            onClicked: selectMeanOnlyFile.open()
                            visible: false
                        }  
                    }
                    RowLayout
                    {
                        Layout.row: 2
                        Label 
                        {
                            id: sampledOutputFileLabel
                            Layout.column: 0
                            anchors.top: meanOnlyFileLabel.botom
                            anchors.topMargin: 10
                            Layout.alignment: Qt.AlignRight
                            text: "SampledOutput file:"
                            Layout.fillWidth: true
                            visible: false
                        }
                        TextField 
                        {
                            id: sampledOutputFileText
                            Layout.column: 1
                            anchors.top: meanOnlyFileLabel.botom
                            anchors.topMargin: 10
                            placeholderText: qsTr("Select sampledOutput file")
                            readOnly: true
                            visible: false
                        }
                        Button 
                        {
                            id: sampledOutputFileButton
                            Layout.column: 2
                            anchors.top: meanOnlyFileLabel.botom
                            anchors.topMargin: 10
                            tooltip: qsTr("Select sampledOutput file")
                            iconSource: "qrc:///icon/document-open.png"
                            onClicked: selectSampledOutputFile.open()
                            visible: false
                        }  
                    }
                    RowLayout
                    {
                        Layout.row: 3
                        Label 
                        {
                            id: sampleInputTypeLabel
                            Layout.column: 0
                            text: "Sample input type :"
                            Layout.fillWidth: true
                            anchors.top: sampledOutputFileLabel.botom
                            anchors.topMargin: 10
                        }
                        ComboBox
                        {
                            id: sampleInputTypeCombo
                            Layout.column: 1
                            anchors.top: sampledOutputFileLabel.botom
                            anchors.topMargin: 10
                            currentIndex: -10
                            model: [ "Fixed Predictor", "Sampled Predictor" ]
                            onCurrentIndexChanged:
                            {
                                showHideItemsFixedOrSampledPred(currentIndex)
                            }
                        }
                    }
                    RowLayout
                    {
                        Layout.row: 4
                        Label
                        {
                            id: sampleInputValueLabel
                            Layout.column: 0 
                            anchors.top: sampleInputTypeLabel.botom
                            anchors.topMargin: 10
                            text: "Sample input value :"
                            visible: false
                        }
                        TextField 
                        {
                            id: sampleInputValueText
                            Layout.column: 1
                            anchors.top: sampleInputTypeLabel.botom
                            anchors.topMargin: 10
                            placeholderText: qsTr("Sample input value")
                            readOnly: false
                            visible: false
                        }
                    }
                    RowLayout
                    {
                        Layout.row: 5
                        
                        RowLayout
                        {
                            Layout.row: 8
                            Label 
                            {
                                id: sampleOutputLabel
                                Layout.column: 0
                                text: "Sample Output type :"
                                anchors.top: sampleInputLabel.botom
                                anchors.topMargin: 10
                            }
                            ComboBox
                            {
                                id: sampleOutputCombo
                                Layout.column: 1
                                anchors.top: sampleInputLabel.botom
                                anchors.topMargin: 10
                                currentIndex: -10
                                model: [ "Normal" ]
                            }
                        }
                    }
                }   
            }
            Button
            {
                id: generateData
                tooltip: qsTr("Generate")
                iconSource: "qrc:///icon/arrow-right.png"
                onClicked: sendInputDataToCpp()             
            }
        }

        FileDialog 
        {
            id: selectResultDir
            title: qsTr("Set result directory...")
            selectFolder: true
            onAccepted: 
            {
                resultDirText.text = selectResultDir.fileUrl
            }
        }
       
        FileDialog 
        {
            id: selectSampleDir
            title: qsTr("Set sample directory...")
            selectFolder: true
            onAccepted: 
            {
                sampleDirText.text = selectSampleDir.fileUrl
            }
        }
        FileDialog 
        {
            id: selectRegressDir
            title: qsTr("Set regression directory...")
            selectFolder: true
            onAccepted: 
            {
                regressDirText.text = selectRegressDir.fileUrl
            }
        }  
        FileDialog 
        {
            id: selectMeanOnlyFile
            title: qsTr("Select meanOnly file...")
            selectExisting: false
            onAccepted: 
            {
                meanOnlyFileText.text = selectMeanOnlyFile.fileUrl
            }
        }  
       
        FileDialog 
        {
            id: selectSampledOutputFile
            title: qsTr("Select sampledOutput file...")
            selectExisting: false
            onAccepted: 
            {
                sampledOutputFileText.text = selectSampledOutputFile.fileUrl
            }
        } 
        FileDialog 
        {
            id: selectRegressionMatFile
            title: qsTr("Select regression mat file...")
            selectExisting: false
            onAccepted: 
            {
                regressionMatFileText.text = selectRegressionMatFile.fileUrl
            }
        }
        FileDialog 
        {
            id: selectSampleInRefPopMatFile
            title: qsTr("Select sample input reference population mat file...")
            selectExisting: false
            onAccepted: 
            {
                sampleInRefPopMatFileText.text = selectSampleInRefPopMatFile.fileUrl
            }
        }
    }

    property variant userInputArray: [[]]
    property var ansurDataBasePath: "" 

    //Return an array to c++ with all the input setled in the GUI by the user
    //With the proper format to be easy to port to octave script
    function sendInputDataToCpp() 
    {    
        var nbLines = 0;
        //tells us how many criterias are defined by user

        userInputArray[nbLines++] =  "Parameter,"+"CodeDir," +rootPath+ "/../share/octave/anthropoPerso/script/"

        if(anthroDataCombo.currentIndex == 0 && anthroDataCombo.currentIndex != -10)
            userInputArray[nbLines++] =  "Parameter,"+"DatabaseDir," +rootPath+ "/../share/octave/anthropoPerso/dataBase/ANSUR/"
        
        //If the input are defined in the GUI, stock them in the array
        if(resultDirText.text != "")
            userInputArray[nbLines++] = "Parameter,ResultsDir,"+resultDirText.text;
        
        if(regressDirText.text != "")
            userInputArray[nbLines++] = "Parameter,RegressionDir,"+regressDirText.text;

        if(sampleDirText.text != "")
            userInputArray[nbLines++] = "Parameter,SampleDir,"+sampleDirText.text;

        if(anthroDataCombo.currentIndex != -10)
            userInputArray[nbLines++] = "RegressionInformation,AnthropometricDataset,"+anthroDataCombo.currentText


       
        //Get list of selected predictors
        if(selectedPredictorItemsList.length != 0)
        {
            for(var i=0; i<fixedRepeat.count; ++i)
            {
                if(fixedRepeat.itemAt(i).children != null)
                    userInputArray[nbLines++] = "RegressionInformation,Predictor,"+fixedRepeat.itemAt(i).children[0].text+","
            }
        }
        
        //Get list of selected measure of interest
        if(selectedMoiItemsList.length!= 0)
        {
            //userInputArray[nbLines++] = "SampleInformation,SampleInputType,SampledPredictor"

            for(var i=0; i<selectedMoiItemsList.length; ++i)
                userInputArray[nbLines++] = "RegressionInformation,MeasurementOfInterest,"+selectedMoiItemsList[i]+","
        } 

        if(regressionMatFileText.text != "")
            userInputArray[nbLines++] = "RegressionInformation,RegressionMatFilename,"+regressionMatFileText.text
        
        userInputArray[nbLines++] = "RegressionInformation,PopulationDescriptor,NumberOfBins,"+nbBinsCombo.currentText+",,,,,,"

        //Dealing with the criterias in one line
        for(var i=0; i<rectNbBinsRepeat.count; ++i)
        {
            var nbCriterias =0;
            var subString = ""

            if(rectNbBinsRepeat.itemAt(i).children[3].currentIndex != -10)
            {
                subString += "Gender,"+(rectNbBinsRepeat.itemAt(i).children[3].currentIndex+1)+","
                nbCriterias++
            }
                  
            if(rectNbBinsRepeat.itemAt(i).children[5].currentIndex != -10)
            {
                if(rectNbBinsRepeat.itemAt(i).children[5].currentText == "Hispanic")
                {
                    subString += "Race,H,"
                }

                  
                else if(rectNbBinsRepeat.itemAt(i).children[5].currentText == "Black")
                {
                    subString += "Race,B,"
                }

                
                else if(rectNbBinsRepeat.itemAt(i).children[5].currentText == "White")
                {
                    subString += "Race,W,"
                }

                
                else if(rectNbBinsRepeat.itemAt(i).children[5].currentText == "Other")
                {
                    subString += "Race,O,"
                }
                nbCriterias++
            }
            //Add age criterias to substring
            if(rectNbBinsRepeat.itemAt(i).children[7].currentIndex != -10)
            {
                    subString += "Age,"+rectNbBinsRepeat.itemAt(i).children[7].currentText+","
                    nbCriterias++
            }
             userInputArray[nbLines++] = "RegressionInformation,PopulationDescriptor,Bin,"+nbBinsCombo.currentText+",percentage,"+rectNbBinsRepeat.itemAt(i).children[1].text+",NCriteria,"+nbCriterias+","+subString
        }        
        

        if(sampleTypeCombo.currentIndex != -10)
        {
            userInputArray[nbLines++] = "SampleInformation,SampleOutputType,"+'"'+sampleTypeCombo.currentText+'"'
            if(sampleTypeCombo.currentIndex == 0 && meanOnlyFileText.text!="")
            {
                 userInputArray[nbLines++] = "SampleInformation,SampleMeanOnlyXMLFilename,"+meanOnlyFileText.text
            }
            if(sampleTypeCombo.currentIndex == 1 && sampledOutputFileText.text!="")
            {                                                                       
                userInputArray[nbLines++] = "SampleInformation,SampleSampledOutputXMLFilename,"+sampledOutputFileText.text
            }
            if(sampleTypeCombo.currentIndex == 2 && meanOnlyFileText.text!="" &&  sampledOutputFileText.text!="")
            {                                                                  
                userInputArray[nbLines++] = "SampleInformation,SampleMeanOnlyXMLFilename,"+meanOnlyFileText.text
                userInputArray[nbLines++] = "SampleInformation,SampleSampledOutputXMLFilename,"+sampledOutputFileText.text
            }
        }
        
        if(sampleInputTypeCombo.currentIndex != -10)
        {         
            //Fixed Predictors
            if(sampleInputTypeCombo.currentIndex == 0)
            {
                userInputArray[nbLines] ="SampleInformation,SampleInputValues,"
                for(var i=0; i<fixedRepeat.count; ++i)
                {
                    if(fixedRepeat.itemAt(i).children != null)
                    {
                        userInputArray[nbLines] += fixedRepeat.itemAt(i).children[0].text+","+ fixedRepeat.itemAt(i).children[1].text+","
                    }
                }
                                
                if(sampleTypeCombo.currentIndex == 1)
                {
                    userInputArray[nbLines] += "nbSamples,"+nbSamplesFixedValueText.text 
                }
                nbLines++
            }
            //Sampled Predictors
            if(sampleInputTypeCombo.currentIndex == 1)
            {
                
                userInputArray[nbLines++] = "SampleInformation,SampleInputType,SampledPredictor"


                if(sampleInputCombo.currentIndex !=-10)
                    userInputArray[nbLines++] = "SampleInformation,SampleInputPDFType,"+sampleInputCombo.currentText

                if(sampleInRefPopMatFileText.text !="")
                    userInputArray[nbLines++] = "SampleInformation,SampleInputReferencePopulationMatFilename,"+sampleInRefPopMatFileText.text

                userInputArray[nbLines++] = "nbSamples,"+nbSamplesSampledValueSlider.value 
            }
        }
        if(sampleOutputCombo.currentIndex !=-10)
            userInputArray[nbLines++] = "SampleInformation,SampleOutputPDFType,"+sampleOutputCombo.currentText 

        //Send the full array to C++
        myAnthropometryModule.generateCsvInputFileFromUserInput(userInputArray);
    }

    function showHideItemsFixedOrSampledPred(currentIndex)
    {
        if( currentIndex == 0) //fixedpred
        {
            selectedPredictorItemsArray = predictorList.getSelectedItems()
            selectedPredictorItemsList = myAnthropometryModule.getSelectedDataBaseMemberInAList(selectedPredictorItemsArray)
            fixedRepeat.model = selectedPredictorItemsList.length                        
            
            selectedMoiItemsArray = measureOfInterestTree.getSelectedItems()
            selectedMoiItemsList = myAnthropometryModule.getSelectedDataBaseMemberInAList(selectedMoiItemsArray)

            repeaterGroupBox.visible = true
            repeaterRect.visible = true
                                   
            nbSamplesFixedValueLabel.visible = false
            nbSamplesFixedValueSlider.visible = false
            nbSamplesFixedValueText.visible = false

            nbSamplesSampledLabel.visible = false
            nbSamplesSampledValueSlider.visible = false
            nbSamplesSampledValueText.visible = false

            sampleInputLabel.visible = false
            sampleInputCombo.visible = false

            sampleInRefPopMatFileLabel.visible = false
            sampleInRefPopMatFileText.visible = false
            sampleInRefPopMatFileButton.visible = false

            if(sampleTypeCombo.currentIndex == 1) //SampledOutput
            {
                nbSamplesFixedValueLabel.visible= true
                nbSamplesFixedValueSlider.visible= true
                nbSamplesFixedValueText.visible= true
            }
        }
        if( currentIndex == 1) //samplePred
        {
            repeaterGroupBox.visible = false
            repeaterRect.visible = false

            selectedMoiItemsArray = measureOfInterestTree.getSelectedItems()
            selectedMoiItemsList = myAnthropometryModule.getSelectedDataBaseMemberInAList(selectedMoiItemsArray)

            nbSamplesFixedValueLabel.visible = true
            nbSamplesFixedValueSlider.visible = true
            nbSamplesFixedValueText.visible = true

            sampleInputLabel.visible = true
            sampleInputCombo.visible = true

            sampleInRefPopMatFileLabel.visible = true
            sampleInRefPopMatFileText.visible = true
            sampleInRefPopMatFileButton.visible = true

            nbSamplesSampledLabel.visible = true
            nbSamplesSampledValueSlider.visible = true
            nbSamplesSampledValueText.visible = true

            nbSamplesFixedValueLabel.visible= false
            nbSamplesFixedValueSlider.visible= false
            nbSamplesFixedValueText.visible= false
        }
    }
    function showHideItemsSampledOutputCombo(currentIndex)
    {
        //MeanOnly
        if( currentIndex == 0)
        {
            meanOnlyFileLabel.visible = true
            meanOnlyFileText.visible = true
            meanOnlyFileButton.visible = true

            //Hide sampledOutput label and text
            sampledOutputFileLabel.visible = false
            sampledOutputFileText.visible = false
            sampledOutputFileButton.visible = false
                                    
            nbSamplesFixedValueLabel.visible= false
            nbSamplesFixedValueSlider.visible= false
            nbSamplesFixedValueText.visible= false
        }
        if( currentIndex == 1)
        {
            sampledOutputFileLabel.visible = true
            sampledOutputFileText.visible = true
            sampledOutputFileButton.visible = true

            //Hide meanOnly label and text
            meanOnlyFileLabel.visible = false
            meanOnlyFileText.visible = false
            meanOnlyFileButton.visible= false
        }
        if( currentIndex == 2)
        {
            meanOnlyFileLabel.visible = true
            meanOnlyFileText.visible = true
            meanOnlyFileButton.visible= true

            sampledOutputFileLabel.visible = true
            sampledOutputFileText.visible = true
            sampledOutputFileButton.visible = true

            nbSamplesFixedValueLabel.visible= false
            nbSamplesFixedValueSlider.visible= false
            nbSamplesFixedValueText.visible= false
        }
    }
}
