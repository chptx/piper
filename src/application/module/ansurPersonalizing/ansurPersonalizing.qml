import QtQuick 2.3
import QtQuick.Controls 1.2
import QtQuick.Layouts 1.0
import QtQuick.Dialogs 1.0
import QtQuick.Controls.Styles 1.2
//import QtQuick.Controls.Private 1.0
import QtQuick.Dialogs 1.2


import VtkQuick 1.0
import piper.VtkDisplay 1.0

import piper.AnsurPersonalizing 1.0


import "qrc:///qml"

Item {

    PersoSourceTargetDialog {
        id: persoSourceTargetDialog
        //modality: Qt.WindowModal
        //onRejected: myRect.enabled = false
        tablemodel: myAnsurPersonalizing.persoSourceTarget
//        Connections {
//            target: myAnsurPersonalizing
//            onPersoSourceTargetChanged: tablemodel = myAnsurPersonalizing.persoSourceTarget
//        }
    }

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
            step0Rect.visible=true
            step1Rect.visible=false
            step2Rect.visible=false
        }
        else if (curstepvalue===1) {
            step0Rect.visible=false
            step1Rect.visible=true
            step2Rect.visible=false
        }
        else if (curstepvalue===2) {
            step0Rect.visible=false
            step1Rect.visible=false
            step2Rect.visible=true
        }
        // delesctall
        bodysectionTableView.selection.clear()
        //        bodysegment1TableView.selection.clear()
        //        bodysegment2TableView.selection.clear()
        bodydimTableView.selection.clear()
        // set current empty name to reinit display
        //        console.log("reinit display")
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


    property int margin: 2
    SplitView {
        anchors.fill: parent
        orientation: Qt.Horizontal
        Rectangle{
            id: visDisplay
            Layout.minimumWidth : 400
            Layout.fillHeight : true
            Layout.fillWidth : true
            color : "grey"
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


        Item {
            id: myRect
            property int minWidth: 300
            property int minHeight: 100
            property int prefHeight: 150
            property int prefWidth: 480
            property int margin: 5
            Layout.fillWidth : true
            Layout.minimumWidth : minWidth
            Layout.preferredWidth : prefWidth
            Layout.minimumHeight: minHeight
            Layout.preferredHeight: prefHeight
            anchors.margins: margin

            ColumnLayout {
                anchors.fill: parent
                //                anchors.bottom: myRect.bottom
                //                anchors.left: myRect.left
                //                anchors.right: myRect.right


                Item {
                    Layout.fillWidth : true
                    Layout.fillHeight : true

                    Layout.minimumWidth: myRect.minWidth
                    Layout.preferredWidth: myRect.prefWidth
                    Layout.minimumHeight: myRect.height*0.93
                    Layout.preferredHeight: myRect.height*0.93
                    Layout.maximumHeight: myRect.height*0.93
                    anchors.bottom: stepGroup.top

                    //===== STEP 0 ======

                    ColumnLayout {
                        id: step0Rect
                        anchors.fill: parent
                        //spacing: myRect.margin
                        anchors.top: parent.top
                        anchors.bottom: parent.bottom



                        GroupBox {
                            id: bodySectionGroup
                            title: "Body Section"
                            Layout.fillWidth : true
                            Layout.fillHeight : true
                            Layout.minimumWidth: step0Rect.Layout.minimumWidth
                            Layout.preferredWidth: step0Rect.Layout.preferredWidth

                            ColumnLayout {
                                anchors.fill: parent
                                spacing: myRect.margin

                                Button {
                                    id: loadButton
                                    Layout.fillWidth : true
                                    Layout.fillHeight : true
                                    Layout.minimumWidth: bodySectionGroup.Layout.minimumWidth
                                    Layout.preferredWidth: bodySectionGroup.Layout.preferredWidth
                                    Layout.minimumHeight: 10
                                    Layout.preferredHeight: 20
                                    Layout.maximumHeight: 25
                                    action: importAnsurSectionAction
                                    style: buttonStyle
                                }
                                Button {
                                    id: newBodysectionButton
                                    Layout.fillWidth : true
                                    Layout.fillHeight : true
                                    Layout.minimumWidth: bodySectionGroup.Layout.minimumWidth
                                    Layout.minimumHeight: 10
                                    Layout.preferredHeight: 20
                                    Layout.maximumHeight: 25
                                    action: newSection
                                    style: buttonStyle

                                }
                                TableView {
                                    id: bodysectionTableView
                                    Layout.fillWidth : true
                                    Layout.fillHeight : true
                                    Layout.minimumWidth: bodySectionGroup.Layout.preferredWidth
                                    Layout.preferredWidth: bodySectionGroup.Layout.preferredWidth
                                    Layout.minimumHeight: 10
                                    Layout.preferredHeight: 120
                                    Layout.maximumHeight: 150
                                    model: myAnsurPersonalizing.modelBodysection
                                    headerVisible: false
                                    selectionMode: SelectionMode.SingleSelection
                                    TableViewColumn {
                                        role: "NameRole"
                                        title: "Name"
                                        resizable: false
                                    }
                                    onCurrentRowChanged: myAnsurPersonalizing.setCurrentBodysection(model.get(currentRow))
                                    Menu { id: contextMenuBodySection
                                        MenuItem {
                                            action: renameBodysectionAction
                                        }
                                        MenuItem {
                                            action: deleteBodysectionAction
                                        }
                                    }
                                    rowDelegate: Item {
                                        Rectangle {
                                            anchors {
                                                left: parent.left
                                                right: parent.right
                                                verticalCenter: parent.verticalCenter
                                            }//anchors
                                            height: parent.height
                                            color: styleData.selected ? 'lightblue' : 'white'
                                            MouseArea {
                                                anchors.fill: parent
                                                acceptedButtons: Qt.RightButton
                                                propagateComposedEvents: true
                                                onReleased: {
                                                    if (typeof styleData.row === 'number') {
                                                        bodysectionTableView.currentRow = styleData.row
                                                        if (mouse.button === Qt.RightButton) {
                                                            contextMenuBodySection.popup()
                                                        }//if
                                                    }//if
                                                    mouse.accepted = false
                                                }//onReleased
                                            }//MouseArea
                                        }//Rectangle
                                    }//rowDelegate
                                }
                            }
                        }
                        GroupBox {
                            id: currentSectionGroup
                            property double value_axialrot: 0;
                            property double value_tilt: 0;
                            property double value_position: 0;
                            title: "Current Body Section"
                            Layout.fillWidth : true
                            Layout.fillHeight : true
                            Layout.minimumWidth: step0Rect.Layout.minimumWidth
                            Layout.preferredWidth: step0Rect.Layout.preferredWidth
                            ColumnLayout {
                                id: columnSection
                                anchors.fill: parent
                                spacing: myRect.margin
                                RowLayout {
                                    id: rowSkin
                                    Label {
                                        id: skinregionText
                                        Layout.fillWidth : true
                                        Layout.fillHeight : true
                                        Layout.minimumWidth: step0Rect.Layout.minimumWidth/3
                                        Layout.preferredWidth: step0Rect.Layout.preferredWidth/3
                                        Layout.minimumHeight: 10
                                        Layout.preferredHeight: 20
                                        Layout.maximumHeight: 25
                                        text: "Skin region"
                                        fontSizeMode: Text.Fit
                                        minimumPixelSize: 5
                                        font.pixelSize: 13
                                        horizontalAlignment: TextInput.AlignHCenter
                                    }
                                    ComboBox {
                                        id: skinregionCombo
                                        Layout.fillWidth : true
                                        Layout.fillHeight : true
                                        Layout.minimumWidth: step0Rect.Layout.minimumWidth*2/3
                                        Layout.preferredWidth: step0Rect.Layout.preferredWidth*2/3
                                        Layout.minimumHeight: 10
                                        Layout.preferredHeight: 20
                                        Layout.maximumHeight: 25
                                        model: myAnsurPersonalizing.hbmskinentities
                                        Connections {
                                            target: myAnsurPersonalizing
                                            onSkinRegionChanged: {
//                                                if (skinregionCombo.currentIndex !== skinregionCombo.find(myAnsurPersonalizing.skinRegion))
                                                    skinregionCombo.currentIndex = skinregionCombo.find(myAnsurPersonalizing.skinRegion)
                                            }
                                        }
                                        onCurrentIndexChanged: myAnsurPersonalizing.setSkinRegion( skinregionCombo.textAt(skinregionCombo.currentIndex))
                                    }
                                }
                                RowLayout {
                                    id: rowFrame
                                    Label {
                                        id: reframeText
                                        property int occupation: 5
                                        Layout.fillWidth : true
                                        Layout.fillHeight : true
                                        Layout.minimumWidth: step0Rect.Layout.minimumWidth/3
                                        Layout.preferredWidth: step0Rect.Layout.preferredWidth/3
                                        Layout.minimumHeight: 10
                                        Layout.preferredHeight: 20
                                        Layout.maximumHeight: 25
                                        text: "Reference Frame"
                                        fontSizeMode: Text.Fit
                                        minimumPixelSize: 5
                                        font.pixelSize: 13
                                        horizontalAlignment: TextInput.AlignHCenter
                                    }
                                    ComboBox {
                                        id: refframeCombo
                                        Layout.fillWidth : true
                                        Layout.fillHeight : true
                                        Layout.minimumWidth: step0Rect.Layout.minimumWidth*2/3
                                        Layout.preferredWidth: step0Rect.Layout.preferredWidth*2/3
                                        Layout.minimumHeight: 10
                                        Layout.preferredHeight: 20
                                        Layout.maximumHeight: 25
                                        model: myAnsurPersonalizing.hbmframeentities
                                        Connections {
                                            target: myAnsurPersonalizing
                                            onRefFrameChanged: {
//                                                if (refframeCombo.currentIndex !== refframeCombo.find(myAnsurPersonalizing.refFrame))
                                                    refframeCombo.currentIndex = refframeCombo.find(myAnsurPersonalizing.refFrame)
                                            }
                                        }
                                        onCurrentIndexChanged: myAnsurPersonalizing.setRefFrame( refframeCombo.textAt(refframeCombo.currentIndex))
                                    }
                                }
                                Label {
                                    id: bodysegmentText
                                    Layout.fillWidth : true
                                    Layout.fillHeight : true
                                    Layout.minimumWidth: currentSectionGroup.Layout.minimumWidth
                                    Layout.preferredWidth: currentSectionGroup.Layout.preferredWidth
                                    Layout.minimumHeight: 10
                                    Layout.preferredHeight: 20
                                    Layout.maximumHeight: 25
                                    text: "Body Segment Axis"
                                    fontSizeMode: Text.Fit
                                    minimumPixelSize: 5
                                    font.pixelSize: 13
                                    horizontalAlignment: TextInput.AlignHCenter
                                }
                                ComboTableComponent {
                                    id: bodysegment1
                                    Layout.fillWidth : true
                                    Layout.fillHeight : true
                                    Layout.minimumWidth: currentSectionGroup.Layout.minimumWidth
                                    Layout.preferredWidth: currentSectionGroup.Layout.preferredWidth

                                    internalComboList: myAnsurPersonalizing.hbmlandmarks
                                    internalTableModel: myAnsurPersonalizing.lislandmarkprox
                                    onAddInTable: myAnsurPersonalizing.addProxLandBodySection(bodysectionTableView.model.get(bodysectionTableView.currentRow), comboItem)
                                    onSetCurrentItem: myAnsurPersonalizing.updateProxLandmarks( tableItem)
                                    onRemoveCurrentItem: myAnsurPersonalizing.removeProxLandBodySection(bodysectionTableView.model.get(bodysectionTableView.currentRow), tableItem)
                                }
                                ComboTableComponent {
                                    id: bodysegment2
                                    Layout.fillWidth : true
                                    Layout.fillHeight : true
                                    Layout.minimumWidth: currentSectionGroup.Layout.minimumWidth
                                    Layout.preferredWidth: currentSectionGroup.Layout.preferredWidth

                                    internalComboList: myAnsurPersonalizing.hbmlandmarks
                                    internalTableModel: myAnsurPersonalizing.lislandmarkdist
                                    onAddInTable: myAnsurPersonalizing.addDistLandBodySection(bodysectionTableView.model.get(bodysectionTableView.currentRow), comboItem)
                                    onSetCurrentItem: myAnsurPersonalizing.updateDistLandmarks( tableItem)
                                    onRemoveCurrentItem: myAnsurPersonalizing.removeDistLandBodySection(bodysectionTableView.model.get(bodysectionTableView.currentRow), tableItem)
                                }
                                SpinSliderComponent {
                                    id: positionComp
                                    title: "position"
                                    Layout.fillWidth : true
                                    Layout.fillHeight : true
                                    Layout.minimumWidth: currentSectionGroup.Layout.minimumWidth
                                    Layout.preferredWidth: currentSectionGroup.Layout.preferredWidth
                                    incValue: 0.1
                                    maxValue: 1
                                    minValue: 0
                                    decimals: 1
                                    valueComponent: currentSectionGroup.value_position
                                    onValueComponentChanged: {
                                        currentSectionGroup.value_position = positionComp.valueComponent
                                        myAnsurPersonalizing.setPosition( positionComp.valueComponent)
                                    }
                                    Connections {
                                        target: myAnsurPersonalizing
                                        onPositionChanged: currentSectionGroup.value_position = myAnsurPersonalizing.position
                                    }
                                }
                                SpinSliderComponent {
                                    id: rotationComp
                                    title: "Rotation / normal section (-180° <-> 180°)"
                                    Layout.fillWidth : true
                                    Layout.fillHeight : true
                                    Layout.minimumWidth: currentSectionGroup.Layout.minimumWidth
                                    Layout.preferredWidth: currentSectionGroup.Layout.preferredWidth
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
                                    Layout.fillWidth : true
                                    Layout.fillHeight : true
                                    Layout.minimumWidth: currentSectionGroup.Layout.minimumWidth
                                    Layout.preferredWidth: currentSectionGroup.Layout.preferredWidth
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
                            Layout.fillWidth : true
                            Layout.fillHeight : true
                            anchors.top: cpColumn.top
                            anchors.bottom: cpColumn.bottom
                            Layout.minimumWidth: step0Rect.Layout.minimumWidth
                            Layout.preferredWidth: step0Rect.Layout.preferredWidth
                            ColumnLayout {
                                id: cpColumn
                                anchors.fill: parent
                                Label {
                                    id: angularpositionTitle
                                    Layout.fillWidth : true
                                    Layout.fillHeight : true
                                    Layout.minimumWidth: controlPointGroup.Layout.minimumWidth
                                    Layout.preferredWidth: controlPointGroup.Layout.preferredWidth
                                    Layout.minimumHeight: 15
                                    Layout.preferredHeight: 20
                                    Layout.maximumHeight: 25
                                    text: "angular Positions (°)"
                                    fontSizeMode: Text.Fit
                                    minimumPixelSize: 5
                                    font.pixelSize: 13
                                    horizontalAlignment: TextInput.AlignHCenter
                                }
                                TextField {
                                    id: angularpositionText
                                    property int occupation: 1
                                    Layout.fillWidth : true
                                    Layout.fillHeight : true
                                    Layout.minimumWidth: controlPointGroup.Layout.minimumWidth
                                    Layout.preferredWidth: controlPointGroup.Layout.preferredWidth
                                    Layout.minimumHeight: 15
                                    Layout.preferredHeight: 20
                                    Layout.maximumHeight: 25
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
                                    //anchors.fill: parent
                                    CheckBox {
                                        id: optionCenterCheck

                                        Layout.fillWidth : true
                                        Layout.fillHeight : true
                                        Layout.minimumWidth: step0Rect.Layout.minimumWidth/3
                                        Layout.preferredWidth: step0Rect.Layout.preferredWidth/3
                                        Layout.minimumHeight: 15
                                        Layout.preferredHeight: 20
                                        Layout.maximumHeight: 25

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

                                        Layout.fillWidth : true
                                        Layout.fillHeight : true
                                        Layout.minimumWidth: step0Rect.Layout.minimumWidth/3
                                        Layout.preferredWidth: step0Rect.Layout.preferredWidth/3
                                        Layout.minimumHeight: 15
                                        Layout.preferredHeight: 20
                                        Layout.maximumHeight: 25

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

                                        Layout.fillWidth : true
                                        Layout.fillHeight : true
                                        Layout.minimumWidth: step0Rect.Layout.minimumWidth/3
                                        Layout.preferredWidth: step0Rect.Layout.preferredWidth/3
                                        Layout.minimumHeight: 15
                                        Layout.preferredHeight: 20
                                        Layout.maximumHeight: 25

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
                        }
                    }


                    //===== STEP 1 ======
                    ColumnLayout {
                        id: step1Rect
                        anchors.right: parent.right
                        anchors.left: parent.left
                        Layout.alignment: Qt.AlignTop | Qt.AlignHCenter
                        Layout.fillHeight: true
                        visible: false


                        GroupBox {
                            id: bodydimGroup
                            Layout.fillWidth : true
                            Layout.fillHeight : true
                            Layout.minimumWidth: step1Rect.Layout.minimumWidth
                            Layout.preferredWidth: step1Rect.Layout.preferredWidth
                            title: "Body Dimensions"
                            anchors.top: step1Rect.top

                            ColumnLayout {
                                anchors.fill: parent
                                spacing: myRect.margin
                                Button {
                                    id: newBodyDimButton
                                    Layout.fillWidth : true
                                    Layout.fillHeight : true
                                    Layout.minimumWidth: bodydimGroup.Layout.minimumWidth
                                    Layout.preferredWidth: bodydimGroup.Layout.preferredWidth

                                    action: newDim
                                    style: buttonStyle
                                }
                                TableView {
                                    id: bodydimTableView
                                    Layout.fillWidth : true
                                    Layout.fillHeight : true
                                    Layout.minimumWidth: bodydimGroup.Layout.preferredWidth
                                    Layout.preferredWidth: bodydimGroup.Layout.preferredWidth

                                    height: 150
                                    model: myAnsurPersonalizing.modelBodydim
                                    headerVisible: true
                                    selectionMode: SelectionMode.SingleSelection
                                    TableViewColumn {
                                        role: "NameRole"
                                        title: "Name"
                                        movable: false
                                        resizable: true
                                    }
                                    TableViewColumn {
                                        role:"TypeRole"
                                        title: "Type"
                                        resizable: true
                                        movable: false
                                        delegate: Item {
                                            ComboBox {
                                                id: typeCombo
//                                                anchors.verticalCenter: parent.verticalCenter
                                                anchors.fill:parent
                                                model: ListModel {
                                                    ListElement {  text: "CIRC" }
                                                    ListElement {  text: "WIDTH" }
                                                    ListElement {  text: "BREADTH"  }
                                                }
                                                onCurrentIndexChanged: myAnsurPersonalizing.setBodydimType(bodydimTableView.model.get(currentRow),  typeCombo.textAt(typeCombo.currentIndex))
                                            }
                                        }
                                    }

//                                    Menu { id: contextMenuBodyDim
//                                        MenuItem {
//                                            action: renameBodysdimAction
//                                        }
//                                        MenuItem {
//                                            action: deleteBodydimAction
//                                        }
//                                    }
//                                    rowDelegate: Item {
//                                        Rectangle {
//                                            anchors {
//                                                left: parent.left
//                                                right: parent.right
//                                                verticalCenter: parent.verticalCenter
//                                            }//anchors
//                                            height: parent.height
//                                            color: styleData.selected ? 'lightblue' : 'white'
//                                            MouseArea {
//                                                anchors.fill: parent
//                                                acceptedButtons: Qt.RightButton
//                                                propagateComposedEvents: true
//                                                onReleased: {
//                                                    if (typeof styleData.row === 'number') {
//                                                        bodydimTableView.currentRow = styleData.row
//                                                        if (mouse.button === Qt.RightButton) {
//                                                            contextMenuBodyDim.popup()
//                                                        }//if
//                                                    }//if
//                                                    mouse.accepted = false
//                                                }//onReleased
//                                            }//MouseArea
//                                        }//Rectangle
//                                    }//rowDelegate
                                    onCurrentRowChanged: myAnsurPersonalizing.setCurrentBodydim(model.get(currentRow))
                                }
                            }
                        }

                        GroupBox {
                            id:bodydimsectionass
                            Layout.fillWidth : true
                            Layout.fillHeight : true
                            Layout.minimumWidth: step1Rect.Layout.minimumWidth
                            Layout.preferredWidth: step1Rect.Layout.preferredWidth

                            title: "Current Body dimension:"
                            ColumnLayout {
                                anchors.fill: parent
                                spacing: myRect.margin
                                Label {
                                    id: bodydimsectionText
                                    Layout.fillWidth : true
                                    Layout.fillHeight : true
                                    Layout.minimumWidth: bodydimsectionass.Layout.minimumWidth
                                    Layout.preferredWidth: bodydimsectionass.Layout.preferredWidth
                                    width: 17
                                    //                                    Layout.minimumHeight: 15
                                    //                                    Layout.preferredHeight: 20
                                    //                                    Layout.maximumHeight: 25
                                    text: "Associated Body Sections:"
                                    fontSizeMode: Text.Fit
                                    minimumPixelSize: 5
                                    font.pixelSize: 13
                                    horizontalAlignment: TextInput.AlignHCenter
                                }
                                ComboTableComponent {
                                    id: bodydimsection
                                    Layout.fillWidth : true
                                    Layout.fillHeight : true
                                    Layout.minimumWidth: bodydimsectionass.Layout.minimumWidth
                                    Layout.preferredWidth: bodydimsectionass.Layout.preferredWidth

                                    internalComboList: myAnsurPersonalizing.listBodysection
                                    internalTableModel: myAnsurPersonalizing.modelBodysectiondim
                                    onAddInTable: myAnsurPersonalizing.addBodySectiondim(bodydimTableView.model.get(bodydimTableView.currentRow), comboItem)
                                    onSetCurrentItem: myAnsurPersonalizing.setCurrentBodysectiondim( tableItem)
                                    onRemoveCurrentItem: myAnsurPersonalizing.removeBodySectiondim(bodydimTableView.model.get(bodydimTableView.currentRow), tableItem)
                                }
                            }
                        }
                        Button {
                            id: sourcebodydimButton
                            Layout.fillWidth : true
                            Layout.fillHeight : true
                            Layout.minimumWidth: step1Rect.Layout.minimumWidth
                            Layout.minimumHeight: 10
                            Layout.preferredHeight: 20
                            Layout.maximumHeight: 25
                            action: showtablesourcetargetDim
                            style: buttonStyle

                        }

                    }


                    //===== STEP 2 ======
                    ColumnLayout {
                        id: step2Rect
                        anchors.top: myRect.top
                        visible: false
                        Layout.fillWidth : true
                        Layout.minimumWidth: myRect.minWidth
                        Layout.preferredWidth: myRect.prefWidth
                        GroupBox {
                            id: bodydeformGroup
                            Layout.fillWidth : true
                            Layout.fillHeight : true
                            Layout.minimumWidth: step2Rect.Layout.minimumWidth
                            Layout.preferredWidth: step2Rect.Layout.preferredWidth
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

                }



                // STEP
                GroupBox {
                    id: stepGroup
                    title: "STEP"
                    Layout.fillWidth : true
                    Layout.minimumWidth: myRect.minWidth
                    Layout.preferredWidth: myRect.prefWidth
                    Layout.minimumHeight: myRect.height*0.07
                    Layout.preferredHeight: myRect.height*0.07
                    Layout.maximumHeight: myRect.height*0.07

                    //                            anchors.top: cpColumn.top
                    anchors.bottom: myRect.bottom

                    RowLayout {
                        anchors.fill: parent
                        Layout.minimumWidth: myRect.minWidth
                        Layout.preferredWidth: myRect.prefWidth
                        Button {
                            id: previousButton
                            text: "Previous"
                            iconSource: "qrc:///icon/arrow-left.png"
                            enabled: false
                            Layout.alignment: Qt.AlignHCenter
                            width: stepGroup.width/2
                            Layout.fillWidth: true
                            Layout.fillHeight: true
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
                            width: stepGroup.width/2
                            Layout.fillWidth: true
                            Layout.fillHeight: true
                            onClicked: {
                                ansurItem.curStep = ansurItem.curStep+1
                                updateStepButton(ansurItem.curStep)
                            }
                        }
                    }
                }

            }
        }
    }

    Action {
        id: importAnsurSectionAction
        text: qsTr("Load Body Sections")
        onTriggered: {
            openBodySectionDialog.open()
        }
    }
    Action {
        id: newSection
        text: qsTr("Add New Body Section")
        onTriggered:
            nameDialog.open()
    }
    Action {
        id: deleteBodysectionAction
        text: qsTr("Delete")
        onTriggered: {
            myAnsurPersonalizing.deleteBodysection(myAnsurPersonalizing.modelBodysection.get( bodysectionTableView.currentRow))
        }
    }
    Action {
        id: renameBodysectionAction
        text: qsTr("Rename")
        onTriggered: {
            myRest.enabled = true
            renameDialog.open()
        }
    }
    Action {
        id: newDim
        text: qsTr("Add New Dimension")
        //        onTriggered:
        //            openBodysectionDialog.open()
    }
    Action {
        id: showtablesourcetargetDim
        text: qsTr("Dimension value on current HBM")
        onTriggered: {
            myAnsurPersonalizing.initPersoSourceTarget()
            persoSourceTargetDialog.open()
        }
    }
    FileDialog {
        id: openBodySectionDialog
        title: qsTr("open Body Section file")
        onAccepted: myAnsurPersonalizing.importAnsurSection(openBodySectionDialog.fileUrl)
    }
    Dialog {
        id: nameDialog
        title: qsTr("Name of the new Body Section")
        standardButtons: StandardButton.Ok | StandardButton.Cancel
        property bool spy
        onAccepted: {
            spy = myAnsurPersonalizing.newBodysection(modelname.text)
            modelname.text=""
            if (!(spy))
                warningDialog.open()
        }
        TextField {
            id: modelname
            Layout.fillWidth: true
            anchors.left: parent.left
            anchors.right: parent.right
            focus: true
            text: ""
        }
        Component.onCompleted: {
            width=500;
            modelname.test=""
        }
    }
    Dialog {
        id: renameDialog
        title: qsTr("New name of the Body Section")
        standardButtons: StandardButton.Ok | StandardButton.Cancel
        property bool spy
        onAccepted: {
            spy = myAnsurPersonalizing.renameBodysection(myAnsurPersonalizing.modelBodysection.get( bodysectionTableView.currentRow), modelrename.text)
            modelrename.text=""
            if (!(spy))
                warningDialog.open()
        }
        TextField {
            id: modelrename
            Layout.fillWidth: true
            anchors.left: parent.left
            anchors.right: parent.right
            focus: true
            text: ""
        }
        Component.onCompleted: {
            width=500;
            modelrename.test=""
        }
    }
    MessageDialog {
        id: warningDialog
        title: "WARNING:"
        icon: StandardIcon.Warning
        text: "This Body section name already exist."
        standardButtons: StandardButton.Ok
    }

    // Style
    property Component buttonStyle: ButtonStyle {
        label: Text {
            renderType: Text.NativeRendering
            verticalAlignment: Text.AlignVCenter
            horizontalAlignment: Text.AlignHCenter
            fontSizeMode: Text.Fit
            minimumPixelSize: 5
            font.pixelSize: 20
            text: control.action.text
        }
    }
    //    property Component checkboxStyle: CheckBoxStyle {
    //        label: Text {
    //            renderType: Text.NativeRendering
    //            verticalAlignment: Text.AlignVCenter
    //            horizontalAlignment: Text.AlignHCenter
    //            fontSizeMode: Text.Fit
    //            minimumPixelSize: 5
    //            font.pixelSize: 20
    //            text: control.action.text
    //        }
    //    }
}
