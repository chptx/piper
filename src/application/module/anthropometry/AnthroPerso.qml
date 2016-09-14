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
    
    property var selectedItems: [] 
    property var selectedItemsList

    AnthropometryModule {
        id:myAnthropometryModule
    }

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
                        }
                        Button 
                        {
                            Layout.column: 2
                            tooltip: qsTr("Select model file")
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
                            //Layout.fillWidth: true
                            width: 600
                            placeholderText: qsTr("Select regression folder")
                            readOnly: true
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
                            //anchors.top: paramBox.top
                            anchors.topMargin: 10
                        }
                        ComboBox 
                        {
                            id: genderCombo
                            Layout.column: 1
                            // anchors.top: paramBox.top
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
                            //anchors.top: paramBox.top
                            anchors.topMargin: 10
                        }
                        ComboBox 
                        {
                            id: raceCombo
                            Layout.column: 3
                            // anchors.top: paramBox.top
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
                            //anchors.top: paramBox.top
                            anchors.topMargin: 10
                        }
                        ComboBox 
                        {
                            id: ageRangeCombo
                            Layout.column: 5
                            // anchors.top: paramBox.top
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
                id: zdzdzdz
                title: "REpeTEAR"
                Layout.column: 1
                anchors.top: root.top
                anchors.topMargin: 30
                anchors.left: sampleDirText.right
                anchors.leftMargin: 30
                //var liste: predictorList.getSelectedItems();
                visible: false
                
                Rectangle 
                {
                    id: rectDefineDBMembers
                    width: 500; height: 25* selectedItems.length+1;
                    Grid 
                    {
                        x:  selectedItems.length; y: 5
                        rows: selectedItems.length;  
                        columns: 1;
                        spacing: 10;

                        Repeater 
                        { 
                            id: fixedRepeat
                            model: selectedItemsList.length
                            Rectangle
                            { 
                                width: 450; height: 25
                                Label
                                {
                                    id: labRepeat
                                    text: selectedItemsList[index]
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
                id: nbSamplesLab
                text: "Number of samples :"
                anchors.bottom: rectDefineDBMembers.botom
                anchors.bottomMargin: 10
                visible: false
                }
                Slider 
                {
                    id: slideSampleOut
                    width: 50;
                    maximumValue: 1000
                    anchors.leftMargin: 10
                    stepSize: 2.0
                    anchors.left: nbSamplesLab.right
                    value: 100
                    visible: false
                }
                Label 
                {
                    id: sliderlabelOut
                    anchors.left: slideSampleOut.right
                    anchors.leftMargin: 10
                    text: slideSampleOut.value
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
                                if( currentIndex == 0)
                                {
                                    meanOnlyFileLabel.visible = true
                                    meanOnlyFileText.visible = true
                                    meanOnlyFileButton.visible= true

                                    //Hide sampledOutput label and text
                                    sampledOutputFileLabel.visible = false
                                    sampledOutputFileText.visible = false
                                    sampledOutputFileButton.visible = false

                                    nbSamplesFixedLabel.visible = false
                                    nbSamplesfixedValueSlider.visible = false
                                    nbSamplesFixedValueText.visible = false
                                    
                                    nbSamplesLab.visible= false
                                    slideSampleOut.visible= false
                                    sliderlabelOut.visible= false

                                    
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

                                    nbSamplesFixedLabel.visible = false
                                    nbSamplesfixedValueSlider.visible = false
                                    nbSamplesFixedValueText.visible = false
                                
                                    nbSamplesLab.visible= false
                                    slideSampleOut.visible= false
                                    sliderlabelOut.visible= false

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
                            model: [ "Fixed predictor", "Sample Predictor" ]
                            onCurrentIndexChanged:
                            {

                                if( currentIndex == 0) //fixedpred
                                {
                                   selectedItems = predictorList.getSelectedItems()
                                   selectedItemsList = myAnthropometryModule.getSelectedDataBaseMemberInAList(selectedItems)
                                   zdzdzdz.visible = true

                                    nbSamplesLabel.visible = false
                                    nbSamplesValueSlider.visible = false
                                    nbSamplesValueText.visible = false

                                    sampleInputLabel.visible = false
                                    sampleInputCombo.visible = false

                                    sampleInRefPopMatFileLabel.visible = false
                                    sampleInRefPopMatFileText.visible = false
                                    sampleInRefPopMatFileButton.visible = false

                                    if(sampleTypeCombo.currentIndex == 1) //SampledOutput
                                    {
                                        nbSamplesLab.visible= true
                                        slideSampleOut.visible= true
                                        sliderlabelOut.visible= true
                                    }
                                }
                                if( currentIndex == 1) //samplePred
                                {
                                    zdzdzdz.visible = false

                                    nbSamplesLabel.visible = true
                                    nbSamplesValueSlider.visible = true
                                    nbSamplesValueText.visible = true

                                    sampleInputLabel.visible = true
                                    sampleInputCombo.visible = true

                                    sampleInRefPopMatFileLabel.visible = true
                                    sampleInRefPopMatFileText.visible = true
                                    sampleInRefPopMatFileButton.visible = true

                                    nbSamplesFixedLabel.visible = false
                                    nbSamplesfixedValueSlider.visible = false
                                    nbSamplesFixedValueText.visible = false

                                    nbSamplesLab.visible= false
                                    slideSampleOut.visible= false
                                    sliderlabelOut.visible= false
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
                        Label
                        {
                            id: nbSamplesLabel
                            Layout.column: 0 
                            anchors.top: sampleInputTypeLabel.botom
                            anchors.topMargin: 10
                            text: "Number of samples :"
                            visible: false
                        }
                        Slider 
                        {
                            id: nbSamplesValueSlider
                            Layout.column: 1
                            maximumValue: 1000
                            stepSize: 2.0
                            visible: false
                            value: 100
                            updateValueWhileDragging : true
                        }
                        Label 
                        {
                            id: nbSamplesValueText
                            Layout.column: 2
                            anchors.top: sampleInputTypeLabel.botom
                            anchors.topMargin: 10
                            visible: false
                            text: nbSamplesValueSlider.value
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

                        Label
                        {
                            id: nbSamplesFixedLabel 
                            Layout.column: 0 
                            anchors.top: sampleInputTypeLabel.botom
                            anchors.topMargin: 10
                            text: "Number of samples :"
                            visible: false
                        }

                        Slider 
                        {
                            id: nbSamplesfixedValueSlider 
                            Layout.column: 1
                            maximumValue: 1000
                            stepSize: 2.0
                            visible: false
                            value: 100
                            updateValueWhileDragging : true
                        }
                        
                        Label 
                        {
                            id: nbSamplesFixedValueText
                            Layout.column: 2
                            anchors.top: sampleInputTypeLabel.botom
                            anchors.topMargin: 10
                            visible: false
                            text: nbSamplesfixedValueSlider.value
                        }
                    }
                    RowLayout
                    {
                        Layout.row: 6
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
                        Layout.row: 7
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
            Button{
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
        //nameFilters: ["m (*.m)"]
        selectFolder: true
        onAccepted: 
        {
            resultDirText.text = selectResultDir.fileUrl
        }
    }

    FileDialog 
    {
        id: selectSampleDir
        title: qsTr("Set result directory...")
        //nameFilters: ["m (*.m)"]
        selectFolder: true
        onAccepted: 
        {
            sampleDirText.text = selectSampleDir.fileUrl
        }
    }

    FileDialog 
    {
        id: selectRegressDir
        title: qsTr("Set regression directory file...")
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
    function sendInputDataToCpp() 
    {    
        var nbRanges = 0;

        
            

        
        //Count how many ranges determined by the user and send the data to c++
        if(resultDirText.text != "")
        {
            userInputArray[nbRanges] = resultDirText.text;
            nbRanges++
        }
         
        if(sampleDirText.text != "")
        {
            userInputArray[nbRanges] = sampleDirText.text;
            nbRanges++
        }

        if(regressDirText.text != "")
        {
            userInputArray[nbRanges] = regressDirText.text;
            nbRanges++
        }

        if(genderCombo.currentIndex !=-1 )
        {            
            if(genderCombo.currentIndex == "0")
                userInputArray[nbRanges] = "M"
            if(genderCombo.currentIndex == "1")
                userInputArray[nbRanges] = "F"
            
            nbRanges++
        }

        if(raceCombo.currentIndex != -10)
        {
            if(raceCombo.currentIndex == 0)
                userInputArray[nbRanges] = "H"
            if(raceCombo.currentIndex == 1)
                userInputArray[nbRanges] = "B"
            if(raceCombo.currentIndex == 2)
                userInputArray[nbRanges] = "W"
            if(raceCombo.currentIndex == 3)
                userInputArray[nbRanges] = "O"
            nbRanges++
        }
        if(ageRangeCombo.currentIndex != -10)
        {
            userInputArray[nbRanges] = ageRangeCombo.currentText
            nbRanges++
        }

        if(anthroDataCombo.currentIndex != -10)
        {
            userInputArray[nbRanges] = anthroDataCombo.currentText
            nbRanges++
        }

        if(regressionMatFileText.text != "")
        {
            userInputArray[nbRanges] = regressionMatFileText.text
            nbRanges++
        }
        
        if(sampleTypeCombo.currentIndex != -10)
        {
            if(sampleTypeCombo.currentIndex == 0)
                userInputArray[nbRanges] = meanOnlyFileText.text
            if(sampleTypeCombo.currentIndex == 1)
                userInputArray[nbRanges] = sampledOutputFileText.text
            if(sampleTypeCombo.currentIndex == 2)
                userInputArray[nbRanges] = [meanOnlyFileText.text, sampledOutputFileText.text]
            nbRanges++
        }
        //userInputArray[nbRanges] = sampleInputTypeCombo.currentIndex
        //    nbRanges++
        
if(sampleInputTypeCombo.currentIndex != -10)
        {         
            if(sampleInputTypeCombo.currentIndex == 0)
            {
                for(var i=0; i<fixedRepeat.count; ++i)
                {
                    if(fixedRepeat.itemAt(i).children != null)
                    {
                        userInputArray[nbRanges] = fixedRepeat.itemAt(i).children[0].text //res.x//nbRanges//fixedRepeat.itemAt(0).txtfildRepeat.text//fixedRepeat.itemAt(i).//fixedRepeat.itemAt(i).labRepeat.text//, fixedRepeat.itemAt(i).txtfildRepeat.text] 
                                                nbRanges++
                        userInputArray[nbRanges] = fixedRepeat.itemAt(i).children[1].text
                                                nbRanges++
                    }
                        
                    

                }
                
                if(sampleTypeCombo.currentIndex == 1)
                {
                        userInputArray[nbRanges] = ["nbSamples Fixed:" ,nbSamplesFixedValueText.text] 
                        nbRanges++
                }
            }
            if(sampleInputTypeCombo.currentIndex == 1)
            {
                userInputArray[nbRanges] = ["nbSamples Sampled:" ,sliderlabelOut.text] 
                nbRanges++
                userInputArray[nbRanges] = sampleInputCombo.currentText
                nbRanges++
                userInputArray[nbRanges] = sampleInRefPopMatFileText.text
                nbRanges++
            }
        
        if(sampleOutputCombo.currentIndex !=-10)
        {
            userInputArray[nbRanges] = sampleOutputCombo.currentText 
            nbRanges++
        }
        
        myAnthropometryModule.generateCsvInputFileFromUserInput(userInputArray);

       //ctfParamsArray[nbRanges] = [nbRanges, range3colorA.currentText, range3colorB.currentText, range3Lbx.value, range3Ubx.value];
    }
}
}