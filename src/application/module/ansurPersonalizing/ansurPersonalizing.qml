import QtQuick 2.3
import QtQuick.Controls 1.2
import QtQuick.Layouts 1.0
import QtQuick.Dialogs 1.2
import QtQuick.Controls.Styles 1.2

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
            id: rect
            Layout.minimumWidth: 150
            //            anchor.top: parent.top
            //            anchors.bottom: parent.bottom

            //===== STEP 0 ======
            ColumnLayout {
                id: bodysection
                anchors.left: parent.left
                anchors.right: parent.right
                GroupBox{
                    id: bodySectionGroup
                    title: "Body Section"
                    anchors.left: parent.left
                    anchors.right: parent.right
                    ColumnLayout {
                        anchors.left: parent.left
                        anchors.right: parent.right
                        Button {
                            id: loadButton
                            anchors.left: parent.left
                            anchors.right: parent.right
                            action: importAnsurSection
                            implicitHeight: bodySectionGroup.height*0.13
                            style: ButtonStyle {
                                label: Text {
                                    renderType: Text.NativeRendering
                                    verticalAlignment: Text.AlignVCenter
                                    horizontalAlignment: Text.AlignHCenter
                                    font.pixelSize: loadButton.height*0.7
                                    text: loadButton.action.text
                                }
                            }
                        }
                        Button {
                            id: newBodysectionButton
                            anchors.left: parent.left
                            anchors.right: parent.right
                            action: newSection
                            implicitHeight: bodySectionGroup.height*0.13
                            style: ButtonStyle {
                                label: Text {
                                    renderType: Text.NativeRendering
                                    verticalAlignment: Text.AlignVCenter
                                    horizontalAlignment: Text.AlignHCenter
                                    font.pixelSize: newBodysectionButton.height*0.7
                                    text: newBodysectionButton.action.text
                                }
                            }
                        }
                        TableView {
                            id: bodysectionTableView
                            anchors.left: parent.left
                            anchors.right: parent.right
                            model: myAnsurPersonalizing.modelBodysection
                            headerVisible: false
                            selectionMode: SelectionMode.SingleSelection
                            implicitHeight: 60
                            TableViewColumn {
                                role: "NameRole"
                                title: "Name"
                                resizable: false
                            }
//                            itemDelegate: Text {
//                                text: modelData
//                                font.pixelSize: bodySectionGroup.height*0.09
//                            }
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
                    anchors.left: parent.left
                    anchors.right: parent.right

                    ColumnLayout {
                        anchors.left: parent.left
                        anchors.right: parent.right
                        ComboBox {
                            id: skinregionCombo
                            anchors.left: parent.left
                            anchors.right: parent.right
                            model: myAnsurPersonalizing.hbmskinentities
                            Connections {
                                target: myAnsurPersonalizing
                                onSkinRegionChanged: skinregionCombo.currentIndex = myAnsurPersonalizing.hbmskinentities.getindex(myAnsurPersonalizing.skinRegion)
                            }
                            onCurrentIndexChanged: myAnsurPersonalizing.setSkinRegion(skinregionCombo.currentText)
                        }
                        Label {
                            id: bodysegmentText
                            anchors.left: parent.left
                            anchors.right: parent.right
                            width:parent.width
                            text: "Body Segment Axis"
                            horizontalAlignment: TextInput.AlignHCenter
                        }
                        ComboTableComponent {
                            id: bodysegment1
//                            title: "Body Segment Axis 1:"
                            anchors.left: parent.left
                            anchors.right: parent.right
                            implicitTableHeight: 60
                            internalComboList: myAnsurPersonalizing.hbmlandmarks
                            internalTableModel: myAnsurPersonalizing.lislandmarkprox
                            onAddInTable: myAnsurPersonalizing.addProxLandBodySection(bodysectionTableView.model.get(bodysectionTableView.currentRow), comboItem)
                            onSetCurrentItem: myAnsurPersonalizing.updateProxLandmarks( tableItem)
                            onRemoveCurrentItem: myAnsurPersonalizing.removeProxLandBodySection(bodysectionTableView.model.get(bodysectionTableView.currentRow), tableItem)
                        }
                        ComboTableComponent {
                            id: bodysegment2
//                            title: "Body Segment Axis 2:"
                            anchors.left: parent.left
                            anchors.right: parent.right
                            implicitTableHeight: 60
                            internalComboList: myAnsurPersonalizing.hbmlandmarks
                            internalTableModel: myAnsurPersonalizing.lislandmarkdist
                            onAddInTable: myAnsurPersonalizing.addDistLandBodySection(bodysectionTableView.model.get(bodysectionTableView.currentRow), comboItem)
                            onSetCurrentItem: myAnsurPersonalizing.updateDistLandmarks( tableItem)
                            onRemoveCurrentItem: myAnsurPersonalizing.removeDistLandBodySection(bodysectionTableView.model.get(bodysectionTableView.currentRow), tableItem)
                        }
                        SpinSliderComponent {
                            id: positionComp
                            title: "position"
                            anchors.left: parent.left
                            anchors.right: parent.right
                            incValue: 0.1
                            maxValue: 1
                            minValue: 0
                            decimals: 1
                            valueComponent: currentSectionGroup.value_position
                            onValueComponentChanged: {
                                currentSectionGroup.value_position = valueComponent
                                myAnsurPersonalizing.setPosition( valueComponent)
                            }
                            Connections {
                                target: myAnsurPersonalizing
                                onPositionChanged: currentSectionGroup.value_position = myAnsurPersonalizing.position
                            }
                        }
                        SpinSliderComponent {
                            id: rotationComp
                            title: "Rotation / normal section (-180° <-> 180°)"
                            anchors.left: parent.left
                            anchors.right: parent.right
                            incValue: 10
                            maxValue: 180
                            minValue: -180
                            decimals: 1
                            valueComponent: currentSectionGroup.value_axialrot
                            onValueComponentChanged: {
                                currentSectionGroup.value_axialrot = valueComponent
                                myAnsurPersonalizing.setAnglerotationaxe( valueComponent)
                            }
                            Connections {
                                target: myAnsurPersonalizing
                                onAnglerotationaxeChanged: currentSectionGroup.value_axialrot = myAnsurPersonalizing.anglerotationaxe
                            }
                        }
                        SpinSliderComponent {
                            id: tiltComp
                            title: "Tilt section (-90° <-> 90°)"
                            anchors.left: parent.left
                            anchors.right: parent.right
                            incValue: 10
                            maxValue: 90
                            minValue: -90
                            decimals: 1
                            valueComponent: currentSectionGroup.value_tilt
                            onValueComponentChanged: {
                                currentSectionGroup.value_tilt = valueComponent
                                myAnsurPersonalizing.setAngletilt( valueComponent)
                            }
                            Connections {
                                target: myAnsurPersonalizing
                                onAngletiltChanged: currentSectionGroup.value_tilt = myAnsurPersonalizing.angletilt
                            }
                        }
                    }
                }
                GroupBox {
                    id: controlPointGroup
                    title: "Control Points"
                    anchors.left: parent.left
                    anchors.right: parent.right
                    ColumnLayout {
                        anchors.left: parent.left
                        anchors.right: parent.right
                        Label {
                            id: angularpositionTitle
                            anchors.left: parent.left
                            anchors.right: parent.right
                            text: "angular Positions (°)"
                            horizontalAlignment: TextInput.AlignHCenter
                        }
                        TextField {
                            id: angularpositionText
                            anchors.left: parent.left
                            anchors.right: parent.right
                            placeholderText:qsTr("values separated by ;")
                            onEditingFinished: {
                                myAnsurPersonalizing.optionAngularPosition = text
                            }
                            Component.onCompleted: text = myAnsurPersonalizing.optionAngularPosition
                            Connections {
                                target: myAnsurPersonalizing
                                onOptionAngularPositionChanged: angularpositionText.text = myAnsurPersonalizing.optionAngularPosition
                            }
                        }
                        RowLayout {
                            anchors.left: parent.left
                            anchors.right: parent.right
                            Layout.fillWidth: true
                            CheckBox {
                                id: optionCenterCheck
                                text: qsTr("at Center")
                                onClicked: myAnsurPersonalizing.optionCenter=checked
                                Component.onCompleted: checked = myAnsurPersonalizing.optionCenter
                                width: parent.width/3
                                Layout.fillWidth: true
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
                                width: parent.width/3
                                Layout.fillWidth: true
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
                                width: parent.width/3
                                Layout.fillWidth: true
                                Connections {
                                    target: myAnsurPersonalizing
                                    onOptionMinMaxDepthChanged: optionMinMaxDepthCheck.checked = myAnsurPersonalizing.optionMinMaxDepth
                                }
                            }
                        }
                    }
                }
            }


            //===== STEP 1 ======
            ColumnLayout {
                id: bodysectiondim
                visible: false
                anchors.left: parent.left
                anchors.right: parent.right
                GroupBox {
                    id: bodydimGroup
                    anchors.right: parent.right
                    anchors.left: parent.left
                    title: "Body Dimensions"
                    ColumnLayout {
                        anchors.left: parent.left
                        anchors.right: parent.right
                        Button {
                            id: newBodyDimButton
                            anchors.left: parent.left
                            anchors.right: parent.right
                            action: newDim
                        }
                        TableView {
                            id: bodydimTableView
                            anchors.left: parent.left
                            anchors.right: parent.right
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
                    anchors.left: parent.left
                    anchors.right: parent.right
                    Layout.fillWidth: true
                    width: parent.width
                    title: "Current Body dimension:"
                    Label {
                        id: bodydimsectionText
                        anchors.left: parent.left
                        anchors.right: parent.right
                        width:parent.width
                        text: "Associated Body Sections:"
                        horizontalAlignment: TextInput.AlignHCenter
                    }
                    ComboTableComponent {
                        id: bodydimsection
//                        title: "Associated Body Sections:"
                        anchors.left: parent.left
                        anchors.right: parent.right
                        width: parent.width
                        implicitTableHeight: 80
                        internalComboList: myAnsurPersonalizing.listBodysection
                        internalTableModel: myAnsurPersonalizing.modelBodysectiondim
                        onAddInTable: myAnsurPersonalizing.addBodySectiondim(bodydimTableView.model.get(bodydimTableView.currentRow), comboItem)
                        onSetCurrentItem: myAnsurPersonalizing.setCurrentBodysectiondim( tableItem)
                        onRemoveCurrentItem: myAnsurPersonalizing.removeBodySectiondim(bodydimTableView.model.get(bodydimTableView.currentRow), tableItem)
                    }
                }
            }

            //===== STEP 2 ======
            ColumnLayout {
                id: bodydeform
                visible: false
                anchors.left: parent.left
                anchors.right: parent.right
                GroupBox {
                    id: bodydeformGroup
                    anchors.left: parent.left
                    anchors.right: parent.right
                    title: "Body Dimenions"
                    ColumnLayout {
                        anchors.left: parent.left
                        anchors.right: parent.right
                        Button {
                            id: loadtargetButton
                            anchors.left: parent.left
                            anchors.right: parent.right
                            //action: newDim

                        }
                    }
                }
            }


            // STEP
            GroupBox {
                id: stepGroup
                title: "STEP"
                anchors.left: parent.left
                anchors.right: parent.right
                Layout.fillWidth: true
                RowLayout {
                    anchors.left: parent.left
                    anchors.right: parent.right
                    Button {
                        id: previousButton
                        text: "Previous"
                        iconSource: "qrc:///icon/arrow-left.png"
                        enabled: false
                        Layout.alignment: Qt.AlignHCenter
                        Layout.fillWidth: true
                        onClicked: {
                            ansurItem.curStep = ansurItem.curStep-1
                            updateStepButton(ansurItem.curStep)
                        }
                    }
                    Button {
                        id: nextButton
                        text: "Next"
                        iconSource: "qrc:///icon/arrow-right.png"
                        Layout.alignment: Qt.AlignHCenter
                        Layout.fillWidth: true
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
