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
    property string rootPath: ""

    //Selected items in predictor list
    property var selectedPredictorItemsArray: [] 
    property var selectedPredictorItemsList

    //Selected items in measureOfInterest list
    property var selectedMoiItemsArray: []
    property var selectedMoiItemsList


    Component.onCompleted:
    {
        rootPath = "file:/"+context.applicationDirPath
        myAnthropometryModule.checkIfResultFolderExists(context.applicationDirPath+"/../share/octave/anthropoPerso/result")
    }
    AnthropometryModule 
    {
        id:myAnthropometryModule
    }

    ScrollView 
    {
        anchors.fill: parent
        GridLayout 
        {
            rows: 4
            columns: 2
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
                        rows: 3
                        columns: 3
                        anchors.fill: parent
                        RowLayout 
                        { 
                            Layout.row: 0
                            Label 
                            {
                                id: sampleDirLabel
                                Layout.column: 0
                                Layout.fillWidth: true
                                Layout.alignment: Qt.AlignRight
                                text: "Sample Dir :"
                            }
                            TextField 
                            {
                                Layout.column: 1
                                id: sampleDirText
                                placeholderText: qsTr("Select sample folder")
                                Component.onCompleted: 
                                {
                                   selectSampleDir.folder = rootPath+"/../share/octave/anthropoPerso/result/sample"
                                   sampleDirText.text = selectSampleDir.folder
                                }
                            }
                            Button 
                            {
                                Layout.column: 2
                                tooltip: qsTr("Select sample folder")
                                iconSource: "qrc:///icon/document-open.png"
                                onClicked:
                                {
                                    myAnthropometryModule.checkIfResultFolderExists(context.applicationDirPath+"/../share/octave/anthropoPerso/result")
                                    selectSampleDir.open()
                                }
                            }
                        }
                        RowLayout 
                        {
                            Layout.row: 1
                            Label 
                            {
                                Layout.column: 0
                                Layout.fillWidth: true
                                Layout.alignment: Qt.AlignRight
                                text: "Regression Dir :"
                            }
                            TextField 
                            {
                                Layout.column: 1
                                id: regressDirText
                                placeholderText: qsTr("Select regression folder")
                                Component.onCompleted: 
                                {
                                   selectRegressDirFileDialog.folder = rootPath+"/../share/octave/anthropoPerso/result/regression"
                                   regressDirText.text = selectRegressDirFileDialog.folder
                                }
                            }
                            Button 
                            {
                                Layout.column: 2
                                tooltip: qsTr("Select database folder")
                                iconSource: "qrc:///icon/document-open.png"
                                onClicked:
                                {
                                    myAnthropometryModule.checkIfResultFolderExists(context.applicationDirPath+"/../share/octave/anthropoPerso/result")
                                    selectRegressDirFileDialog.open()
                                } 
                            }                           
                        }
                        RowLayout
                        {
                            Layout.row: 2
                            Label 
                            {
                                id: anthroDataLabel
                                Layout.column: 0
                                text: "Anthropometric Dataset :"
                            }
                            ComboBox 
                            {
                                id: anthroDataCombo
                                Layout.column: 1
                                model: [" ", "ANSUR"]
                                onCurrentIndexChanged:
                                {
                                    if(openExistingRegFile.checked == true)
                                    {
                                        //Force the index at 0 and clean the ansur tree lists
                                        currentIndex = 0
                                        predictorList.setDataList([])
                                        measureOfInterestTree.setDataList([])
                                    }
                                    else if(currentText =="ANSUR")
                                    {
                                        predictorList.setDataList(myAnthropometryModule.getDataBaseMemberList(anthroDataCombo.currentText))
                                        measureOfInterestTree.setDataList(myAnthropometryModule.getDataBaseMemberList(anthroDataCombo.currentText))
                                    }
                                    else if(currentIndex ==0)
                                    {
                                        predictorList.setDataList([])
                                        measureOfInterestTree.setDataList([])
                                    }
                                }
                                
                                onActivated: 
                                {
                                     if(openExistingRegFile.checked == true)
                                        context.logWarning("This option is disabled when loading existing regression file")
                                }
                                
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
                    anchors.topMargin: 20
                    Label 
                    {
                        id: nbBinsLabel
                        anchors.leftMargin: 10      
                        text: "Number of bins :"
                    }
                    ComboBox
                    {
                        id: nbBinsCombo
                        model: [" ",1,2,3]
                        anchors.left: nbBinsLabel.right
                        anchors.leftMargin: 10
                        onCurrentIndexChanged:
                        {
                            if(openExistingRegFile.checked== true)
                               currentIndex = 0
                        }
                        onActivated: 
                        {
                             if(openExistingRegFile.checked == true)
                                context.logWarning("This option is disabled when loading existing regression file")
                        }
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
                                    Component.onCompleted:
                                    {
                                        if(nbBinsCombo.currentText === "1")
                                            text= "100"
                                        if(nbBinsCombo.currentText === "2")
                                            text= "50"
                                        if(nbBinsCombo.currentText === "3")
                                            text= "33.3"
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
                                    model: [ " ", "Male", "Female" ]
                                }
                                Label 
                                {
                                    id: raceLabel 
                                    anchors.top: genderLabel.bottom
                                    anchors.topMargin: 14
                                    anchors.left: popCriteriasParams.left
                                    anchors.leftMargin: 10
                                    text: "Ethnicity :"
                                }
                                ComboBox 
                                {
                                    id: raceCombo
                                    anchors.top: genderCombo.bottom
                                    anchors.topMargin: 8
                                    anchors.left: popPorcentageLabel.right
                                    anchors.leftMargin: 10
                                    model: [ " ", "Hispanic", "Black", "White" , "Asian" ]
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
                                    model: [" ", "[17,24]","[25,34]","[35,44]","[45,51]"]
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
                    GridLayout 
                    {
                        rows: 4
                        columns: 3
                        RowLayout 
                        { 
                            Layout.row: 0
                            GroupBox
                            {
                                id: predictorBox
                                Layout.column: 0
                                title: "Predictor"  

                                //AnthropometryTreeBrowser
                                EntityTreeBrowser
                                {
                                    id: predictorList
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
                                EntityTreeBrowser
                                {
                                    id: measureOfInterestTree
                                    Component.onCompleted: 
                                    {
                                        visible = true
                                    }
                                }
                            }
                        }
                        RowLayout
                        {
                            Layout.row: 1
                            ExclusiveGroup { id: tabPositionGroup }
                            RadioButton 
                            {
                                id: generateNewRegFile
                                text: "Generate new regression file"
                                exclusiveGroup: tabPositionGroup
                                onClicked:
                                {
                                    generateNewRegFileLabel.visible= true
                                    generateNewRegFileTextfield.visible= true
                                    generateNewRegFileButton.visible= true

                                    selectExistingRegFileLabel.visible= false
                                    selectExistingRegFileTextfield.visible= false
                                    selectExistingRegFileButton.visible= false

                                    selectExistingRegFileSampled.visible= false

                                }
                            }
                            RadioButton 
                            {
                                id: openExistingRegFile
                                text: "Load existing regression file"
                                exclusiveGroup: tabPositionGroup
                                onClicked:
                                {
                                    generateNewRegFileLabel.visible= false
                                    generateNewRegFileTextfield.visible= false
                                    generateNewRegFileButton.visible= false

                                    selectExistingRegFileLabel.visible= true
                                    selectExistingRegFileTextfield.visible= true
                                    selectExistingRegFileButton.visible= true

                                    selectExistingRegFileSampled.visible= true

                                    //selectedPredictorItemsArray.length = 0;
                                    //repeaterGroupBox.visible = false;
                                    //selectedPredictorItemsList.length = 0;

                                    nbBinsCombo.currentIndex= 0
                                    anthroDataCombo.currentIndex= 0
                                }
                            }
                        }
                        RowLayout
                        {
                            Layout.row: 2
                            Label 
                            {
                                id: generateNewRegFileLabel
                                Layout.column: 0
                                Layout.alignment: Qt.AlignRight
                                text: "Regression mat filename:"
                                visible: false
                            }
                            TextField 
                            {
                                id: generateNewRegFileTextfield
                                Layout.column: 1
                                Layout.fillWidth: true
                                placeholderText: qsTr("Regression mat filename")
                                visible: false
                           
                            }
                            Button
                            {            
                                id: generateNewRegFileButton
                                tooltip: qsTr("Generate")
                                text: "Generate Regression"
                                onClicked: 
                                {
                                    if(generateNewRegFileTextfield.text == "")
                                        context.logWarning("Please set a name for the regression file.")
                                    else if(regressDirText.text == "")
                                        context.logWarning("Please select a regression folder.")
                                    else if(anthroDataCombo.currentIndex ==0)
                                        context.logWarning("Please select an anthropometric dataset.")
                                    else if(generateNewRegFile.checked === true && selectedPredictorItemsArray.length == 0)
                                        context.logWarning("You must select some predictors in order to generate regression file")
                                    else if(generateNewRegFile.checked === true && selectedMoiItemsArray.length == 0)
                                        context.logWarning("You must select some measure of interest in order to generate regression file")
                                    else if(nbBinsCombo.currentIndex == 0)
                                        context.logWarning("Please define a population in order to generate a new regression file")
                                    else if(checkIfPopulationDefined() == false)
                                        context.logWarning("Please define criterias for a population in order to generate a new regression file")
                                    else
                                        sendInputDataToCpp()   
                                } 
                                visible: false         
                            }
                        }
                        RowLayout
                        {
                            Layout.row: 3
                            Label 
                            {
                                id: selectExistingRegFileLabel
                                Layout.column: 0
                                Layout.alignment: Qt.AlignRight
                                text: "Select existing regression file:"
                                visible: false
                            }
                            TextField 
                            {
                                id: selectExistingRegFileTextfield
                                Layout.column: 1
                                Layout.fillWidth: true
                                placeholderText: qsTr("Select existing regression file")
                                readOnly: false
                                Component.onCompleted: 
                                {
                                    selectRegressFileFiledialog.folder = rootPath+"/../share/octave/anthropoPerso/result/regression"
                                }
                                visible: false
                            }
                            Button 
                            {
                                id: selectExistingRegFileButton
                                Layout.column: 2
                                tooltip: qsTr("Select existing regression file")
                                iconSource: "qrc:///icon/document-open.png"
                                onClicked: selectRegressFileFiledialog.open()
                                visible: false
                            }
                        }
                    }
                }
                GroupBox
                {
                    id: repeaterGroupBox
                    //title: "Set predictors"
                    Layout.column: 2
                    visible: false
                    GridLayout
                    {
                        rows:1
                        columns: 3
                       
                        RowLayout
                        {
                            id: repeaterRectRow
                            Layout.row:0
                            anchors.topMargin: 10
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
                                        width: 250
                                        Label
                                        {
                                            id: labRepeat
                                            text: selectedPredictorItemsList[index]
                                            Layout.fillWidth: true
                                            anchors.left: rectRepeatFixed.left
                                            anchors.leftMargin: 10
                                        }
                                        TextField 
                                        {
                                            placeholderText: qsTr("Predictor input value")
                                            readOnly: false
                                            inputMask : qsTr("9999")
                                            anchors.left: labRepeat.right
                                            anchors.leftMargin: 20
                                            anchors.right: rectRepeatFixed.right
                                            anchors.rightMargin: 10
                                        }
                                    }
                                }
                            }
                        }            
                    }
                    GridLayout
                    {
                        id: sampledPredictorInputRect
                        rows: 3
                        columns: 5
                        visible: false
                        RowLayout 
                        { 
                            Layout.row: 0
                            Label 
                            {
                                id: sampleInputLabel
                                Layout.column: 0
                                text: "Sample input type :"
                            }
                            ComboBox
                            {
                                id: sampleInputCombo
                                Layout.column: 1
                                Layout.fillWidth: true
                                currentIndex: -10
                                model: [ "Normal" ]
                            }
                        }
                        RowLayout 
                        { 
                            Layout.row: 1

                            Label
                            {
                                id: nbSamplesSampledLabel 
                                Layout.column: 2
                                text: "Number of samples :"
                            }
                            Slider 
                            {
                                id: nbSamplesSampledValueSlider  
                                Layout.column: 3
                                Layout.fillWidth: true
                                maximumValue: 1000
                                stepSize: 1.0
                                value: 0
                                updateValueWhileDragging : true
                            }
                            TextInput 
                            {
                                id: nbSamplesSampledValueText
                                text: nbSamplesSampledValueSlider.value
                                Layout.column: 2
                                validator: IntValidator { bottom:0; top: 1000}  
                                onTextChanged: 
                                {
                                    if(nbSamplesSampledValueText.text =="")
                                        nbSamplesSampledValueSlider.value = 0
                                    else
                                        nbSamplesSampledValueSlider.value = nbSamplesSampledValueText.text
                                }
                            }
                        }
                        RowLayout 
                        { 
                            id: selectExistingRegFileSampled
                            visible: true
                            Layout.row: 2
                            Label 
                            {
                                id: sampleInRefPopMatFileLabel
                                Layout.column: 0
                                Layout.alignment: Qt.AlignRight
                                text: "Select existing regression file:"
                            }
                            TextField 
                            {
                                id: sampleInRefPopMatFileText
                                Layout.column: 1
                                Layout.fillWidth: true
                                placeholderText: qsTr("Sample Input Reference Population Mat Filename")
                                readOnly: true
                                Component.onCompleted: 
                                {
                                    sampleInRefPopMatFileLabelFileDialog.folder = rootPath+"/../share/octave/anthropoPerso/result/regression"
                                }
                            }
                            Button 
                            {
                                id: sampleInRefPopMatFileButton
                                Layout.column: 2
                                tooltip: qsTr("Select existing regression file")
                                iconSource: "qrc:///icon/document-open.png"
                                onClicked: sampleInRefPopMatFileLabelFileDialog.open()
                            }
                        }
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
                    GridLayout
                    {
                        rows: 7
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
                            }
                            ComboBox 
                            {
                                id: sampleTypeCombo
                                Layout.column: 1
                                currentIndex: -10
                                model: [ "MeanOnly", "SampledOutput", "MeanOnly,SampledOutput" ]
                                onCurrentIndexChanged:
                                {
                                    if( currentIndex == 0)
                                    {
                                        meanOnlyFileSelectRow.visible = true
                                        sampledOutputFileSelectRow.visible= false
                                        rectNbInputSamples.visible= false
                                    }
                                    if( currentIndex == 1)
                                    {
                                        meanOnlyFileSelectRow.visible = false
                                        sampledOutputFileSelectRow.visible= true
                                        rectNbInputSamples.visible =true
                                    }
                                    if( currentIndex == 2)
                                    {
                                        meanOnlyFileSelectRow.visible = true
                                        sampledOutputFileSelectRow.visible= true
                                        rectNbInputSamples.visible =true
                                    }
                                }
                            }
                        }
                        RowLayout
                        {   
                            id: meanOnlyFileSelectRow
                            visible: false
                            Layout.row: 1
                            Label 
                            {
                                id: meanOnlyFileLabel
                                Layout.column: 0
                                Layout.alignment: Qt.AlignRight
                                text: "MeanOnly file:"
                            }
                            TextField 
                            {
                                id: meanOnlyFileText
                                Layout.column: 1
                                Layout.fillWidth: true
                                placeholderText: qsTr("Set meanOnly file name")
                            }
                        }
                        RowLayout
                        {
                            id: sampledOutputFileSelectRow
                            visible: false
                            Layout.row: 2
                            Label 
                            {
                                id: sampledOutputFileLabel
                                Layout.column: 0
                                Layout.alignment: Qt.AlignRight
                                text: "SampledOutput file name:"
                            }
                            TextField 
                            {
                                id: sampledOutputFileText
                                Layout.column: 1
                                placeholderText: qsTr("Set sampledOutput file name")
                                Layout.fillWidth: true
                            }
                        }
                        RowLayout
                        {
                            id: rectNbInputSamples
                            visible: false
                            Layout.row: 3
                            Label
                            {
                                id: nbSamplesFixedValueLabel
                                text: "Number of samples :"
                                Layout.column: 0
                            }
                            Slider 
                            {   
                                id: nbSamplesFixedValueSlider
                                maximumValue: 1000
                                stepSize: 1.0
                                Layout.fillWidth: true
                                Layout.column: 1
                            }
                            TextInput 
                            {
                                id: nbSamplesFixedValueText
                                text: nbSamplesFixedValueSlider.value
                                Layout.column: 2
                                validator: IntValidator { bottom:0; top: 1000}  
                                onTextChanged: 
                                {
                                    if(nbSamplesFixedValueText.text =="")
                                       nbSamplesFixedValueSlider.value = 0
                                    else
                                        nbSamplesFixedValueSlider.value = nbSamplesFixedValueText.text
                                }             
                            }
                        }
                        RowLayout
                        {
                            Layout.row: 4
                            Label 
                            {
                                id: sampleInputTypeLabel
                                Layout.column: 0
                                text: "Sample input type :"
                            }
                            ComboBox
                            {
                                id: sampleInputTypeCombo
                                Layout.column: 1
                                Layout.fillWidth: true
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
                            Layout.row: 5
                            Label
                            {
                                id: sampleInputValueLabel
                                Layout.column: 0 
                                text: "Sample input value :"
                                visible: false
                            }
                            TextField 
                            {
                                id: sampleInputValueText
                                Layout.column: 1
                                placeholderText: qsTr("Sample input value")
                                readOnly: false
                                visible: false
                            }
                        }
                        RowLayout
                        {
                            Layout.row: 6
                        
                            RowLayout
                            {
                                Layout.row: 8
                                Label 
                                {
                                    id: sampleOutputLabel
                                    Layout.column: 0
                                    text: "Sample Output type :"
                                }
                                ComboBox
                                {
                                    id: sampleOutputCombo
                                    Layout.column: 1
                                    Layout.fillWidth: true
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
                    onClicked:
                    {
                        if(openExistingRegFile.checked == false && generateNewRegFile.checked === false)
                            context.logWarning("Please either select a regression file or generate a new one")
                        if(selectExistingRegFileTextfield.currentText === "" && generateNewRegFileTextfield.currentText === "")
                            context.logWarning("Please either define a regression file name or select an existing one")
                        else if(sampleTypeCombo.currentText == "")
                            context.logWarning("Please select a sample type.")
                        else if(sampleInputTypeCombo.currentText == "")
                            context.logWarning("Please select a sample input type.")
                        else if(generateNewRegFile.checked === true && selectedPredictorItemsArray.length == 0)
                            context.logWarning("You must select some predictors in order to generate regression file")
                        else if(generateNewRegFile.checked === true && selectedMoiItemsArray.length == 0)
                            context.logWarning("You must select some measure of interest in order to generate regression file")
                        else if(generateNewRegFile.checked === true  && nbBinsCombo.currentIndex == 0)
                            context.logWarning("Please define a population in order to generate a new regression file")
                        else if(generateNewRegFile.checked === true  && checkIfPopulationDefined()== false)
                            context.logWarning("Please define criterias for a population in order to generate a new regression file")
                        else if(checkIfPredictorsDefined()== false)
                            context.logWarning("Please define some values for the selected predictors")
                        else
                            sendInputDataToCpp() 
                    }
                }
            }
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
        id: selectRegressDirFileDialog
        title: qsTr("Set regression directory...")
        selectFolder: true
        onAccepted: 
        {
            regressDirText.text = selectRegressDirFileDialog.fileUrl
        }
    }      
    FileDialog 
    {
        id: selectRegressFileFiledialog
        title: qsTr("Select regression file")
        onAccepted: 
        {
            selectExistingRegFileTextfield.text = selectRegressFileFiledialog.fileUrl
        }
    } 
    FileDialog 
    {
        id: sampleInRefPopMatFileLabelFileDialog
        title: qsTr("Select regression file")
        onAccepted: 
        {
            sampleInRefPopMatFileText.text = sampleInRefPopMatFileLabelFileDialog.fileUrl
        }
    } 
    property variant userInputArray: [[]]

    //Return an array to c++ with all the input setled in the GUI by the user
    //With the proper format to be easy to port to octave script
    function sendInputDataToCpp() 
    {    
        //Reinitialize global variables
        var nbLines = 0;

        userInputArray = [];

        userInputArray[nbLines++] =  "Parameter,"+"CodeDir," +rootPath+ "/../share/octave/anthropoPerso/script"

        userInputArray[nbLines++] =  "Parameter,"+"DatabaseDir," +rootPath+ "/../share/octave/anthropoPerso/dataBase"
                
        if(regressDirText.text != "")
            userInputArray[nbLines++] = "Parameter,RegressionDir,"+regressDirText.text;

        if(sampleDirText.text != "")
            userInputArray[nbLines++] = "Parameter,SampleDir,"+ sampleDirText.text;

        if(anthroDataCombo.currentIndex != 0)
            userInputArray[nbLines++] = "RegressionInformation,AnthropometricDataset,"+anthroDataCombo.currentText+",,,,,,,,,"

        //Get list of selected predictors
        selectedPredictorItemsArray = predictorList.getSelectedItems()
        selectedPredictorItemsList = myAnthropometryModule.getSelectedDataBaseMemberInAList(selectedPredictorItemsArray)

        //Get list of selected measures of interest
        selectedMoiItemsArray = measureOfInterestTree.getSelectedItems()
        selectedMoiItemsList = myAnthropometryModule.getSelectedDataBaseMemberInAList(selectedMoiItemsArray)

        if(selectedPredictorItemsList.length !== 0)
        {
            for(var i=0; i<selectedPredictorItemsList.length; ++i)
            {
                userInputArray[nbLines++] = "RegressionInformation,Predictor,"+selectedPredictorItemsList[i]+",,,,,,,,,"
            }
        }
        
        //Get list of selected measure of interest
        if(selectedMoiItemsList.length !== 0)
        {
            for(var i=0; i<selectedMoiItemsList.length; ++i)
            {
                userInputArray[nbLines++] = "RegressionInformation,MeasurementOfInterest,"+selectedMoiItemsList[i]+",,,,,,,,,"
            }
        } 

        if(generateNewRegFileTextfield.text != "" && generateNewRegFile.checked == true)
            userInputArray[nbLines++] = "RegressionInformation,RegressionMatFilename,"+generateNewRegFileTextfield.text+".mat,,,,,,,,,"
        else if(selectExistingRegFileTextfield.text != "" && openExistingRegFile.checked == true)
            userInputArray[nbLines++] = "RegressionInformation,RegressionMatFilename,"+basename(selectExistingRegFileTextfield.text)+",,,,,,,,,"

        
        if(nbBinsCombo.currentIndex !== -10 && nbBinsCombo.currentIndex !== 0)
            userInputArray[nbLines++] = "RegressionInformation,PopulationDescriptor,NumberOfBins,"+nbBinsCombo.currentText+",,,,,,"
        
        //Dealing with the criterias in one line
        for(var i=0; i<rectNbBinsRepeat.count; ++i)
        {
            var nbCriterias =0;
            var subString = ""

            if(rectNbBinsRepeat.itemAt(i).children[3].currentIndex !== 0)
            {
                subString += ",criteria,GENDER,value,"+rectNbBinsRepeat.itemAt(i).children[3].currentIndex
                nbCriterias++
            }

            if(rectNbBinsRepeat.itemAt(i).children[5].currentIndex !== 0 && anthroDataCombo.currentText === "ANSUR" )
            {
                if(rectNbBinsRepeat.itemAt(i).children[5].currentText === "Hispanic")
                    subString += ",criteria,RACE_OF_SUBJECT-ANSUR88,value,3"

                else if(rectNbBinsRepeat.itemAt(i).children[5].currentText === "Black")
                    subString += ",criteria,RACE_OF_SUBJECT-ANSUR88,value,2"
                
                else if(rectNbBinsRepeat.itemAt(i).children[5].currentText === "White")
                    subString += ",criteria,RACE_OF_SUBJECT-ANSUR88,value,1"

                else if(rectNbBinsRepeat.itemAt(i).children[5].currentText === "Asian")
                    subString += ",criteria,RACE_OF_SUBJECT-ANSUR88,value,4"
                    
                nbCriterias++
            }
            //Add age criterias to substring
            if(rectNbBinsRepeat.itemAt(i).children[7].currentIndex !== 0 && anthroDataCombo.currentText === "ANSUR")
            {
                subString += ",criteria,AGE-ANSUR88,value,"+'"'+rectNbBinsRepeat.itemAt(i).children[7].currentText+'"'
                nbCriterias++
            }
                userInputArray[nbLines++] = "RegressionInformation,PopulationDescriptor,Bin,"+(i+1)+",percentage,"+rectNbBinsRepeat.itemAt(i).children[1].text+",NCriteria,"+nbCriterias+""+subString+",,,"
        } 
            
        if(sampleTypeCombo.currentIndex !== -10)
        {
            if(sampleTypeCombo.currentIndex === 0 && meanOnlyFileText.text!="")
            {
                 userInputArray[nbLines++] = "SampleInformation,SampleOutputType,"+sampleTypeCombo.currentText+",,,,,,,,,"
                 userInputArray[nbLines++] = "SampleInformation,SampleMeanOnlyXMLFilename,"+meanOnlyFileText.text+".xml,,,,,,,,,"
                 if(sampleInputTypeCombo.currentIndex === 1 && nbSamplesSampledValueSlider.value !== 0)
                 {
                    userInputArray[nbLines++] = "SampleInformation,NbInputSamples,"+nbSamplesSampledValueText.text+",,,,,,,,,"
                 }
            }
            if(sampleTypeCombo.currentIndex === 1 && sampledOutputFileText.text!="")
            {           
                userInputArray[nbLines++] = "SampleInformation,SampleOutputType,"+sampleTypeCombo.currentText+",,,,,,,,,"                                                        
                userInputArray[nbLines++] = "SampleInformation,SampleSampledOutputXMLFilename,"+sampledOutputFileText.text+".xml,,,,,,,,,"
                userInputArray[nbLines++] = "SampleInformation,NbOutputSamples,"+nbSamplesFixedValueSlider.value+",,,,,,,,,"
            }
            if(sampleTypeCombo.currentIndex === 2 && meanOnlyFileText.text!=="" &&  sampledOutputFileText.text!=="")
            {                                 
                userInputArray[nbLines++] = "SampleInformation,SampleOutputType,"+'"'+sampleTypeCombo.currentText+'"'+",,,,,,,,,"                                 
                userInputArray[nbLines++] = "SampleInformation,SampleMeanOnlyXMLFilename,"+meanOnlyFileText.text+".xml,,,,,,,,,"
                userInputArray[nbLines++] = "SampleInformation,SampleSampledOutputXMLFilename,"+sampledOutputFileText.text+".xml,,,,,,,,,"
                userInputArray[nbLines++] = "SampleInformation,NbOutputSamples,"+nbSamplesFixedValueSlider.value+",,,,,,,,,"
            }
        }
        
        if(sampleInputTypeCombo.currentIndex !== -10)
        {         
            //Fixed Predictors
            if(sampleInputTypeCombo.currentIndex === 0)
            {
                userInputArray[nbLines++] = "SampleInformation,SampleInputType,FixedPredictor,,,,,,,,,"
                    
                userInputArray[nbLines] ="SampleInformation,SampleInputValues,"
                for(var i=0; i<fixedRepeat.count; ++i)
                {
                    if(fixedRepeat.itemAt(i).children !== null)
                    {
                        userInputArray[nbLines] += fixedRepeat.itemAt(i).children[0].text+","+ fixedRepeat.itemAt(i).children[1].text+","
                    }
                }
                userInputArray[nbLines] +=",,,,,,,,,"
                nbLines++
                
                
            }
            //Sampled Predictors
            if(sampleInputTypeCombo.currentIndex === 1)
            {
                
                userInputArray[nbLines++] = "SampleInformation,SampleInputType,SampledPredictor,,,,,,,,,"

                if(sampleInputCombo.currentIndex !==-10)
                    userInputArray[nbLines++] = "SampleInformation,SampleInputPDFType,"+sampleInputCombo.currentText+",,,,,,,,,"

                if(sampleInRefPopMatFileText.text !=="")
                    userInputArray[nbLines++] = "SampleInformation,SampleInputReferencePopulationMatFilename,"+basename(sampleInRefPopMatFileText.text)+",,,,,,,,,"

                if(nbSamplesSampledValueSlider.value !== 0 && nbSamplesSampledValueText.text !== "")
                    userInputArray[nbLines++] = "SampleInformation,NbInputSamples,"+nbSamplesSampledValueText.text+",,,,,,,,,"
            }
        }
        if(sampleOutputCombo.currentIndex !==-10)
            userInputArray[nbLines++] = "SampleInformation,SampleOutputPDFType,"+sampleOutputCombo.currentText+",,,,,,,,," 

        //Send the full array to C++
        myAnthropometryModule.CreateTargets(userInputArray);


        
        //Clean the predictor and MOI array
        selectedMoiItemsArray.length = 0
        selectedPredictorItemsArray.length = 0
        selectedPredictorItemsList.length = 0
        selectedMoiItemsList.length = 0

        predictorList.selection.clear()
        measureOfInterestTree.selection.clear()
        
    }

    function basename(str)
    {
        return (str.slice(str.lastIndexOf("/")+1))
    }

    function showHideItemsFixedOrSampledPred(currentIndex)
    {
        selectedPredictorItemsArray = predictorList.getSelectedItems()
        selectedPredictorItemsList = myAnthropometryModule.getSelectedDataBaseMemberInAList(selectedPredictorItemsArray)

        selectedMoiItemsArray = measureOfInterestTree.getSelectedItems()
        selectedMoiItemsList = myAnthropometryModule.getSelectedDataBaseMemberInAList(selectedMoiItemsArray)

        if( currentIndex === 0) //fixedpred
        {
            fixedRepeat.model = selectedPredictorItemsList.length                      

            repeaterGroupBox.visible = true
            repeaterRectRow.visible = true

            sampledPredictorInputRect.visible= false
        }
        if( currentIndex === 1) //samplePred
        {
            repeaterGroupBox.visible = true
            sampledPredictorInputRect.visible= true

            repeaterRectRow.visible = false
        }
    }    

    function checkIfPopulationDefined()
    {
        for(var i=0; i<rectNbBinsRepeat.count; ++i)
        {
            if(rectNbBinsRepeat.itemAt(i).children[3].currentIndex == 0 && rectNbBinsRepeat.itemAt(i).children[5].currentIndex == 0 && rectNbBinsRepeat.itemAt(i).children[7].currentIndex == 0)
            {
                return false;
            }
        }
        return true
    }
    function checkIfPredictorsDefined()
    {
        for(var i=0; i<fixedRepeat.count; ++i)
        {
            if(fixedRepeat.itemAt(i).children !== null && fixedRepeat.itemAt(i).children[1].text == "")
            {
                return false
            }
        }
        return true
    }
}
