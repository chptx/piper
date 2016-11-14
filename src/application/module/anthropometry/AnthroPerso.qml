import QtQuick 2.5

import QtQuick.Dialogs 1.2
import QtQuick.Controls 1.4
import QtQuick.Layouts 1.2

import QtQml.Models 2.2

import VtkQuick 1.0
import Piper 1.0

import piper.AnthropometryModule 1.0

ModuleToolWindow
{
    title: "Adult Scaling"
    id: root
    //anchors.fill : parent
    property url rootPath: ""
    property url regressionDirPath: ""
    property url sampleDirPath: ""

    //Selected items in predictor list
    property var selectedPredictorItemsArray: []
    property var selectedPredictorItemsList: []

    property AnthropometryModule _myAnthropometryModule

    Component.onCompleted:
    {
        rootPath = context.applicationDirPath
       
        sampleDirPath =  "file:/"+_myAnthropometryModule.getAbsoluteSamplePath()
        regressionDirPath = "file:/"+_myAnthropometryModule.getAbsoluteRegressionPath()
        _myAnthropometryModule.checkIfResultFolderExists(context.applicationDirPath+"/../share/octave/anthropoPerso/result")
        //predictorList.alterRowColor = false

        adjustWindowSizeToContent(500, 500)

    }
    ScrollView 
    {
        height: root.height
        width: root.width
        contentItem: root
    
        GridLayout 
        {
            id: firstGrid
            rows: 5
            columns: 2

            ColumnLayout
            {
                id: columnOne
                Layout.column: 0 
                RowLayout 
                { 
                    Layout.row: 0
                    CheckBox 
                    {
                        id: showDirectories
                        text: qsTr("Show directories")
                        checked: false
                    }
                }
                RowLayout
                {
                    Layout.row: 1
                    id: directoriesParamsRow
                    visible: showDirectories.checked
                    GroupBox
                    {   
                        Layout.column: 0
                        title: "Directories"   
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
                                    text: sampleDirPath

                                    onTextChanged:
                                    {
                                        updateEnabledCreateTargetsButton() 
                                    }
                                }
                                Button 
                                {
                                    Layout.column: 2
                                    tooltip: qsTr("Select sample folder")
                                    iconSource: "qrc:///icon/document-open.png"
                                    onClicked:
                                    {
                                        _myAnthropometryModule.checkIfResultFolderExists(context.applicationDirPath+"/../share/octave/anthropoPerso/result")
                                        folder: sampleDirPath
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
                                    text: regressionDirPath
                                    
                                    onTextChanged:
                                    {
                                        updateEnabledCreateTargetsButton() 
                                    }
                                }
                                Button 
                                {
                                    Layout.column: 2
                                    tooltip: qsTr("Select database folder")
                                    iconSource: "qrc:///icon/document-open.png"
                                    onClicked:
                                    {
                                        selectRegressDirFileDialog.open()
                                    }
                                    Component.onCompleted:
                                    {
                                        _myAnthropometryModule.checkIfResultFolderExists(context.applicationDirPath+"/../share/octave/anthropoPerso/result")
                                        folder: regressionDirPath
                                    }
                                }                           
                            }
                        }
                    }
                }
                RowLayout
                {
                    Layout.row: 2
                    id: choseBetweenSelectOrGenerateRegFileRow
                    GridLayout 
                    {
                        id: step2Grid
                        rows: 7
                        columns: 2
                        ExclusiveGroup { id: tabPositionGroup }

                        RowLayout
                        {
                            Layout.row: 0
                        
                            Label
                            {
                                id: doUWana
                                text: "Do you want to :" 
                                font.bold: true
                                Layout.column: 0 
                            }
                        }
                        RowLayout
                        {
                            id: generateButtonRow
                            Layout.row: 1
                            RadioButton 
                            {
                                id: generateNewRegFile
                                text: "Generate a new regression file"
                                exclusiveGroup: tabPositionGroup
                                //Layout.column: 1
                                anchors.left: generateButtonRow.left
                                anchors.leftMargin: 25
                                onClicked:
                                {
                                    updateEnabledCreateTargetsButton() 
                                    generateNewRegFileRow.visible= true
                                    selectExistingRegFileRow.visible= false
                                    regressionInformationRow.visible= true
                                    //populationDescriptorRow.visible= true
                                    generateNewRegFileButtonRow.visible= true

                                    sampleInformationRow.visible= false

                                    repeaterGroupBox.visible = false
                                    // repeaterRectRow.visible = true

                                }
                            }
                        }
                        RowLayout
                        {
                            Layout.row: 2
                            Label
                            {
                                text: "Or :" 
                                font.bold: true
                                Layout.column: 0 
                            }

                        }
                        RowLayout
                        {
                            id: selectButtonRow
                            Layout.row: 3
                            RadioButton 
                            {
                                id: openExistingRegFile
                                text: "Load existing regression file"
                                exclusiveGroup: tabPositionGroup
                                anchors.left: selectButtonRow.left
                                anchors.leftMargin: 25
                                onClicked:
                                {
                                    updateEnabledCreateTargetsButton() 
                                    nbBinsCombo.currentIndex= 0
                                    anthroDataCombo.currentIndex= 0
                                    regressionInformationRow.visible= false
                                    generateNewRegFileRow.visible= false
                                    selectExistingRegFileRow.visible= true
                                    generateNewRegFileButtonRow.visible= false
                                    sampleInformationRow.visible= true
                                

                                    selectedPredictorItemsArray =[]
                                    selectedPredictorItemsList = []
                                    predictorList.itemSelected = []

                                    //repeaterGroupBox.visible = false

                                }
                            }
                        }
                        RowLayout
                        {
                            id: generateNewRegFileRow 
                            Layout.row: 4
                            visible: false
                            Label 
                            {
                                Layout.column: 0
                                Layout.alignment: Qt.AlignRight
                                text: "Regression file name (.mat):"
                            }
                            TextField 
                            {
                                id: generateNewRegFileTextfield
                                Layout.column: 1
                                //Layout.fillWidth: true
                                placeholderText: qsTr("Set regression mat filename")
                                onTextChanged:
                                {
                                    updateEnabledCreateTargetsButton() 
                                }
                            }
                        }
                        RowLayout
                        {   
                            id: selectExistingRegFileRow 
                            Layout.row: 5
                            visible: false
                            Label 
                            {
                                Layout.column: 0
                                Layout.alignment: Qt.AlignRight
                                text: "Select existing regression file:"
                            }
                            TextField 
                            {
                                id: selectExistingRegFileTextfield
                                Layout.column: 1
                                //Layout.fillWidth: true
                                placeholderText: qsTr("Select existing regression file")
                                readOnly: true
                                onTextChanged:
                                {
                                    updateEnabledCreateTargetsButton() 
                                }
                            }
                            Button 
                            {
                                Layout.column: 2
                                tooltip: qsTr("Select existing regression file")
                                iconSource: "qrc:///icon/document-open.png"

                                onClicked:
                                {
                                    //selectRegressFileFiledialog.folder = regressionDirPath
                                    selectRegressFileFiledialog.folder = regressionDirPath
                                    selectRegressFileFiledialog.open()
                                } 
                            }
                        }
                    }
                }
                RowLayout
                {
                    Layout.row: 3
                    id: regressionInformationRow
                    anchors.top: choseBetweenSelectOrGenerateRegFileRow.bottom
                    anchors.topMargin: 10
                    visible: false

                    GroupBox
                    {
                        title: "Regression Information"
                        GridLayout 
                        {
                            rows: 2
                            columns: 2
                            RowLayout
                            {
                                Layout.row: 0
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
                                    model: [" ", "ANSUR", "SNYDER"]
                                    onCurrentIndexChanged:
                                    {
                                        updateEnabledCreateTargetsButton() 
                                        if(currentIndex === 0)
                                        {
                                            predictorBox.visible= false;
                                        }
                                        if(openExistingRegFile.checked == true)
                                        {
                                            currentIndex = 0
                                        }
                                        else if(currentText ==="ANSUR")
                                        {
                                            predictorList.treeView.setDataList(_myAnthropometryModule.getDataBaseMemberList(anthroDataCombo.currentText))
                                            predictorBox.visible= true;
                                            if(nbBinsCombo.currentIndex !==0)
                                            {
                                                repeatBinsGrid.visible = true
                                                repeatBinsGridSNYDER.visible = false
                                            }
                                         
                                        }
                                        else if(currentText ==="SNYDER")
                                        {
                                            predictorList.setDataList(myAnthropometryModule.getDataBaseMemberList(anthroDataCombo.currentText))
                                            predictorBox.visible= true;
                                             if(nbBinsCombo.currentIndex !==0)
                                            {
                                                repeatBinsGrid.visible = false
                                                repeatBinsGridSNYDER.visible = true
                                            }
                                        }
                                        else
                                        {
                                            predictorBox.visible= false;
                                            selectedPredictorItemsArray =[]
                                            selectedPredictorItemsList = []
                                            predictorList.itemSelected = []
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
                                    visible: false

                                    //AnthropometryTreeBrowser
                                    EntityTreeBrowser
                                    {
                                        id: predictorList
                                        selectMode: SelectionMode.MultiSelection
                                        treeView.alternatingRowColors: false
                                        treeView.onClicked:
                                        {                                        
                                            updateEnabledCreateTargetsButton() 
                                        }
                                    }
                                }
                            }
                        }
                    }
                    GroupBox
                    {
                        id: criteriaBox
                        title: "Population descriptor"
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
                                updateEnabledCreateTargetsButton() 
                                if(openExistingRegFile.checked== true)
                                    currentIndex = 0
                                if(anthroDataCombo.currentIndex === 1 && anthroDataCombo.currentText === "ANSUR")
                                {
                                    repeatBinsGrid.visible = true;
                                    repeatBinsGridSNYDER.visible = false;
                                }
                                else if(anthroDataCombo.currentIndex === 2 && anthroDataCombo.currentText === "SNYDER")
                                {
                                    repeatBinsGrid.visible = false;
                                    repeatBinsGridSNYDER.visible = true;
                                }
                            }
                            onActivated: 
                            {
                                    if(openExistingRegFile.checked == true)
                                    context.logWarning("This option is disabled when loading existing regression file")
                            }
                        }
                        Grid
                        {
                            id: repeatBinsGrid
                            rows: 1  
                            columns: 3
                            anchors.top: nbBinsCombo.bottom
                            anchors.topMargin: 10   
                            visible: false
                            Repeater
                            {
                                id: rectNbBinsRepeatANSUR
                                model: nbBinsCombo.currentText
                                visible: false

                                Rectangle
                                {
                                    id: popCriteriasParams
                                    width: 185
                                    height: 120
                                    Label
                                    {
                                        id: popPorcentageLabel
                                        anchors.top: popCriteriasParams.top
                                        anchors.topMargin: 14
                                        anchors.left: popCriteriasParams.left
                                        anchors.leftMargin: 5
                                        text: "% of population :"
                                    }
                                    TextField 
                                    {
                                        id: popPorcentageTxt
                                        anchors.top: popCriteriasParams.top
                                        anchors.topMargin: 8
                                        anchors.left: popPorcentageLabel.right
                                        anchors.leftMargin: 5
                                        placeholderText: qsTr("% of population")
                                        readOnly: false
                                        width: 75
                                        Component.onCompleted:
                                        {
                                            if(nbBinsCombo.currentText === "1")
                                                text= "100"
                                            if(nbBinsCombo.currentText === "2")
                                                text= "50"
                                            if(nbBinsCombo.currentText === "3")
                                                text= "33.3333"
                                        }
                                        onTextChanged:
                                        {
                                             updateEnabledCreateTargetsButton() 
                                        }
                                    }
                                    Label
                                    {
                                        id: genderLabel
                                        anchors.top: popPorcentageLabel.bottom
                                        anchors.topMargin: 14
                                        anchors.left: popCriteriasParams.left
                                        anchors.leftMargin: 5
                                        text: "Gender :"

                                    }
                                    ComboBox 
                                    {
                                        id: genderCombo
                                        anchors.top: popPorcentageTxt.bottom
                                        anchors.topMargin: 8
                                        anchors.left: popPorcentageLabel.right
                                        anchors.leftMargin: 5
                                        model: [ " ", "Male", "Female" ]
                                        width: 75
                                        onCurrentIndexChanged:
                                        {
                                            updateEnabledCreateTargetsButton() 
                                        }
                                    }
                                    Label 
                                    {
                                        id: raceLabel 
                                        anchors.top: genderLabel.bottom
                                        anchors.topMargin: 14
                                        anchors.left: popCriteriasParams.left
                                        anchors.leftMargin: 5
                                        text: "Ethnicity :"
                                    }
                                    ComboBox 
                                    {
                                        id: raceCombo
                                        anchors.top: genderCombo.bottom
                                        anchors.topMargin: 8
                                        anchors.left: popPorcentageLabel.right
                                        anchors.leftMargin: 5
                                        model: [ " ", "Hispanic", "Black", "White" , "Asian" ]
                                        width: 75
                                        onCurrentIndexChanged:
                                        {
                                            updateEnabledCreateTargetsButton() 
                                        }
                                    }

                                    Label 
                                    {
                                        id: ageLabel
                                        anchors.top: raceLabel.bottom
                                        anchors.topMargin: 14
                                        anchors.left: popCriteriasParams.left
                                        anchors.leftMargin: 5
                                        text: "Age range :"

                                    }
                                    ComboBox 
                                    {
                                        id: ageRangeCombo
                                        anchors.top: raceCombo.bottom
                                        anchors.topMargin: 8
                                        anchors.left: popPorcentageLabel.right
                                        anchors.leftMargin: 5
                                        model: [" ", "[17,24]","[25,34]","[35,44]","[45,51]"]
                                        width: 75
                                        onCurrentIndexChanged:
                                        {
                                            updateEnabledCreateTargetsButton() 
                                        }
                                    }

                                    /* Not implemented in the scripts yet
                                    Label 
                                    {
                                        id: bmiLabel
                                        anchors.top: ageLabel.bottom
                                        anchors.topMargin: 15
                                        anchors.left: popCriteriasParams.left
                                        anchors.leftMargin: 10
                                        text: "BMI range: From"
                                    }
                                    SpinBox 
                                    {
                                        id: bmiSpinboxMin
                                        anchors.top: ageRangeCombo.bottom
                                        anchors.topMargin: 10
                                        anchors.left: bmiLabel.right
                                        anchors.leftMargin: 10
                                        minimumValue: 16
                                        maximumValue: 39
                                        stepSize: 0.5
                                    }
                                    Label 
                                    {
                                        id: bmiLabel2
                                        anchors.top: ageLabel.bottom
                                        anchors.topMargin: 15
                                        anchors.left: bmiSpinboxMin.right
                                        anchors.leftMargin: 10
                                        text: " to :"
                                    }
                                    SpinBox 
                                    {
                                        id: bmiSpinboxMax
                                        anchors.top: ageRangeCombo.bottom
                                        anchors.topMargin: 10
                                        anchors.left: bmiLabel2.right
                                        anchors.leftMargin: 10
                                        minimumValue: 17
                                        maximumValue: 40
                                        value: 40
                                        stepSize: 0.5
                                    }
                                        */
                                }
                            }
                        }
                        Grid
                        {
                            id: repeatBinsGridSNYDER
                            rows: 1  
                            columns: 3
                            anchors.top: nbBinsCombo.bottom
                            anchors.topMargin: 10   
                            visible: false
                            Repeater
                            {
                                id: rectNbBinsRepeatSNYDER
                                model: nbBinsCombo.currentText
                                visible: false

                                Rectangle
                                {
                                    id: popCriteriasParams
                                    width: 185
                                    height: 120
                                    Label
                                    {
                                        id: popPorcentageLabelSNYDER
                                        anchors.top: popCriteriasParams.top
                                        anchors.topMargin: 14
                                        anchors.left: popCriteriasParams.left
                                        anchors.leftMargin: 5
                                        text: "% of population :"
                                    }
                                    TextField 
                                    {
                                        id: popPorcentageTxtSNYDER
                                        anchors.top: popCriteriasParams.top
                                        anchors.topMargin: 8
                                        anchors.left: popPorcentageLabelSNYDER.right
                                        anchors.leftMargin: 5
                                        placeholderText: qsTr("% of population")
                                        readOnly: false
                                        width: 75
                                        Component.onCompleted:
                                        {
                                            if(nbBinsCombo.currentText === "1")
                                                text= "100"
                                            if(nbBinsCombo.currentText === "2")
                                                text= "50"
                                            if(nbBinsCombo.currentText === "3")
                                                text= "33.3333"
                                        }
                                    }
                                    Label
                                    {
                                        id: genderLabelSNYDER
                                        anchors.top: popPorcentageLabelSNYDER.bottom
                                        anchors.topMargin: 14
                                        anchors.left: popCriteriasParams.left
                                        anchors.leftMargin: 5
                                        text: "Gender :"

                                    }
                                    ComboBox 
                                    {
                                        id: genderComboSNYDER
                                        anchors.top: popPorcentageTxtSNYDER.bottom
                                        anchors.topMargin: 8
                                        anchors.left: popPorcentageLabelSNYDER.right
                                        anchors.leftMargin: 5
                                        model: [ " ", "Male", "Female" ]
                                        width: 75
                                    }
                                    Label 
                                    {
                                        id: raceLabelSNYDER
                                        anchors.top: genderLabelSNYDER.bottom
                                        anchors.topMargin: 14
                                        anchors.left: popCriteriasParams.left
                                        anchors.leftMargin: 5
                                        text: "Ethnicity :"
                                    }
                                    ComboBox 
                                    {
                                        id: raceComboSNYDER
                                        anchors.top: genderComboSNYDER.bottom
                                        anchors.topMargin: 8
                                        anchors.left: popPorcentageLabelSNYDER.right
                                        anchors.leftMargin: 5
                                        model: [ " ", "White", "Black", "Oriental" , "American Indian", "Other" ]
                                        width: 75
                                    }
                                    Label 
                                    {
                                        id: ageLabelSNYDER
                                        anchors.top: raceLabelSNYDER.bottom
                                        anchors.topMargin: 14
                                        anchors.left: popCriteriasParams.left
                                        anchors.leftMargin: 5
                                        text: "Age range :"

                                    }
                                    ComboBox 
                                    {
                                        id: ageRangeComboSNYDER
                                        anchors.top: raceComboSNYDER.bottom
                                        anchors.topMargin: 8
                                        anchors.left: popPorcentageLabelSNYDER.right
                                        anchors.leftMargin: 5
                                        model: [" ", "[0,5]","[6,10]","[11,15]","[15,19]"]
                                        width: 75
                                    }

                                    /* Not implemented in the scripts yet
                                    Label 
                                    {
                                        id: bmiLabel
                                        anchors.top: ageLabel.bottom
                                        anchors.topMargin: 15
                                        anchors.left: popCriteriasParams.left
                                        anchors.leftMargin: 10
                                        text: "BMI range: From"
                                    }
                                    SpinBox 
                                    {
                                        id: bmiSpinboxMin
                                        anchors.top: ageRangeCombo.bottom
                                        anchors.topMargin: 10
                                        anchors.left: bmiLabel.right
                                        anchors.leftMargin: 10
                                        minimumValue: 16
                                        maximumValue: 39
                                        stepSize: 0.5
                                    }
                                    Label 
                                    {
                                        id: bmiLabel2
                                        anchors.top: ageLabel.bottom
                                        anchors.topMargin: 15
                                        anchors.left: bmiSpinboxMin.right
                                        anchors.leftMargin: 10
                                        text: " to :"
                                    }
                                    SpinBox 
                                    {
                                        id: bmiSpinboxMax
                                        anchors.top: ageRangeCombo.bottom
                                        anchors.topMargin: 10
                                        anchors.left: bmiLabel2.right
                                        anchors.leftMargin: 10
                                        minimumValue: 17
                                        maximumValue: 40
                                        value: 40
                                        stepSize: 0.5
                                    }
                                        */
                                }
                            }
                        }
                    }
                }
                RowLayout
                {
                    Layout.row: 4
                    id: generateNewRegFileButtonRow
                    anchors.top: regressionInformationRow.bottom
                    anchors.topMargin: 10
                    visible: false
                    Button
                    {     
                        id: regGenButton
                        Layout.column: 0
                        tooltip: qsTr("Generate")
                        enabled: false
                        text: "Generate Regression"
                        onClicked: 
                        {
                            
                            
                            sendInputDataToCpp()   
                        }
                    }
                    Label
                    {
                        text: " OR "
                        Layout.column: 1
                        font.bold: true
                    }
                    Button
                    {
                        id: defSampleInfoButton
                        text: "Define samples information"
                        Layout.column: 2
                        onClicked:
                        {
                            sampleInformationRow.visible= true
                            generateNewRegFileButtonRow.visible= false
                        }

                    }
                }
                RowLayout
                {
                    id: sampleInformationRow
                    Layout.row: 5
                    visible: false


                        anchors.top: generateNewRegFileButtonRow.bottom
                        anchors.topMargin: -20
                
                
                    GroupBox
                    {
                        id: sampleInfoBox
                        title: "Sample Information :"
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
                                }
                                ComboBox 
                                {
                                    id: sampleTypeCombo
                                    Layout.column: 1
                                    currentIndex: -10
                                    model: [ "MeanOnly", "SampledOutput", "MeanOnly,SampledOutput" ]
                                    onCurrentIndexChanged:
                                    {
                                        updateEnabledCreateTargetsButton() 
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
                                    text: "MeanOnly file name:"
                                }
                                TextField 
                                {
                                    id: meanOnlyFileText
                                    Layout.column: 1
                                    Layout.fillWidth: true
                                    placeholderText: qsTr("Set meanOnly file name")
                                    onTextChanged:
                                    {
                                        updateEnabledCreateTargetsButton() 
                                    }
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
                                    onTextChanged:
                                    {
                                        updateEnabledCreateTargetsButton() 
                                    }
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
                                        updateEnabledCreateTargetsButton() 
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
                                        updateEnabledCreateTargetsButton() 
                                        showHideItemsFixedOrSampledPred(currentIndex)
                                    }
                                }
                            }
                            RowLayout
                            {
                                Layout.row: 5
                                GridLayout
                                {
                                    id: sampledPredictorInputRect
                                    rows: 2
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
                                            onCurrentIndexChanged:
                                            {
                                                updateEnabledCreateTargetsButton() 
                                            }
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
                                                updateEnabledCreateTargetsButton() 
                                                if(nbSamplesSampledValueText.text =="")
                                                    nbSamplesSampledValueSlider.value = 0
                                                else
                                                    nbSamplesSampledValueSlider.value = nbSamplesSampledValueText.text
                                            }
                                        }
                                    }
                                }
                            }
                            RowLayout
                            {
                                Layout.row: 6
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
                                    onTextChanged: 
                                    {   
                                        updateEnabledCreateTargetsButton() 
                                    }
                                }
                            }
                            RowLayout
                            {
                                Layout.row: 7
                        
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
                                        onCurrentIndexChanged:
                                        {
                                            updateEnabledCreateTargetsButton() 
                                        }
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
                        enabled: false
                        onClicked:
                        {
                            selectedPredictorItemsArray = predictorList.treeView.getSelectedItems()
                            sendInputDataToCpp() 
                        }
                    }
                }
            
                RowLayout
                {
                    Layout.column: 1
                    Layout.row: 0
                    anchors.top: sampleInformationRow.bottom
                    anchors.topMargin: 10

                    GroupBox
                    {
                        id: repeaterGroupBox
                        //title: "Set predictors"
                        Layout.row: 0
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
                                    columns: 4
                                    Repeater 
                                    { 
                                        id: fixedRepeat
                                        Rectangle
                                        { 
                                            id: rectRepeatFixed
                                            height: 25
                                            width: 260
                                            Label
                                            {
                                                id: labRepeat
                                                Layout.fillWidth: true
                                                anchors.left: rectRepeatFixed.left
                                                anchors.leftMargin: 10
                                                font.pixelSize: 10
                                            }
                                            TextField 
                                            {
                                                placeholderText: qsTr("Predictor input value")
                                                readOnly: false
                                                inputMask : qsTr("9999")
                                                anchors.left: labRepeat.right
                                                anchors.leftMargin: 20
                                                anchors.right: rectRepeatFixed.right
                                                anchors.rightMargin: 5
                                                onTextChanged:
                                                {
                                                    updateEnabledCreateTargetsButton() 
                                                }
                                            }
                                        }
                                    }
                                }
                            }            
                        }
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
            sampleDirText.text = selectSampleDir.fileUrl
    }
    FileDialog 
    {
        id: selectRegressDirFileDialog
        title: qsTr("Set regression directory...")
        selectFolder: true
        onAccepted: 
		{
			regressDirText.text = selectRegressDirFileDialog.fileUrl
			regressionDirPath = selectRegressDirFileDialog.fileUrl
		}
            

    }      
    FileDialog 
    {
        id: selectRegressFileFiledialog
        title: qsTr("Select regression file")
        onAccepted: 
            selectExistingRegFileTextfield.text = selectRegressFileFiledialog.fileUrl
    } 



     property variant userInputArray: [[]]

    //Return an array to c++ with all the input setled in the GUI by the user
    //With the proper format to be easy to port to octave script
    function sendInputDataToCpp() 
    {    
        //Reinitialize global variables
        var nbLines = 0;

        userInputArray = [[]];

        userInputArray[nbLines++] =  "Parameter,"+"CodeDir," +rootPath+ "/../share/octave/anthropoPerso/script"

        userInputArray[nbLines++] =  "Parameter,"+"DatabaseDir," +rootPath+ "/../share/octave/anthropoPerso/dataBase"
                
        if(regressDirText.text != "")
            userInputArray[nbLines++] = "Parameter,RegressionDir,"+regressDirText.text;

        if(sampleDirText.text != "")
            userInputArray[nbLines++] = "Parameter,SampleDir,"+ sampleDirText.text;

        if(anthroDataCombo.currentIndex != 0)
            userInputArray[nbLines++] = "RegressionInformation,AnthropometricDataset,"+anthroDataCombo.currentText+",,,,,,,,,"

        //Get list of selected predictors
        //selectedPredictorItemsArray = 
        selectedPredictorItemsList = _myAnthropometryModule.getSelectedDataBaseMemberInAList(predictorList.treeView.getSelectedItems())

        //Get list of all of the measures of interest //default
        var selectedMoiItemsList = _myAnthropometryModule.getDataBaseMemberList("ANSUR")

        if(selectedPredictorItemsList.length !== 0 )
        {
            for(var i=0; i<selectedPredictorItemsList.length; ++i)
            {
                userInputArray[nbLines++] = "RegressionInformation,Predictor,"+selectedPredictorItemsList[i]+",,,,,,,,,"
            }
        }
        else if(generateNewRegFile.checked == true && sampleInputTypeCombo.currentIndex === 0)
        {
                for(var i=0; i<fixedRepeat.count; ++i)
                {
                    if(fixedRepeat.itemAt(i).children !== null)
                    {
                            userInputArray[nbLines++] = "RegressionInformation,Predictor,"+fixedRepeat.itemAt(i).children[0].text+",,,,,,,,,"
                    }
                }  
        }
        //Get list of selected measure of interest
        if(selectedMoiItemsList.length !== 0 && generateNewRegFile.checked == true)
            for(var i=0; i<selectedMoiItemsList.length; ++i)
                userInputArray[nbLines++] = "RegressionInformation,MeasurementOfInterest,"+selectedMoiItemsList[i]+",,,,,,,,,"
            
        if(generateNewRegFileTextfield.text != "" && generateNewRegFile.checked == true)
            userInputArray[nbLines++] = "RegressionInformation,RegressionMatFilename,"+generateNewRegFileTextfield.text+".mat,,,,,,,,,"
        else if(selectExistingRegFileTextfield.text != "" && openExistingRegFile.checked == true)
            userInputArray[nbLines++] = "RegressionInformation,RegressionMatFilename,"+basename(selectExistingRegFileTextfield.text)+",,,,,,,,,"

        
        if(nbBinsCombo.currentIndex !== -10 && nbBinsCombo.currentIndex !== 0)
            userInputArray[nbLines++] = "RegressionInformation,PopulationDescriptor,NumberOfBins,"+nbBinsCombo.currentText+",,,,,,"
        
        //Dealing with the criterias in one line

        for(var i=0; i<nbBinsCombo.currentText; ++i)
        {
            var nbCriterias =0;
            var subString = ""
            if(anthroDataCombo.currentText === "ANSUR")
            {
                if(rectNbBinsRepeatANSUR.itemAt(i).children[3].currentIndex !== 0)
                {
                    subString += ",criteria,GENDER,value,"+rectNbBinsRepeatANSUR.itemAt(i).children[3].currentIndex
                    nbCriterias++
                }

                if(rectNbBinsRepeatANSUR.itemAt(i).children[5].currentIndex !== 0 )
                {
                    if(rectNbBinsRepeatANSUR.itemAt(i).children[5].currentText === "Hispanic")
                        subString += ",criteria,RACE_OF_SUBJECT-ANSUR88,value,3"

                    else if(rectNbBinsRepeatANSUR.itemAt(i).children[5].currentText === "Black")
                        subString += ",criteria,RACE_OF_SUBJECT-ANSUR88,value,2"
                
                    else if(rectNbBinsRepeatANSUR.itemAt(i).children[5].currentText === "White")
                        subString += ",criteria,RACE_OF_SUBJECT-ANSUR88,value,1"

                    else if(rectNbBinsRepeatANSUR.itemAt(i).children[5].currentText === "Asian")
                        subString += ",criteria,RACE_OF_SUBJECT-ANSUR88,value,4"
                    
                    nbCriterias++
                }
                //Add age criterias to substring
                if(rectNbBinsRepeatANSUR.itemAt(i).children[7].currentIndex !== 0)
                {
                    subString += ",criteria,AGE-ANSUR88,value,"+'"'+rectNbBinsRepeatANSUR.itemAt(i).children[7].currentText+'"'
                    nbCriterias++
                }
                userInputArray[nbLines++] = "RegressionInformation,PopulationDescriptor,Bin,"+(i+1)+",percentage,"+rectNbBinsRepeatANSUR.itemAt(i).children[1].text+",NCriteria,"+nbCriterias+""+subString+",,,"
            }
            if(anthroDataCombo.currentText === "SNYDER")
            {
                if(rectNbBinsRepeatSNYDER.itemAt(i).children[3].currentIndex !== 0)
                {
                    subString += ",criteria,Gender,value,"+rectNbBinsRepeatSNYDER.itemAt(i).children[3].currentIndex
                    nbCriterias++
                }

                if(rectNbBinsRepeatSNYDER.itemAt(i).children[5].currentIndex !== 0 )
                {
                    subString += ",criteria,Race,value,"

                    if(rectNbBinsRepeatSNYDER.itemAt(i).children[5].currentText === "Oriental")
                        subString += "3"

                    else if(rectNbBinsRepeatSNYDER.itemAt(i).children[5].currentText === "Black")
                        subString += "2"
                
                    else if(rectNbBinsRepeatSNYDER.itemAt(i).children[5].currentText === "White")
                        subString += "1"

                    else if(rectNbBinsRepeatSNYDER.itemAt(i).children[5].currentText === "American Indian")
                        subString += "4"

                     else if(rectNbBinsRepeatSNYDER.itemAt(i).children[5].currentText === "Other")
                        subString += "5"
                    
                    nbCriterias++
                }

                //Add age criterias to substring
                if(rectNbBinsRepeatSNYDER.itemAt(i).children[7].currentIndex !== 0)
                {
                    subString += ",criteria,Age_In_Years,value,"+'"'+rectNbBinsRepeatSNYDER.itemAt(i).children[7].currentText+'"'
                    nbCriterias++
                }
                userInputArray[nbLines++] = "RegressionInformation,PopulationDescriptor,Bin,"+(i+1)+",percentage,"+rectNbBinsRepeatSNYDER.itemAt(i).children[1].text+",NCriteria,"+nbCriterias+""+subString+",,,"
            }
        } 
            
        if(sampleTypeCombo.currentIndex !== -10)
        {
            if(sampleTypeCombo.currentIndex === 0 && meanOnlyFileText.text!=="")
            {
                    userInputArray[nbLines++] = "SampleInformation,SampleOutputType,"+sampleTypeCombo.currentText+",,,,,,,,,"
                    userInputArray[nbLines++] = "SampleInformation,SampleMeanOnlyXMLFilename,"+meanOnlyFileText.text+".ptt,,,,,,,,,"
            }
            if(sampleTypeCombo.currentIndex === 1 && sampledOutputFileText.text!=="")
            {           
                userInputArray[nbLines++] = "SampleInformation,SampleOutputType,"+sampleTypeCombo.currentText+",,,,,,,,,"                                                        
                userInputArray[nbLines++] = "SampleInformation,SampleSampledOutputXMLFilename,"+sampledOutputFileText.text+".ptt,,,,,,,,,"
                userInputArray[nbLines++] = "SampleInformation,NbOutputSamples,"+nbSamplesFixedValueSlider.value+",,,,,,,,,"
            }
            if(sampleTypeCombo.currentIndex === 2 && meanOnlyFileText.text!=="" &&  sampledOutputFileText.text!=="")
            {                                 
                userInputArray[nbLines++] = "SampleInformation,SampleOutputType,"+'"'+sampleTypeCombo.currentText+'"'+",,,,,,,,,"                                 
                userInputArray[nbLines++] = "SampleInformation,SampleMeanOnlyXMLFilename,"+meanOnlyFileText.text+".ptt,,,,,,,,,"
                userInputArray[nbLines++] = "SampleInformation,SampleSampledOutputXMLFilename,"+sampledOutputFileText.text+".ptt,,,,,,,,,"
                userInputArray[nbLines++] = "SampleInformation,NbOutputSamples,"+nbSamplesFixedValueSlider.value+",,,,,,,,,"
            }
        }
        
        if(sampleInputTypeCombo.currentIndex !== -10)
        {         
            //Fixed Predictors
            if(sampleInputTypeCombo.currentIndex === 0)
            {
                userInputArray[nbLines++] = "SampleInformation,SampleInputType,FixedPredictor,,,,,,,,,"
                    
                var substring ="SampleInformation,SampleInputValues"
                for(var i=0; i<fixedRepeat.count; ++i)
                {
                    if(fixedRepeat.itemAt(i).children !== null)
                    {
                        substring += ","+fixedRepeat.itemAt(i).children[0].text+","+fixedRepeat.itemAt(i).children[1].text
                    }
                }        
                userInputArray[nbLines++] = substring
            }
            //Sampled Predictors
            if(sampleInputTypeCombo.currentIndex === 1)
            {
                userInputArray[nbLines++] = "SampleInformation,SampleInputType,SampledPredictor,,,,,,,,,"

                if(sampleInputCombo.currentIndex !==-10)
                    userInputArray[nbLines++] = "SampleInformation,SampleInputPDFType,"+sampleInputCombo.currentText+",,,,,,,,,"

                if(nbSamplesSampledValueSlider.value !== 0 && nbSamplesSampledValueText.text !== "")
                    userInputArray[nbLines++] = "SampleInformation,NbInputSamples,"+nbSamplesSampledValueText.text+",,,,,,,,,"
            }
            if(openExistingRegFile.checked === true &&  selectExistingRegFileTextfield.text !== "" )                                                      
                userInputArray[nbLines++] = "SampleInformation,SampleInputReferencePopulationMatFilename,"+basename(selectExistingRegFileTextfield.text)+",,,,,,,,,"
        }
        if(sampleOutputCombo.currentIndex !==-10)
            userInputArray[nbLines++] = "SampleInformation,SampleOutputPDFType,"+sampleOutputCombo.currentText+",,,,,,,,," 

        //Send the full array to C++
        _myAnthropometryModule.CreateTargets(userInputArray);
    }

    function basename(str)
    {
        return (str.slice(str.lastIndexOf("/")+1))
    }

    function showHideItemsFixedOrSampledPred(currentIndex)
    {
        //

        if( currentIndex === 0) //fixedpred
        {
            sampledPredictorInputRect.visible= false
            if(openExistingRegFile.checked==true)
            {
                if(selectExistingRegFileTextfield.text !== "" )
                {
                    _myAnthropometryModule.extractPredictorsFromRegressionFile(selectRegressFileFiledialog.fileUrl)
                    selectedPredictorItemsList = _myAnthropometryModule.getPredictorListFromCSV()
                }
                else 
                {
                    context.logWarning("Please select a regression file")
                    repeaterGroupBox.visible = false
                    repeaterRectRow.visible = false
                    return null
                }
            }
            else
            {
                //selectedPredictorItemsArray = predictorList.getSelectedItems()predictorList.itemSelected
                selectedPredictorItemsList = _myAnthropometryModule.getSelectedDataBaseMemberInAList(predictorList.itemSelected)
            }
            if(selectedPredictorItemsList.length  !==0 )
            {
                repeaterGroupBox.title = "Set predictors value"
                fixedRepeat.model = selectedPredictorItemsList.length 
                for(var i=0; i<fixedRepeat.model; ++i)
                {
                    fixedRepeat.itemAt(i).children[0].text = selectedPredictorItemsList[i]

                }
                repeaterGroupBox.visible = true
                repeaterRectRow.visible = true
            }
            else
            {
                fixedRepeat.model = 0
                repeaterGroupBox.visible = false
                repeaterRectRow.visible = false
            }
        }
        if( currentIndex === 1) //samplePred
        {
            //repeaterGroupBox.title = "Sampled output parameters"
            repeaterGroupBox.visible = false
            sampledPredictorInputRect.visible= true

            repeaterRectRow.visible = false
        }
    }    

    function checkIfPopulationDefined()
    {
        if(anthroDataCombo.currentText === "ANSUR")
        {
            for(var i=0; i<rectNbBinsRepeatANSUR.count; ++i)
            {
                if(rectNbBinsRepeatANSUR.itemAt(i).children[3].currentIndex == 0 && rectNbBinsRepeatANSUR.itemAt(i).children[5].currentIndex == 0 && rectNbBinsRepeatANSUR.itemAt(i).children[7].currentIndex == 0)
                {
                    return false;
                }
            }
        }
        if(anthroDataCombo.currentText === "SNYDER")
        {
            for(var i=0; i<rectNbBinsRepeatSNYDER.count; ++i)
            {
                if(rectNbBinsRepeatSNYDER.itemAt(i).children[3].currentIndex == 0 && rectNbBinsRepeatSNYDER.itemAt(i).children[5].currentIndex == 0 && rectNbBinsRepeatSNYDER.itemAt(i).children[7].currentIndex == 0)
                {
                    return false;
                }
            }
        }
        
        return true
    }

    function checkIfPredictorsDefined()
    {
        //if(anthroDataCombo.currentText === "ANSUR")
        //{
            for(var i=0; i<fixedRepeat.count; ++i)
            {
            if(fixedRepeat.itemAt(i).children !== null && fixedRepeat.itemAt(i).children[1].text === "")
                {
                    return false
                }
            }
        //}
        if(anthroDataCombo.currentText === "SNYDER")
        {

        }
        
        return true
    } 

    
  function updateEnabledCreateRegressionButton() 
  {    
	 
      if(generateNewRegFileTextfield.text !== ""
          && regressDirText.text !== ""
          && anthroDataCombo.currentIndex !==0
          && nbBinsCombo.currentIndex !== 0
          && _myAnthropometryModule.getSelectedDataBaseMemberInAList(predictorList.treeView.getSelectedItems()).length !== 0
          && checkIfPopulationDefined() !== false)
          {
               regGenButton.enabled=true
               return true
          }
          else
          {
              regGenButton.enabled=false
              return false
          }
    }

    function updateEnabledCreateTargetsButton() 
    {    
          if( ((updateEnabledCreateRegressionButton() && generateNewRegFile.checked) || (generateNewRegFile.checked===false && selectExistingRegFileTextfield.currentText !== ""))
              && ((sampleTypeCombo.currentIndex === 0) && (meanOnlyFileText.text !== "") || ((sampleTypeCombo.currentIndex === 1) && (sampledOutputFileText.text !=="")) || ((sampleTypeCombo.currentIndex === 2) && (meanOnlyFileText.text !=="") && (sampledOutputFileText.text !=="")))
              && (sampleOutputCombo.currentIndex === 0)
              && ((sampleInputTypeCombo.currentIndex === 0 && checkIfPredictorsDefined()=== true) || (sampleInputTypeCombo.currentIndex === 1 && sampleInputCombo.currentText !== "")))
           {
               generateData.enabled=true
               return true
          }
          else
          {
              generateData.enabled=false
              return false
          }                                
    }
}
