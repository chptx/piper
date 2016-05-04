import QtQuick 2.3
import QtQuick.Controls 1.2
import QtQuick.Layouts 1.0
import QtQuick.Dialogs 1.2

import VtkQuick 1.0
import piper.VtkDisplay 1.0

import piper.AnsurPersonalizing 1.0
import piper.ListSkinRegion 1.0
import piper.ListLandmarks 1.0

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
            //            bodysection.enabled=true
            //            bodysectiondim.enabled=false
        }
        else if (curstepvalue===1) {
            bodysection.visible=false
            bodysectiondim.visible=true
            //            bodysection.enabled=false
            //            bodysectiondim.enabled=true
        }
        // delesctall
        bodysectionTableView.selection.clear()
        bodysegment1TableView.selection.clear()
        bodysegment2TableView.selection.clear()
        bodydimTableView.selection.clear()
        // set current empty name to reinit display
        myAnsurPersonalizing.setCurrent("")
    }


    property int curStep: 0
    property int maxStep: 1

    id: ansurItem
    AnsurPersonalizing {
        id: myAnsurPersonalizing
    }
    ListSkinRegion {
        id: myListSkinRegion
    }
    ListLandmarks {
        id: myListLandmarks
    }
    Component.onCompleted: {
        console.log(" onCompleted ")
        visible = true;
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
                    ansurDisplay.initialize()
                    ansurDisplay.loadContextData()
                    ansurDisplay.display()
                    myListSkinRegion.init()
                    myListLandmarks.init()
                }
            }

        }



        ColumnLayout {
            id: bodysectionColumnLayout
            Layout.minimumWidth: 300
            Layout.fillWidth: true
            Layout.fillHeight: true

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
                            id: newBodySectionButton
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
                            model: myAnsurPersonalizing.getModel()
                            headerVisible: false
                            selectionMode: SelectionMode.SingleSelection
                            TableViewColumn {
                                role: "NameRole"
                                title: "Name"
                                resizable: false
                            }
                            onCurrentRowChanged: myAnsurPersonalizing.setCurrent(model.get(currentRow))
                        }
                    }
                }
                GroupBox {
                    id: currentSectionGroup
                    property double value_axialrot: 0;
                    property double value_tilt: 0;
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
                            model: myListSkinRegion.data
                            Connections {
                                target: myAnsurPersonalizing
                                onSkinRegionChanged: skinregionCombo.currentIndex = myListSkinRegion.getindex(myAnsurPersonalizing.skinRegion)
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
                        ComboBox {
                            id: bodysegment1Combo
                            Layout.fillWidth: true
                            anchors.right: parent.right
                            anchors.left: parent.left
                            model: myListLandmarks.data
                            //onCurrentIndexChanged: myAnsurPersonalizing.updateDistLandmarks(skinregionCombo.currentText)
                        }
                        TableView {
                            id: bodysegment1TableView
                            Layout.fillWidth: true
                            anchors.right: parent.right
                            anchors.left: parent.left
                            model: myAnsurPersonalizing.lislandmarkprox()
                            headerVisible: false
                            selectionMode: SelectionMode.SingleSelection
                            TableViewColumn {
                                role: "NameRole"
                                title: "Name"
                                resizable: false
                            }
                            Connections {
                                target: myAnsurPersonalizing
                                onLislandmarkproxChanged: {
                                    bodysegment1TableView.selection.clear()
                                    bodysegment1TableView.model = myAnsurPersonalizing.lislandmarkprox()
                                }
                            }
                            onCurrentRowChanged: myAnsurPersonalizing.updateProxLandmarks(model.get(currentRow))
                        }



                        Label {
                            id: bodysegment2Text
                            Layout.fillWidth: true
                            anchors.right: parent.right
                            anchors.left: parent.left
                            text: "Body Segment Axis 2:"
                            horizontalAlignment: TextInput.AlignHCenter
                        }
                        ComboBox {
                            id: bodysegment2Combo
                            Layout.fillWidth: true
                            anchors.right: parent.right
                            anchors.left: parent.left
                            model: myListLandmarks.data
                            onCurrentIndexChanged: myAnsurPersonalizing.addProxLandmarks(skinregionCombo.currentText)
                        }
                        TableView {
                            id: bodysegment2TableView
                            Layout.fillWidth: true
                            anchors.right: parent.right
                            anchors.left: parent.left
                            model: myAnsurPersonalizing.lislandmarkdist()
                            headerVisible: false
                            selectionMode: SelectionMode.SingleSelection
                            TableViewColumn {
                                role: "NameRole"
                                title: "Name"
                                resizable: false
                            }
                            Connections {
                                target: myAnsurPersonalizing
                                onLislandmarkproxChanged: {
                                    bodysegment2TableView.selection.clear()
                                    bodysegment2TableView.model = myAnsurPersonalizing.lislandmarkdist()
                                }
                            }
                            onCurrentRowChanged: myAnsurPersonalizing.updateDistLandmarks(model.get(currentRow))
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
                            id: positionTitle
                            Layout.fillWidth: true
                            anchors.top: parent.top
                            text: "angular Positions (°)"
                            horizontalAlignment: TextInput.AlignHCenter
                        }
                        TextField {
                            id: positionText
                            Layout.fillWidth: true
                            placeholderText:qsTr("values separated by ;")
                            onEditingFinished: {
                                myAnsurPersonalizing.optionPosition = text
                            }
                            Component.onCompleted: text = myAnsurPersonalizing.optionPosition
                            Connections {
                                target: myAnsurPersonalizing
                                onOptionCenterChanged: positionText.text = myAnsurPersonalizing.optionPosition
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

            GroupBox {
                id: bodysectiondim
                visible: false
                anchors.right: parent.right
                anchors.left: parent.left
                ColumnLayout {
                    id: bodysectiondimColumn
                    Layout.fillWidth: true
                    anchors.right: parent.right
                    anchors.left: parent.left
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
                        model: myAnsurPersonalizing.dimensions()
                        headerVisible: false
                        selectionMode: SelectionMode.SingleSelection
                        TableViewColumn {
                            role: "NameRole"
                            title: "Name"
                            resizable: false
                        }
                        //onCurrentRowChanged: myAnsurPersonalizing.setCurrentDimension(model.get(currentRow))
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
        shortcut: StandardKey.Refresh
        onTriggered:
            openBodySectionDialog.open()
    }

    Action {
        id: newSection
        text: qsTr("Add New Body Section")
        shortcut: StandardKey.Refresh
        //        onTriggered:
        //            openBodySectionDialog.open()
    }

    Action {
        id: newDim
        text: qsTr("Add New Dimension")
        shortcut: StandardKey.Refresh
        //        onTriggered:
        //            openBodySectionDialog.open()
    }

    FileDialog {
        id: openBodySectionDialog
        title: qsTr("open Body Section file")
        onAccepted: {
            myAnsurPersonalizing.importAnsurSection(openBodySectionDialog.fileUrl)
            myAnsurPersonalizing.update();
        }
    }

}
