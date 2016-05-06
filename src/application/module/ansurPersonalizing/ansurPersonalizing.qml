import QtQuick 2.3
import QtQuick.Controls 1.2
import QtQuick.Layouts 1.0
import QtQuick.Dialogs 1.2

import VtkQuick 1.0
import piper.VtkDisplay 1.0

import piper.AnsurPersonalizing 1.0


import "qrc:///qml"

Item {



    function updateStepButton( curstepvalue) {
        var minstep=0;
        var maxstep=ansurItem.maxStep;
        if (curstepvalue === ansurItem.maxStep)
            nextButton.enabled=false
        else
            nextButton.enabled=true
        if (curstepvalue === 0)
            previousButton.enabled=false
        else
            previousButton.enabled=true
        if (curstepvalue===0) {
            bodysection.visible=true
            bodysectiondim.visible=false
            bodydeform.visible=false
        }
        else if (curstepvalue===1) {
            bodysection.visible=false
            bodysectiondim.visible=true
            bodydeform.visible=false
        }
        else if (curstepvalue===2) {
            bodysection.visible=false
            bodysectiondim.visible=false
            bodydeform.visible=true
        }
        // delesctall
        bodysectionTableView.selection.clear()
//        bodysegment1TableView.selection.clear()
//        bodysegment2TableView.selection.clear()
        bodydimTableView.selection.clear()
        // set current empty name to reinit display
        console.log("reinit display")
        myAnsurPersonalizing.setCurrentBodysection("")
        myAnsurPersonalizing.setCurrentBodydim("")
        myAnsurPersonalizing.updateBodysectionDisplay()
    }


    property int curStep: 0
    property int maxStep: 2

    id: ansurItem
    AnsurPersonalizing {
        id: myAnsurPersonalizing
    }


    property int margin: 10
    SplitView {
        anchors.fill: parent
        orientation: Qt.Horizontal
        Rectangle{
            id: visDisplay
            Layout.minimumWidth : 400
            Layout.fillHeight : true
            Layout.fillWidth : true
            color : "black"
            Component.onCompleted : {
                visible = true;
            }
            VtkRenderWindow{
                id: ansurRenderWindow
                objectName : "ansurRenderWindow"
                anchors.fill : parent
                Component.onCompleted : {
                    ansurDisplay.frameBuffer = Qt.binding(function(){ return ansurRenderWindow })
                    //                    ansurDisplay.initialize()
                    //                    ansurDisplay.loadContextData()
                    //                    ansurDisplay.display()
                }
            }

        }



        ColumnLayout {
            id: bodysectionColumnLayout
            Layout.minimumWidth: 300
            Layout.fillWidth: true
            //Layout.fillHeight: true

            ColumnLayout {
                id: bodysection
                Layout.fillWidth: true
                anchors.right: parent.right
                anchors.left: parent.left
                GroupBox{
                    id: bodySectionGroup
                    title: "Body Section"
                    Layout.fillWidth: true
                    width:parent.width
                    anchors.right: parent.right
                    anchors.left: parent.left
                    ColumnLayout {
                        width:parent.width
                        Button {
                            id: loadButton
                            Layout.fillWidth: true
                            anchors.right: parent.right
                            anchors.left: parent.left
                            action: importAnsurSection
                        }
                        Button {
                            id: newBodysectionButton
                            Layout.fillWidth: true
                            anchors.right: parent.right
                            anchors.left: parent.left
                            action: newSection
                        }
                        TableView {
                            id: bodysectionTableView
                            Layout.fillWidth: true
                            anchors.right: parent.right
                            anchors.left: parent.left
                            model: myAnsurPersonalizing.modelBodysection
                            headerVisible: false
                            selectionMode: SelectionMode.SingleSelection
                            implicitHeight: 60
                            TableViewColumn {
                                role: "NameRole"
                                title: "Name"
                                resizable: false
                            }
                            onCurrentRowChanged: myAnsurPersonalizing.setCurrentBodysection(model.get(currentRow))
                        }
                    }
                }
                GroupBox {
                    id: currentSectionGroup
                    property double value_axialrot: 0;
                    property double value_tilt: 0;
                    property double value_position: 0;
                    title: "Current Body Section"
                    Layout.fillWidth: true
                    anchors.right: parent.right
                    anchors.left: parent.left
                    ColumnLayout {
                        width:parent.width
                        ComboBox {
                            id: skinregionCombo
                            Layout.fillWidth: true
                            anchors.right: parent.right
                            anchors.left: parent.left
                            model: myAnsurPersonalizing.hbmskinentities
                            Connections {
                                target: myAnsurPersonalizing
                                onSkinRegionChanged: skinregionCombo.currentIndex = myAnsurPersonalizing.hbmskinentities.getindex(myAnsurPersonalizing.skinRegion)
                            }
                            onCurrentIndexChanged: myAnsurPersonalizing.setSkinRegion(skinregionCombo.currentText)
                        }
                        Label {
                            id: bodysegment1Text
                            Layout.fillWidth: true
                            anchors.right: parent.right
                            anchors.left: parent.left
                            text: "Body Segment Axis 1:"
                            horizontalAlignment: TextInput.AlignHCenter
                        }
                        ComboTableComponent {
                            id: bodysegment1
                            width: parent.width
                            implicitTableHeight: 60
                            internalComboList: myAnsurPersonalizing.hbmlandmarks
                            internalTableModel: myAnsurPersonalizing.lislandmarkprox
                            onAddInTable: myAnsurPersonalizing.addProxLandBodySection(bodysectionTableView.model.get(bodysectionTableView.currentRow), comboItem)
                            onSetCurrentItem: myAnsurPersonalizing.updateProxLandmarks( tableItem)
                            onRemoveCurrentItem: myAnsurPersonalizing.removeProxLandBodySection(bodysectionTableView.model.get(bodysectionTableView.currentRow), tableItem)
                        }
                        //                        ComboBox {
                        //                            id: bodysegment1Combo
                        //                            Layout.fillWidth: true
                        //                            anchors.right: parent.right
                        //                            anchors.left: parent.left
                        //                            model: myAnsurPersonalizing.hbmlandmarks
                        //                            //onCurrentIndexChanged: myAnsurPersonalizing.updateDistLandmarks(skinregionCombo.currentText)
                        //                        }
                        //                        TableView {
                        //                            id: bodysegment1TableView
                        //                            Layout.fillWidth: true
                        //                            anchors.right: parent.right
                        //                            anchors.left: parent.left
                        //                            model: myAnsurPersonalizing.lislandmarkprox
                        //                            headerVisible: false
                        //                            selectionMode: SelectionMode.SingleSelection
                        //                            implicitHeight: 60
                        //                            TableViewColumn {
                        //                                role: "NameRole"
                        //                                title: "Name"
                        //                                resizable: false
                        //                            }
                        //                            onCurrentRowChanged: myAnsurPersonalizing.updateProxLandmarks(model.get(currentRow))
                        //                        }



                        Label {
                            id: bodysegment2Text
                            Layout.fillWidth: true
                            anchors.right: parent.right
                            anchors.left: parent.left
                            text: "Body Segment Axis 2:"
                            horizontalAlignment: TextInput.AlignHCenter
                        }
                        ComboTableComponent {
                            id: bodysegment2
                            width: parent.width
                            implicitTableHeight: 60
                            internalComboList: myAnsurPersonalizing.hbmlandmarks
                            internalTableModel: myAnsurPersonalizing.lislandmarkdist
                            onAddInTable: myAnsurPersonalizing.addDistLandBodySection(bodysectionTableView.model.get(bodysectionTableView.currentRow), comboItem)
                            onSetCurrentItem: myAnsurPersonalizing.updateDistLandmarks( tableItem)
                            onRemoveCurrentItem: myAnsurPersonalizing.removeDistLandBodySection(bodysectionTableView.model.get(bodysectionTableView.currentRow), tableItem)
                        }
                        //                        ComboBox {
                        //                            id: bodysegment2Combo
                        //                            Layout.fillWidth: true
                        //                            anchors.right: parent.right
                        //                            anchors.left: parent.left
                        //                            model: myAnsurPersonalizing.hbmlandmarks
                        //                            //onCurrentIndexChanged: myAnsurPersonalizing.addProxLandmarks(skinregionCombo.currentText)
                        //                        }
                        //                        TableView {
                        //                            id: bodysegment2TableView
                        //                            Layout.fillWidth: true
                        //                            anchors.right: parent.right
                        //                            anchors.left: parent.left
                        //                            model: myAnsurPersonalizing.lislandmarkdist
                        //                            headerVisible: false
                        //                            selectionMode: SelectionMode.SingleSelection
                        //                            implicitHeight: 60
                        //                            TableViewColumn {
                        //                                role: "NameRole"
                        //                                title: "Name"
                        //                                resizable: false
                        //                            }
                        //                            onCurrentRowChanged: myAnsurPersonalizing.updateDistLandmarks(model.get(currentRow))
                        //                        }



                        Label {
                            id: positionTitle
                            anchors.right: parent.right
                            anchors.left: parent.left
                            Layout.fillWidth: true
                            text: "position"
                            horizontalAlignment: TextInput.AlignHCenter
                        }
                        RowLayout {
                            width:parent.width
                            Layout.fillWidth: true
                            anchors.right: parent.right
                            anchors.left: parent.left
                            SpinBox  {
                                id: positionSpin
                                anchors.left: parent.left
                                Layout.fillWidth: true
                                stepSize: 0.1
                                maximumValue: 1
                                minimumValue: 0
                                decimals: 1
                                value: currentSectionGroup.value_position
                                onValueChanged: {
                                    console
                                    currentSectionGroup.value_position = value;
                                    myAnsurPersonalizing.setPosition(value)
                                }
                                Connections {
                                    target: myAnsurPersonalizing
                                    onAnglerotationaxeChanged: currentSectionGroup.value_position = myAnsurPersonalizing.position
                                }
                            }
                            Slider {
                                id: positionSlider
                                anchors.right: parent.right
                                Layout.fillWidth: true
                                stepSize: 0.1
                                maximumValue: 1
                                minimumValue: 0
                                updateValueWhileDragging: false
                                value: currentSectionGroup.value_position
                                onValueChanged: currentSectionGroup.value_position = value;
                            }
                        }
                        Label {
                            id: rotationTitle
                            anchors.right: parent.right
                            anchors.left: parent.left
                            Layout.fillWidth: true
                            text: "Rotation / normal section (°)"
                            horizontalAlignment: TextInput.AlignHCenter
                        }
                        RowLayout {
                            width:parent.width
                            Layout.fillWidth: true
                            anchors.right: parent.right
                            anchors.left: parent.left
                            SpinBox  {
                                id: rotationnormaleTSpin
                                anchors.left: parent.left
                                Layout.fillWidth: true
                                stepSize: 10
                                maximumValue: 180
                                minimumValue: -180
                                decimals: 1
                                value: currentSectionGroup.value_axialrot
                                onValueChanged: {
                                    console
                                    currentSectionGroup.value_axialrot = value;
                                    myAnsurPersonalizing.setAnglerotationaxe(value)
                                }
                                Connections {
                                    target: myAnsurPersonalizing
                                    onAnglerotationaxeChanged: currentSectionGroup.value_axialrot = myAnsurPersonalizing.anglerotationaxe
                                }
                            }
                            Slider {
                                id: rotationnormaleSlider
                                anchors.right: parent.right
                                Layout.fillWidth: true
                                stepSize: 10
                                maximumValue: 180
                                minimumValue: -180
                                updateValueWhileDragging: false
                                value: currentSectionGroup.value_axialrot
                                onValueChanged: currentSectionGroup.value_axialrot = value;
                            }
                            //                        TextInput {
                            //                            validator: DoubleValidator {
                            //                                bottom: -180
                            //                                top: 180
                            //                            }
                            //                            text: currentSectionGroup.value_axialrot
                            //                            onTextChanged: currentSectionGroup.value_axialrot = Number(text)
                            //                        }
                        }
                        Label {
                            id: tiltTitle
                            Layout.fillWidth: true
                            text: "tilt section (°)"
                            horizontalAlignment: TextInput.AlignHCenter
                        }
                        RowLayout {
                            width:parent.width
                            Layout.fillWidth: true
                            anchors.right: parent.right
                            anchors.left: parent.left
                            SpinBox  {
                                id: tiltSpin
                                anchors.left: parent.left
                                Layout.fillWidth: true
                                stepSize: 10
                                maximumValue: 90
                                minimumValue: -90
                                decimals: 1
                                value: currentSectionGroup.value_tilt
                                onValueChanged: {
                                    currentSectionGroup.value_tilt = value;
                                    myAnsurPersonalizing.setAngletilt(value)
                                }
                                Connections {
                                    target: myAnsurPersonalizing
                                    onAngletiltChanged: currentSectionGroup.value_tilt = myAnsurPersonalizing.angletilt
                                }
                            }
                            Slider {
                                id: tiltSlider
                                anchors.right: parent.right
                                Layout.fillWidth: true
                                stepSize: 10
                                maximumValue: 90
                                minimumValue: -90
                                updateValueWhileDragging: false
                                value: currentSectionGroup.value_tilt
                                onValueChanged: currentSectionGroup.value_tilt = value;
                            }
                            //                        TextInput {
                            //                            validator: DoubleValidator {
                            //                                bottom: -90
                            //                                top: 90
                            //                            }
                            //                            text: currentSectionGroup.value_tilt
                            //                            onTextChanged: currentSectionGroup.value_tilt = Number(text)
                            //                        }
                        }
                    }
                }
                GroupBox {
                    id: controlPointGroup
                    title: "Control Points"
                    Layout.fillWidth: true
                    anchors.right: parent.right
                    anchors.left: parent.left
                    ColumnLayout {
                        width:parent.width
                        Label {
                            id: angularpositionTitle
                            Layout.fillWidth: true
                            anchors.top: parent.top
                            text: "angular Positions (°)"
                            horizontalAlignment: TextInput.AlignHCenter
                        }
                        TextField {
                            id: angularpositionText
                            Layout.fillWidth: true
                            placeholderText:qsTr("values separated by ;")
                            onEditingFinished: {
                                myAnsurPersonalizing.optionAngularPosition = text
                            }
                            Component.onCompleted: text = myAnsurPersonalizing.optionAngularPosition
                            Connections {
                                target: myAnsurPersonalizing
                                onOptionAngularPositionChanged: positionText.text = myAnsurPersonalizing.optionAngularPosition
                            }
                        }
                        RowLayout {
                            width:parent.width
                            CheckBox {
                                id: optionCenterCheck
                                text: qsTr("at Center")
                                onClicked: myAnsurPersonalizing.optionCenter=checked
                                Component.onCompleted: checked = myAnsurPersonalizing.optionCenter
                                Connections {
                                    target: myAnsurPersonalizing
                                    onOptionCenterChanged: optionCenterCheck.checked = myAnsurPersonalizing.optionCenter
                                }
                            }
                            CheckBox {
                                id: optionMinMaxWidthCheck
                                text: qsTr("Min. Max Width")
                                onClicked: myAnsurPersonalizing.optionMinMaxWidth=checked
                                Component.onCompleted: checked = myAnsurPersonalizing.optionMinMaxWidth
                                Connections {
                                    target: myAnsurPersonalizing
                                    onOptionMinMaxWidthChanged: optionMinMaxWidthCheck.checked = myAnsurPersonalizing.optionMinMaxWidth
                                }
                            }
                            CheckBox {
                                id: optionMinMaxDepthCheck
                                text: qsTr("Min. Max Depth")
                                onClicked: myAnsurPersonalizing.optionMinMaxDepth=checked
                                Component.onCompleted: checked = myAnsurPersonalizing.optionMinMaxDepth
                                Connections {
                                    target: myAnsurPersonalizing
                                    onOptionMinMaxDepthChanged: optionMinMaxDepthCheck.checked = myAnsurPersonalizing.optionMinMaxDepth
                                }
                            }
                        }

                    }
                    //                    }
                }

            }

            ColumnLayout {
                id: bodysectiondim
                Layout.fillWidth: true
                anchors.right: parent.right
                anchors.left: parent.left
                visible: false
                GroupBox {
                    id: bodydimGroup
                    anchors.right: parent.right
                    anchors.left: parent.left
                    title: "Body Dimensions"
                    ColumnLayout {
                        width:parent.width
                        Button {
                            id: newBodyDimButton
                            Layout.fillWidth: true
                            anchors.right: parent.right
                            anchors.left: parent.left
                            action: newDim
                        }
                        TableView {
                            id: bodydimTableView
                            Layout.fillWidth: true
                            anchors.right: parent.right
                            anchors.left: parent.left
                            model: myAnsurPersonalizing.modelBodydim
                            headerVisible: false
                            selectionMode: SelectionMode.SingleSelection
                            TableViewColumn {
                                role: "NameRole"
                                title: "Name"
                                resizable: false
                            }
                            onCurrentRowChanged: myAnsurPersonalizing.setCurrentBodydim(model.get(currentRow))
                        }
                    }
                }
                GroupBox {
                    id:bodydimsectionass
                    Layout.fillWidth: true
                    anchors.right: parent.right
                    anchors.left: parent.left
                    title: "Associated Body Sections:"
                    ComboTableComponent {
                        id: bodydimsection
                        width: parent.width
                        implicitTableHeight: 80
                        internalComboList: myAnsurPersonalizing.listBodysection
                        internalTableModel: myAnsurPersonalizing.modelBodysectiondim
                        onAddInTable: myAnsurPersonalizing.addBodySectiondim(bodydimTableView.model.get(bodydimTableView.currentRow), comboItem)
                        onSetCurrentItem: myAnsurPersonalizing.setCurrentBodysectiondim( tableItem)
                        onRemoveCurrentItem: myAnsurPersonalizing.removeBodySectiondim(bodydimTableView.model.get(bodydimTableView.currentRow), tableItem)
                    }
                    //                    ColumnLayout {
                    //                        width:parent.width
                    //                        ComboBox {
                    //                            id: bodydimsectionCombo
                    //                            Layout.fillWidth: true
                    //                            anchors.right: parent.right
                    //                            anchors.left: parent.left
                    //                            model: myAnsurPersonalizing.listBodysection
                    //                            onCurrentIndexChanged: {
                    //                                if (currentIndex >0) {
                    //                                    myAnsurPersonalizing.addBodySectiondim(bodydimTableView.model.get(bodydimTableView.currentRow), bodydimsectionCombo.currentText)
                    //                                }
                    //                                currentIndex=0
                    //                            }
                    //                        }

                    //                        TableView {
                    //                            id: bodysectiondimTableView
                    //                            Layout.fillWidth: true
                    //                            anchors.right: parent.right
                    //                            anchors.left: parent.left
                    //                            model: myAnsurPersonalizing.modelBodysectiondim
                    //                            headerVisible: false
                    //                            selectionMode: SelectionMode.SingleSelection
                    //                            TableViewColumn {
                    //                                role: "NameRole"
                    //                                title: "Name"
                    //                                resizable: false
                    //                            }
                    //                            onCurrentRowChanged: myAnsurPersonalizing.setCurrentBodysectiondim( model.get(currentRow))
                    //                            Menu { id: contextMenu
                    //                                MenuItem {
                    //                                    text: qsTr('Delete')
                    //                                    action: deleteBodysectiondimAction
                    //                                }
                    //                            }
                    //                            rowDelegate: Item {
                    //                                Rectangle {
                    //                                    anchors {
                    //                                        left: parent.left
                    //                                        right: parent.right
                    //                                        verticalCenter: parent.verticalCenter
                    //                                    }//anchors
                    //                                    height: parent.height
                    //                                    color: styleData.selected ? 'lightblue' : 'white'
                    //                                    MouseArea {
                    //                                        anchors.fill: parent
                    //                                        acceptedButtons: Qt.RightButton
                    //                                        propagateComposedEvents: true
                    //                                        onReleased: {
                    //                                            bodysectiondimTableView.currentRow = styleData.row
                    //                                            if (mouse.button === Qt.RightButton) {
                    //                                                contextMenu.popup()
                    //                                            }//if
                    //                                            mouse.accepted = false
                    //                                        }//onReleased
                    //                                    }//MouseArea
                    //                                }//Rectangle
                    //                            }//rowDelegate
                    //                        }
                    //                    }
                }
            }


            ColumnLayout {
                id: bodydeform
                Layout.fillWidth: true
                anchors.right: parent.right
                anchors.left: parent.left
                visible: false
                GroupBox {
                    id: bodydeformGroup
                    anchors.right: parent.right
                    anchors.left: parent.left
                    title: "Body Dimenions"
                    ColumnLayout {
                        width:parent.width
                        Button {
                            id: loadtargetButton
                            Layout.fillWidth: true
                            anchors.right: parent.right
                            anchors.left: parent.left
                            //action: newDim
                        }
                    }
                }
            }


            // STEP
            GroupBox {
                id: stepGroup
                title: "STEP"
                Layout.fillWidth: true
                anchors.right: parent.right
                anchors.left: parent.left
                RowLayout {
                    width:parent.width
                    Button {
                        id: previousButton
                        text: "Previous"
                        iconSource: "qrc:///icon/arrow-left.png"
                        enabled: false
                        onClicked: {
                            ansurItem.curStep = ansurItem.curStep-1
                            updateStepButton(ansurItem.curStep)
                        }
                    }
                    Button {
                        id: nextButton
                        text: "Next"
                        iconSource: "qrc:///icon/arrow-right.png"
                        onClicked: {
                            ansurItem.curStep = ansurItem.curStep+1
                            updateStepButton(ansurItem.curStep)
                        }
                    }
                }
            }
        }

    }

    Action {
        id: importAnsurSection
        text: qsTr("Load Body Sections")
        onTriggered:
            openBodysectionDialog.open()
    }

    Action {
        id: newSection
        text: qsTr("Add New Body Section")
        //        onTriggered:
        //            openBodysectionDialog.open()
    }

    Action {
        id: newDim
        text: qsTr("Add New Dimension")
        //        onTriggered:
        //            openBodysectionDialog.open()
    }

    FileDialog {
        id: openBodysectionDialog
        title: qsTr("open Body Section file")
        onAccepted: {
            myAnsurPersonalizing.importAnsurSection(openBodysectionDialog.fileUrl)
        }
    }

}
