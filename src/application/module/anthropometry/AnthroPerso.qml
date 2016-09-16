import QtQuick 2.5
import QtQuick.Controls 1.2
import QtQuick.Layouts 1.2
import QtQuick.Dialogs 1.2

import piper.AnthropometryModule 1.0
import Piper 1.0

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
            rootPath = "file:///"+context.applicationDirPath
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
                            Layout.alignment: Qt.AlignRight
                            text: "Result Dir :"
                        }
                        TextField 
                        {
                            Layout.column: 1
                            id: resultDirText
                            anchors.top: root.botom
                            anchors.topMargin: 10
                            //Layout.fillWidth: true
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
                            Layout.alignment: Qt.AlignRight
                            text: "Sample Dir :"
                        }
                        TextField 
                        {
                            Layout.column: 1
                            id: sampleDirText
                            anchors.top: resultDirText.botom
                            anchors.topMargin: 10
                            //Layout.fillWidth: true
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
                title: "Criterias"
                anchors.top: paramBox.botom
                anchors.topMargin: 10
                GridLayout 
                {
                    rows: 1 
                    columns: 7
                    RowLayout 
                    { 
                        Layout.row: 0
                        Label 
                        {
                            id: genderLabel
                            Layout.column: 0
                            text: "Gender :"
                            anchors.topMargin: 10
                        }
                        ComboBox 
                        {
                            id: genderCombo
                            Layout.column: 1
                            anchors.topMargin: 10
                            currentIndex: -10
                            width: 200
                            model: [ "Male", "Female" ]
                        }
                        Label 
                        {
                            id: raceLabel 
                            Layout.column: 2
                            text: "Race :"
                            anchors.topMargin: 10
                        }
                        ComboBox 
                        {
                            id: raceCombo
                            Layout.column: 3
                            anchors.topMargin: 10
                            currentIndex: -10
                            width: 200
                            model: [ "Hispanic", "Black", "White", "Other" ]
                        }
                        Label 
                        {
                            id: ageLabel
                            Layout.column: 4
                            text: "Age range :"
                            anchors.topMargin: 10
                        }
                        ComboBox 
                        {
                            id: ageRangeCombo
                            Layout.column: 5
                            anchors.topMargin: 10
                            currentIndex: -10
                            width: 200
                            model: [ "[17,24]","[25,34]","[35,44]","[45,51]"]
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
                            currentIndex: -10
                            width: 200
                            model: [ "ANSUR" ]
                            onCurrentIndexChanged:
                            {
                                if(currentIndex ==0)
                                {
                                    predictorList.setDataList(myAnthropometryModule.getDataBaseMemberList(anthroDataCombo.currentIndex))
                                    measureOfInterestTree.setDataList(myAnthropometryModule.getDataBaseMemberList(anthroDataCombo.currentIndex))
                                }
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
                title: "Repeater"
                Layout.column: 1
                visible: false
                
                Rectangle 
                {
                    id: rectDefineDBMembers
                    width: 500; height: 25* selectedPredictorItemsArray.length;
                    Grid 
                    {
                        x:  selectedPredictorItemsArray.length; y: 5
                        rows: selectedPredictorItemsArray.length;  
                        columns: 1;
                        spacing: 10;

                        Repeater 
                        { 
                            id: fixedRepeat
                            model: selectedPredictorItemsList.length
                            visible: false
                            Rectangle
                            { 
                                width: 450; height: 25
                                Label
                                {
                                    id: labRepeat
                                    text: selectedPredictorItemsList[index]
                                    anchors.leftMargin: 10
                                    visible: true
                                }
                                TextField 
                                {
                                    id: txtfildRepeat
                                    anchors.left: labRepeat.right
                                    anchors.leftMargin: 10
                                    placeholderText: qsTr("Sample input value")
                                    readOnly: false
                                    visible: true
                                    inputMask : qsTr("999")
                                }
                            }
                        }
                    }
                }
            }
            Label
            {
                id: nbSamplesFixedValueLabel
                text: "Number of samples :"
                anchors.bottom: rectDefineDBMembers.botom
                anchors.bottomMargin: 10
                visible: false
            }
            Slider 
            {
                id: nbSamplesFixedValueSlider
                width: 50;
                maximumValue: 1000
                anchors.leftMargin: 10
                stepSize: 2.0
                anchors.left: nbSamplesFixedValueLabel.right
                value: 100
                visible: false
            }
            Label 
            {
                id: nbSamplesFixedValueText
                anchors.left: nbSamplesFixedValueSlider.right
                anchors.leftMargin: 10
                text: nbSamplesFixedValueSlider.value
                visible: false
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
                            //anchors.top: sampleInfoBox.botom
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
                            model: [ "MeanOnly", "SampledOutput", "MeanOnly & SampledOutput" ]
                            onCurrentIndexChanged:
                            {
                                //MeanOnly
                                if( currentIndex == 0)
                                {
                                    meanOnlyFileLabel.visible = true
                                    meanOnlyFileText.visible = true
                                    meanOnlyFileButton.visible= true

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
                            anchors.leftMargin: 10
                            anchors.left: meanOnlyFileLabel.right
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
                            anchors.leftMargin: 10
                            anchors.left: meanOnlyFileText.right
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
                            anchors.leftMargin: 10
                            anchors.left: sampledOutputFileText.right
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

                                if( currentIndex == 0) //fixedpred
                                {
                                   selectedPredictorItemsArray = predictorList.getSelectedItems()
                                   selectedPredictorItemsList = myAnthropometryModule.getSelectedDataBaseMemberInAList(selectedPredictorItemsArray)
                                                                    
                                   repeaterGroupBox.visible = true
                                   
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

                                    selectedMoiItemsArray = measureOfInterestTree.getSelectedItems()
                                    selectedMoiItemsList = myAnthropometryModule.getSelectedDataBaseMemberInAList(selectedMoiItemsArray)

                                    //myAnthropometryModule.generateCsvInputFileFromUserInput(selectedMoiItemsList);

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
                        Layout.row: 6
                        Label
                        {
                            id: nbSamplesSampledLabel 
                            Layout.column: 0 
                            //anchors.top: sampleInputTypeLabel.botom
                            //anchors.topMargin: 10
                            text: "Number of samples :"
                            visible: false
                        }
                        Slider 
                        {
                            id: nbSamplesSampledValueSlider  
                            Layout.column: 1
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
                        }
                    }
                    RowLayout
                    {
                        Layout.row: 7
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
                            //width: 200
                            model: [ "Normal" ]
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
            onAccepted: 
            {
                meanOnlyFileText.text = selectMeanOnlyFile.fileUrl
            }
        }  
       
        FileDialog 
        {
            id: selectSampledOutputFile
            title: qsTr("Select sampledOutput file...")
            onAccepted: 
            {
                sampledOutputFileText.text = selectSampledOutputFile.fileUrl
            }
        } 
        FileDialog 
        {
            id: selectRegressionMatFile
            title: qsTr("Select regression mat file...")
            onAccepted: 
            {
                regressionMatFileText.text = selectRegressionMatFile.fileUrl
            }
        }
        FileDialog 
        {
            id: selectSampleInRefPopMatFile
            title: qsTr("Select sample input reference population mat file...")
            onAccepted: 
            {
                sampleInRefPopMatFileText.text = selectSampleInRefPopMatFile.fileUrl
            }
        }

    }
    property variant userInputArray: [[]]

    //Return an array to c++ with all the input setled in the GUI by the user
    //With the proper format to be easy to port to octave script
    function sendInputDataToCpp() 
    {    
        var nbRanges = 0;
        //tells us how many criterias are defined by user
        var nbCriterias =0;
        //help us construct the criterias line
        var subString = ""


        //If the input are defined in the GUI, stock them in the array
        if(resultDirText.text != "")
        {
           // QUrl url(resultDirText.text);
            //QFile resultDir = new QFile(resultDirText.text)
            userInputArray[nbRanges] = "Parameter,CodeDir,"+resultDirText.text;
            nbRanges++
        }

        if(sampleDirText.text != "")
        {
            userInputArray[nbRanges] = "Parameter,RegressionDir,"+sampleDirText.text;
            nbRanges++
        }

        if(regressDirText.text != "")
        {
            userInputArray[nbRanges] = "Parameter,SampleDir,"+regressDirText.text;
            nbRanges++
        }

        if(anthroDataCombo.currentIndex != -10)
        {
            userInputArray[nbRanges] = "RegressionInformation,AnthropometricDataset,"+anthroDataCombo.currentText
            nbRanges++
        }

        if(regressionMatFileText.text != "")
        {
            userInputArray[nbRanges] = "RegressionInformation,RegressionMatFilename,"+regressionMatFileText.text
            nbRanges++
        }
        //Dealing with the criterias in one line
        if(genderCombo.currentIndex !=-10 || raceCombo.currentIndex != -10 || ageRangeCombo.currentIndex != -10 )
        {
            var subStrinng = ""
            userInputArray[nbRanges] = "RegressionInformation,PopulationDescriptor,NumberOfBins,1,,,,,,"
            nbRanges++
           
            if(genderCombo.currentIndex !=-10)
            {
                if(genderCombo.currentIndex == "0")
                {
                    subString += "Gender,1,"
                }
                else if(genderCombo.currentIndex == "1")
                {
                    subString = "Gender,2,"
                }
                nbCriterias++
            }

            if(raceCombo.currentIndex != -10)
            {
                if(raceCombo.currentIndex == 0)
                {
                    subString += "Race,H,"
                }  
                else if(raceCombo.currentIndex == 1)
                {
                    subString += "Race,B,"
                }
                else if(raceCombo.currentIndex == 2)
                {
                    subString += "Race,W,"
                }
                else if(raceCombo.currentIndex == 3)
                {
                    subString += "Race,O,"
                }
                nbCriterias++
            }

            if(ageRangeCombo.currentIndex != -10)
            {
                 subString += "Age,"+ageRangeCombo.currentText+","
                 nbCriterias++
            }
                
            userInputArray[nbRanges] = "RegressionInformation,PopulationDescriptor,Bin,1,percentage,100,NCriteria,"+nbCriterias+","+subString
            nbRanges++
        }
        
        if(sampleTypeCombo.currentIndex != -10)
        {
            
            if(sampleTypeCombo.currentIndex == 0)
            {
                userInputArray[nbRanges] = "SampleInformation,SampleOutputType,"+'"'+"MeanOnly"+'"'
                nbRanges++
                userInputArray[nbRanges] = "SampleInformation,SampleMeanOnlyXMLFilename,"+meanOnlyFileText.text
            }
            if(sampleTypeCombo.currentIndex == 1)
            {                                                                       
                userInputArray[nbRanges] = "SampleInformation,SampleOutputType,"+'"'+"SampledOutput"+'"'
                nbRanges++
                userInputArray[nbRanges] = "SampleInformation,SampleSampledOutputXMLFilename,"+sampledOutputFileText.text
            }
            if(sampleTypeCombo.currentIndex == 2)
            {                                                                  
                userInputArray[nbRanges] = "SampleInformation,SampleOutputType,"+'"'+"MeanOnly,SampledOutput"+'"'
                nbRanges++
                userInputArray[nbRanges] = "SampleInformation,SampleMeanOnlyXMLFilename,"+meanOnlyFileText.text
                nbRanges++
                userInputArray[nbRanges] = "SampleInformation,SampleSampledOutputXMLFilename,"+sampledOutputFileText.text
            }
            nbRanges++
        }
        
        if(sampleInputTypeCombo.currentIndex != -10)
        {         
            //Fixed Predictors
            if(sampleInputTypeCombo.currentIndex == 0)
            {
                userInputArray[nbRanges] = "SampleInformation,SampleInputType,FixedPredictor"
                nbRanges++

                for(var i=0; i<fixedRepeat.count; ++i)
                {
                    if(fixedRepeat.itemAt(i).children != null)
                    {
                        userInputArray[nbRanges] = "RegressionInformation,Predictor,"+fixedRepeat.itemAt(i).children[0].text+","
                        nbRanges++
                    }
                }


                userInputArray[nbRanges] ="SampleInformation,SampleInputValues,"
                for(var i=0; i<fixedRepeat.count; ++i)
                {
                    if(fixedRepeat.itemAt(i).children != null)
                    {
                        userInputArray[nbRanges] += fixedRepeat.itemAt(i).children[0].text+","+ fixedRepeat.itemAt(i).children[1].text+","
                    }
                }
                                
                if(sampleTypeCombo.currentIndex == 1)
                {
                    userInputArray[nbRanges] += "nbSamples,"+nbSamplesFixedValueText.text 
                }
                
                nbRanges++
            }
            //Sampled Predictors
            if(sampleInputTypeCombo.currentIndex == 1)
            {
                userInputArray[nbRanges] = "SampleInformation,SampleInputType,SampledPredictor"
                nbRanges++

                for(var i=0; i<selectedMoiItemsList.length; ++i)
                {
                    userInputArray[nbRanges] = "RegressionInformation,MeasurementOfInterest,"+selectedMoiItemsList[i]+","
                    nbRanges++
                }

                userInputArray[nbRanges] = "nbSamples,"+nbSamplesSampledValueSlider.value 
                nbRanges++

                if(sampleInputCombo.currentIndex !=-10)
                {       
                    userInputArray[nbRanges] = "SampleInformation,SampleInputPDFType,"+sampleInputCombo.currentText
                    nbRanges++
                }
                if(sampleInRefPopMatFileText.text !="")
                {
                    userInputArray[nbRanges] = "SampleInformation,SampleInputReferencePopulationMatFilename,"+sampleInRefPopMatFileText.text
                    nbRanges++
                }
            }
        }
        if(sampleOutputCombo.currentIndex !=-10)
        {
            userInputArray[nbRanges] = "SampleInformation,SampleOutputPDFType,"+sampleOutputCombo.currentText 
            nbRanges++
        }
        //Send the full array to C++
        myAnthropometryModule.generateCsvInputFileFromUserInput(userInputArray);

    }
}