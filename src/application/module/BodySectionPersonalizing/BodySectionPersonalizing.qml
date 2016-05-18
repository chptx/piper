import QtQuick 2.3
import QtQuick.Controls 1.2
import QtQuick.Layouts 1.0
import QtQuick.Dialogs 1.0
import QtQuick.Controls.Styles 1.2
//import QtQuick.Controls.Private 1.0
import QtQuick.Dialogs 1.2


import VtkQuick 1.0
import piper.VtkDisplay 1.0

import piper.BodySectionPersonalizing 1.0


import "qrc:///qml"

Item {

    PersoSourceTargetDialog {
        id: persoSourceTargetDialog
        tablemodel: myBodySectionPersonalizing.persoSourceTarget
    }

    function updateStepButton( curstepvalue) {
        var minstep=0;
        var maxstep=root.maxStep;
        if (curstepvalue === root.maxStep)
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
        //reset step0
        myBodySectionPersonalizing.setCurrentBodysection("")
        bodysectionTableView.selection.clear()
        bodysectionTableView.currentRow = -1
        // reset step1
        myBodySectionPersonalizing.setCurrentBodydim("")
        bodydimTableView.selection.clear()
        bodydimTableView.currentRow = -1
        //reset display
        myBodySectionPersonalizing.updateBodysectionDisplay()
    }


    property int curStep: 0
    property int maxStep: 2

    id: root

    BodySectionPersonalizing {
        id: myBodySectionPersonalizing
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
                id: myRenderWindow
                objectName : "myRenderWindow"
                anchors.fill : parent
                Component.onCompleted : {
                    myDisplayWindow.frameBuffer = Qt.binding(function(){ return myRenderWindow })
                    //                    myDisplay.initialize()
                    //                    myDisplay.loadContextData()
                    //                    myDisplay.display()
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
                                    action: importBodySectionAction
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
                                    model: myBodySectionPersonalizing.modelBodysection
                                    headerVisible: false
                                    selectionMode: SelectionMode.SingleSelection
                                    TableViewColumn {
                                        role: "NameRole"
                                        title: "Name"
                                        resizable: false
                                    }
                                    onCurrentRowChanged: {
                                        if (currentRow > -1)
                                            myBodySectionPersonalizing.setCurrentBodysection(model.get(currentRow))
                                    }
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
                                        model: myBodySectionPersonalizing.hbmskinentities
                                        Connections {
                                            target: myBodySectionPersonalizing
                                            onSkinRegionChanged: {
                                                console.log("skin region updated changed")
                                                //                                                if (skinregionCombo.currentIndex !== skinregionCombo.find(myBodySectionPersonalizing.skinRegion))
                                                skinregionCombo.currentIndex = skinregionCombo.find(myBodySectionPersonalizing.skinRegion)
                                            }
                                        }
                                        onCurrentIndexChanged: myBodySectionPersonalizing.setSkinRegion( skinregionCombo.textAt(skinregionCombo.currentIndex))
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
                                        model: myBodySectionPersonalizing.hbmframeentities
                                        Connections {
                                            target: myBodySectionPersonalizing
                                            onRefFrameChanged: {
//                                                if (refframeCombo.currentIndex !== refframeCombo.find(myBodySectionPersonalizing.refFrame))
                                                    refframeCombo.currentIndex = refframeCombo.find(myBodySectionPersonalizing.refFrame)
                                            }
                                        }
                                        onCurrentIndexChanged: myBodySectionPersonalizing.setRefFrame( refframeCombo.textAt(refframeCombo.currentIndex))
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

                                    internalComboList: myBodySectionPersonalizing.hbmlandmarks
                                    internalTableModel: myBodySectionPersonalizing.lislandmarkprox
                                    onAddInTable: myBodySectionPersonalizing.addProxLandBodySection(bodysectionTableView.model.get(bodysectionTableView.currentRow), comboItem)
                                    onSetCurrentItem: myBodySectionPersonalizing.updateProxLandmarks( tableItem)
                                    onRemoveCurrentItem: myBodySectionPersonalizing.removeProxLandBodySection(bodysectionTableView.model.get(bodysectionTableView.currentRow), tableItem)
                                }
                                ComboTableComponent {
                                    id: bodysegment2
                                    Layout.fillWidth : true
                                    Layout.fillHeight : true
                                    Layout.minimumWidth: currentSectionGroup.Layout.minimumWidth
                                    Layout.preferredWidth: currentSectionGroup.Layout.preferredWidth

                                    internalComboList: myBodySectionPersonalizing.hbmlandmarks
                                    internalTableModel: myBodySectionPersonalizing.lislandmarkdist
                                    onAddInTable: myBodySectionPersonalizing.addDistLandBodySection(bodysectionTableView.model.get(bodysectionTableView.currentRow), comboItem)
                                    onSetCurrentItem: myBodySectionPersonalizing.updateDistLandmarks( tableItem)
                                    onRemoveCurrentItem: myBodySectionPersonalizing.removeDistLandBodySection(bodysectionTableView.model.get(bodysectionTableView.currentRow), tableItem)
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
                                        myBodySectionPersonalizing.setPosition( positionComp.valueComponent)
                                    }
                                    Connections {
                                        target: myBodySectionPersonalizing
                                        onPositionChanged: currentSectionGroup.value_position = myBodySectionPersonalizing.position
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
                                        myBodySectionPersonalizing.setAnglerotationaxe( valueComponent)
                                    }
                                    Connections {
                                        target: myBodySectionPersonalizing
                                        onAnglerotationaxeChanged: currentSectionGroup.value_axialrot = myBodySectionPersonalizing.anglerotationaxe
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
                                        myBodySectionPersonalizing.setAngletilt( valueComponent)
                                    }
                                    Connections {
                                        target: myBodySectionPersonalizing
                                        onAngletiltChanged: currentSectionGroup.value_tilt = myBodySectionPersonalizing.angletilt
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
                                        myBodySectionPersonalizing.optionAngularPosition = text
                                    }
                                    Component.onCompleted: text = myBodySectionPersonalizing.optionAngularPosition
                                    Connections {
                                        target: myBodySectionPersonalizing
                                        onOptionAngularPositionChanged: angularpositionText.text = myBodySectionPersonalizing.optionAngularPosition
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
                                        onClicked: myBodySectionPersonalizing.optionCenter=checked
                                        Component.onCompleted: checked = myBodySectionPersonalizing.optionCenter
                                        Connections {
                                            target: myBodySectionPersonalizing
                                            onOptionCenterChanged: optionCenterCheck.checked = myBodySectionPersonalizing.optionCenter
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
                                        onClicked: myBodySectionPersonalizing.optionMinMaxWidth=checked
                                        Component.onCompleted: checked = myBodySectionPersonalizing.optionMinMaxWidth
                                        Connections {
                                            target: myBodySectionPersonalizing
                                            onOptionMinMaxWidthChanged: optionMinMaxWidthCheck.checked = myBodySectionPersonalizing.optionMinMaxWidth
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
                                        onClicked: myBodySectionPersonalizing.optionMinMaxDepth=checked
                                        Component.onCompleted: checked = myBodySectionPersonalizing.optionMinMaxDepth
                                        Connections {
                                            target: myBodySectionPersonalizing
                                            onOptionMinMaxDepthChanged: optionMinMaxDepthCheck.checked = myBodySectionPersonalizing.optionMinMaxDepth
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
                                    model: myBodySectionPersonalizing.modelBodydim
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
                                                onCurrentIndexChanged: {
                                                    if (bodydimTableView.currentRow > -1) {
                                                        myBodySectionPersonalizing.setBodydimType(bodydimTableView.model.get(bodydimTableView.currentRow),  typeCombo.textAt(typeCombo.currentIndex))
                                                    }
                                                }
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
                                    onCurrentRowChanged: {
                                        if (currentRow > -1)
                                            myBodySectionPersonalizing.setCurrentBodydim(model.get(currentRow))
                                    }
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

                                    internalComboList: myBodySectionPersonalizing.listBodysection
                                    internalTableModel: myBodySectionPersonalizing.modelBodysectiondim
                                    onAddInTable: myBodySectionPersonalizing.addBodySectiondim(bodydimTableView.model.get(bodydimTableView.currentRow), comboItem)
                                    onSetCurrentItem: myBodySectionPersonalizing.setCurrentBodysectiondim( tableItem)
                                    onRemoveCurrentItem: myBodySectionPersonalizing.removeBodySectiondim(bodydimTableView.model.get(bodydimTableView.currentRow), tableItem)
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
                                    action: loadtargetAction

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
                                root.curStep = root.curStep-1
                                updateStepButton(root.curStep)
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
                                root.curStep = root.curStep+1
                                updateStepButton(root.curStep)
                            }
                        }
                    }
                }

            }
        }
    }




    Action {
        id: importBodySectionAction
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
            myBodySectionPersonalizing.deleteBodysection(myBodySectionPersonalizing.modelBodysection.get( bodysectionTableView.currentRow))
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
            myBodySectionPersonalizing.initPersoSourceTarget()
            persoSourceTargetDialog.open()
        }
    }
    Action {
        id: loadtargetAction
        text: qsTr("Load Anthropometric Dimension Target")
        onTriggered: {
            console.log("click!!")
            myBodySectionPersonalizing.loadTargets()
        }
    }
    FileDialog {
        id: openBodySectionDialog
        title: qsTr("open Body Section file")
        onAccepted: myBodySectionPersonalizing.importBodySection(openBodySectionDialog.fileUrl)
    }
    Dialog {
        id: nameDialog
        title: qsTr("Name of the new Body Section")
        standardButtons: StandardButton.Ok | StandardButton.Cancel
        property bool spy
        onAccepted: {
            spy = myBodySectionPersonalizing.newBodysection(modelname.text)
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
            spy = myBodySectionPersonalizing.renameBodysection(myBodySectionPersonalizing.modelBodysection.get( bodysectionTableView.currentRow), modelrename.text)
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

}
