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
import Piper 1.0


import "qrc:///qml"

Item {
    property int curStep: 0
    property int maxStep: 2

    id: root

    BodySectionPersonalizing {
        id: myBodySectionPersonalizing
    }

    Connections {
        target: myBodySectionPersonalizing
        onModelChanged: {
            console.log("myBodySectionPersonalizing onModelChanged signal")
            myModelValidator.open()
        }
    }


//    Component.onCompleted : {
//        myBodySectionPersonalizing.init()

//    }



    PersoSourceTargetDialog {
        id: persoSourceTargetDialog
        tablemodel: myBodySectionPersonalizing.persoSourceTarget
        showtarget: false
        onTargetValueChanged: {
//            console.log("onTargetValueChanged")
            myBodySectionPersonalizing.setNewTargetValue( myBodySectionPersonalizing.persoSourceTarget.getDimName(section), newvalue)
//            myBodySectionPersonalizing.initPersoSourceTarget()
        }
        onSetCurrentItem: {
            if (row > -1)
                myBodySectionPersonalizing.setCurrentBodysectiondim(myBodySectionPersonalizing.persoSourceTarget.getSectionName(row))
            else deselectAllBodydim()
        }
        onRejected: {
//            console.log("onRejected")
            deselectAllBodydim()
        }
        onVisibleChanged: {
            if (visible) {
                //                console.log("onVisibleChanged")
                myBodySectionPersonalizing.initPersoSourceTarget()
            }
            deselectAllBodydim()
        }
    }

    Listmodeldimensiontype {
        id: mylistetype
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
        // reset step1
        bodydimTableView.deselectAllBodydim()
        //reset step0
        bodysectionTableView.deselectAllBodysection()
        //reset display
        myBodySectionPersonalizing.updateBodysectionDisplay()
    }




//    Component.onCompleted: myBodySectionPersonalizing.init()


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
                    myDisplayWindow.initialize();
                    myBodySectionPersonalizing.init()
//                    myDisplayWindow.loadContextData();
//                    myDisplayWindow.Refresh();
                }
            }

        }



        Item {
            id: itemcolumn
            Layout.minimumWidth : 320
            Layout.fillHeight : true
            Layout.fillWidth : true
            anchors.top: root.top
            anchors.bottom: root.bottom
            ScrollView {
                horizontalScrollBarPolicy : Qt.ScrollBarAlwaysOff
                Layout.fillWidth : true
                Layout.fillHeight : true
                anchors.fill: parent
                ColumnLayout {
                    id: columnModule
                    width: itemcolumn.width -15
                    //height: itemcolumn.height
                    //===== STEP 0 ======
                    ColumnLayout {
                        id: step0Rect
                        anchors.fill : parent
                        ColumnLayout {
                            anchors.fill: parent

                            GroupBox {
                                id: bodySectionGroup
                                title: "Body Section"
                                Layout.fillWidth : true
                                Layout.fillHeight : true
                                Layout.minimumWidth: step0Rect.Layout.minimumWidth
                                Layout.preferredWidth: step0Rect.Layout.preferredWidth

                                ColumnLayout {
                                    anchors.fill: parent
                                    spacing: 0

                                    Button {
                                        id: loadButton
                                        Layout.fillWidth : true
                                        Layout.fillHeight : true
                                        Layout.minimumWidth: bodySectionGroup.Layout.minimumWidth
                                        Layout.preferredWidth: bodySectionGroup.Layout.preferredWidth
                                        action: importBodySectionAction
                                    }
                                    Button {
                                        id: newBodysectionButton
                                        Layout.fillWidth : true
                                        Layout.fillHeight : true
                                        Layout.minimumWidth: bodySectionGroup.Layout.minimumWidth
                                        action: newSection

                                    }
                                    TableView {
                                        id: bodysectionTableView
                                        Layout.fillWidth : true
                                        Layout.fillHeight : true
                                        Layout.minimumWidth: bodySectionGroup.Layout.preferredWidth
                                        Layout.preferredWidth: bodySectionGroup.Layout.preferredWidth
                                        model: myBodySectionPersonalizing.modelBodysection
                                        headerVisible: false
                                        selectionMode: SelectionMode.SingleSelection

                                        function deselectAllBodysection() {
                                            console.log("deselectAllBodysection")
                                            myBodySectionPersonalizing.setCurrentBodysection("")
                                            bodysectionTableView.currentRow=-1
                                            bodysectionTableView.selection.clear()
                                            currentSectionGroup.enabled=false
                                            controlPointGroup.false=false
                                        }

                                        TableViewColumn {
                                            role: "NameRole"
                                            title: "Name"
                                            resizable: false
                                        }
                                        onCurrentRowChanged: {
                                            if (currentRow > -1) {
                                                myBodySectionPersonalizing.setCurrentBodysection(model.get(currentRow))
                                                bodysegment1.clear()
                                                bodysegment2.clear()
                                                currentSectionGroup.enabled=true
                                                controlPointGroup.enabled=true
                                            }
                                            else {
                                                bodysectionTableView.deselectAllBodysection()
                                            }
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
                                enabled: false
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
                                    spacing: 0
                                    RowLayout {
                                        id: rowSkin
                                        Layout.fillWidth : true
                                        Label {
                                            id: skinregionText
                                            Layout.fillWidth : true
                                            Layout.fillHeight : true
                                            text: "Skin region"
                                            horizontalAlignment: TextInput.AlignHCenter
                                        }
                                        ComboTableComponent {
                                            id: skinregionComboTable
                                            Layout.fillWidth : true
                                            Layout.fillHeight : true
                                            implicitTableHeight: 60

                                            internalComboList: myBodySectionPersonalizing.hbmskinentities
                                            internalTableModel: myBodySectionPersonalizing.skinRegion
                                            onAddInTable: {
                                                if (bodysectionTableView.currentRow > -1)
                                                    myBodySectionPersonalizing.setSkinRegion(bodysectionTableView.model.get(bodysectionTableView.currentRow), comboItem)
                                            }
                                            onSetCurrentItem: {
//                                                if (bodysectionTableView.currentRow > -1)
//                                                    myBodySectionPersonalizing.updateSkinregion( tableItem)
                                            }
                                            onRemoveCurrentItem: {
                                                if (bodysectionTableView.currentRow > -1)
                                                    myBodySectionPersonalizing.removeskinregion(bodysectionTableView.model.get(bodysectionTableView.currentRow), tableItem)
                                            }
                                        }
                                    }
                                    RowLayout {
                                        id: rowFrame
                                        Label {
                                            id: reframeText
//                                            Layout.fillWidth : true
                                            Layout.fillHeight : true
                                            width: parent.width*0.4
//                                            Layout.minimumWidth: step0Rect.Layout.minimumWidth/3
//                                            Layout.preferredWidth: step0Rect.Layout.preferredWidth/3
                                            text: "Reference Frame"
                                            horizontalAlignment: TextInput.AlignHCenter
                                        }
                                        ComboBox {
                                            id: refframeCombo
                                            Layout.fillWidth : true
                                            Layout.fillHeight : true
                                            width: parent.width*0.6
//                                            Layout.minimumWidth: step0Rect.Layout.minimumWidth*2/3
//                                            Layout.preferredWidth: step0Rect.Layout.preferredWidth*2/3
                                            model: myBodySectionPersonalizing.hbmframeentities
                                            Connections {
                                                target: myBodySectionPersonalizing
                                                onRefFrameChanged: refframeCombo.currentIndex = refframeCombo.find(myBodySectionPersonalizing.refFrame)
                                            }
                                            onCurrentIndexChanged: {
                                                if (refframeCombo.currentIndex>-1)
                                                    myBodySectionPersonalizing.setRefFrame( refframeCombo.textAt(refframeCombo.currentIndex))
                                            }
                                        }
                                    }
                                    Label {
                                        id: bodysegmentText
                                        Layout.fillWidth : true
                                        Layout.fillHeight : true
                                        Layout.minimumWidth: currentSectionGroup.Layout.minimumWidth
                                        Layout.preferredWidth: currentSectionGroup.Layout.preferredWidth
                                        text: "Body Segment Axis"
                                        horizontalAlignment: TextInput.AlignHCenter
                                    }
                                    ComboTableComponent {
                                        id: bodysegment1
                                        Layout.fillWidth : true
                                        Layout.fillHeight : true
                                        Layout.minimumWidth: currentSectionGroup.Layout.minimumWidth
                                        Layout.preferredWidth: currentSectionGroup.Layout.preferredWidth
                                        implicitTableHeight: 60

                                        internalComboList: myBodySectionPersonalizing.hbmlandmarks
                                        internalTableModel: myBodySectionPersonalizing.lislandmarkprox
                                        onAddInTable: {
                                            if (bodysectionTableView.currentRow > -1)
                                                myBodySectionPersonalizing.setProxLandmark(bodysectionTableView.model.get(bodysectionTableView.currentRow), comboItem)
                                        }
                                        onSetCurrentItem: {
                                            if (bodysectionTableView.currentRow > -1)
                                                myBodySectionPersonalizing.updateProxLandmarks( tableItem)
                                        }
                                        onRemoveCurrentItem: {
                                            if (bodysectionTableView.currentRow > -1)
                                                myBodySectionPersonalizing.removeProxLandBodySection(bodysectionTableView.model.get(bodysectionTableView.currentRow), tableItem)
                                        }
                                    }
                                    ComboTableComponent {
                                        id: bodysegment2
                                        Layout.fillWidth : true
                                        Layout.fillHeight : true
                                        Layout.minimumWidth: currentSectionGroup.Layout.minimumWidth
                                        Layout.preferredWidth: currentSectionGroup.Layout.preferredWidth
                                        implicitTableHeight: 60

                                        internalComboList: myBodySectionPersonalizing.hbmlandmarks
                                        internalTableModel: myBodySectionPersonalizing.lislandmarkdist
                                        onAddInTable: {
                                            if (bodysectionTableView.currentRow > -1)
                                                myBodySectionPersonalizing.setDistLandmark(bodysectionTableView.model.get(bodysectionTableView.currentRow), comboItem)
                                        }
                                        onSetCurrentItem: {
                                            if (bodysectionTableView.currentRow > -1)
                                                myBodySectionPersonalizing.updateDistLandmarks( tableItem)
                                        }
                                        onRemoveCurrentItem: {
                                            if (bodysectionTableView.currentRow > -1)
                                                myBodySectionPersonalizing.removeDistLandBodySection(bodysectionTableView.model.get(bodysectionTableView.currentRow), tableItem)
                                        }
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
                                        decimals: 2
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
                                enabled: false
                                title: "Control Points"
                                Layout.fillWidth : true
                                Layout.fillHeight : true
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
                                        text: "angular Positions (°)"
                                        horizontalAlignment: TextInput.AlignHCenter
                                    }
                                    TextField {
                                        id: angularpositionText
                                        Layout.fillWidth : true
                                        Layout.fillHeight : true
                                        Layout.minimumWidth: controlPointGroup.Layout.minimumWidth
                                        Layout.preferredWidth: controlPointGroup.Layout.preferredWidth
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
                                        width: parent.width
                                        CheckBox {
                                            id: optionCenterCheck

                                            Layout.fillWidth : true
                                            Layout.fillHeight : true
                                            width: parent.width/5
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
                                            width: parent.width*2/5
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
                                            width: parent.width*2/5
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
                    }

                    //===== STEP 1 ======
                    ColumnLayout {
                        id: step1Rect
                        Layout.fillWidth : true
                        visible: false


                        GroupBox {
                            id: bodydimGroup
                            Layout.fillWidth : true
                            Layout.fillHeight : true
                            Layout.minimumWidth: step1Rect.Layout.minimumWidth
                            Layout.preferredWidth: step1Rect.Layout.preferredWidth
                            title: "Body Dimensions"

                            ColumnLayout {
                                anchors.fill: parent
                                spacing: 0
                                Button {
                                    id: newBodyDimButton
                                    Layout.fillWidth : true
                                    Layout.fillHeight : true
                                    Layout.minimumWidth: bodydimGroup.Layout.minimumWidth
                                    Layout.preferredWidth: bodydimGroup.Layout.preferredWidth
                                    action: newDim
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

                                    function deselectAllBodydim() {
                                        console.log("deselectAllBodydim")
                                        myBodySectionPersonalizing.setCurrentBodydim("")
                                        bodydimTableView.currentRow=-1
                                        bodydimTableView.selection.clear()
                                        bodydimsectionass.enabled=false
                                        bodydimsection.clear()
                                    }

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
                                                enabled: false
                                                anchors.fill:parent
                                                model: mylistetype
                                                Component.onCompleted: {
                                                    console.log("styleData.value : " + styleData.row + " - " + styleData.column + " - " + bodydimTableView.model.getType(styleData.row))
                                                    console.log("find : " + find("DEPTH"))
                                                    console.log("find : " + find(bodydimTableView.model.getType(styleData.row)))
                                                    currentIndex= find(bodydimTableView.model.getType(styleData.row))
                                                }
                                                onActivated: {
//                                                    console.log("bodydimTableView.currentIndex : " + bodydimTableView.currentRow)
                                                    if (bodydimTableView.currentRow > -1) {
                                                        console.log("index changed: " + bodydimTableView.model.getName(bodydimTableView.currentRow) + " - " + typeCombo.textAt(typeCombo.currentIndex))
                                                        myBodySectionPersonalizing.setBodydimType(bodydimTableView.model.getName(bodydimTableView.currentRow),  typeCombo.textAt(typeCombo.currentIndex))
                                                    }
                                                }
//                                                Connections {
//                                                    target: bodydimTableView
//                                                    onModelChanged: {
//                                                        console.log(styleData.row)
//                                                        if (styleData.row > -1){
//                                                            console.log("onModelBodydimChanged: " + bodydimTableView.model.getName(styleData.row)+ " - " + typeCombo.textAt(styleData.value))
//                                                            typeCombo.currentIndex = typeCombo.find(styleData.value)
//                                                        }
//                                                    }
//                                                }
//                                                Connections {
//                                                    target: myBodySectionPersonalizing
//                                                    onModelBodydimChanged: {
//                                                        console.log(styleData.row)
//                                                        if (styleData.row > -1){
//                                                            console.log("onModelBodydimChanged: " + bodydimTableView.model.getName(styleData.row)+ " - " + typeCombo.textAt(styleData.value))
//                                                            typeCombo.currentIndex = typeCombo.find(styleData.value)
//                                                        }
//                                                    }
//                                                }
                                                Connections {
                                                    target: bodydimTableView
                                                    onCurrentRowChanged: {
//                                                        console.log(bodydimTableView.currentRow + " - " + styleData.row)
                                                        if (bodydimTableView.currentRow > -1 && bodydimTableView.currentRow === styleData.row)
                                                            typeCombo.enabled=true
                                                        else
                                                            typeCombo.enabled=false
                                                    }
                                                }
                                            }
                                        }
                                    }

                                    Menu { id: contextMenuBodyDim
                                        MenuItem {
                                            action: renameBodydimAction
                                        }
                                        MenuItem {
                                            action: deleteBodydimAction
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
                                                        bodydimTableView.currentRow = styleData.row
                                                        if (mouse.button === Qt.RightButton) {
                                                            contextMenuBodyDim.popup()
                                                        }//if
                                                    }//if
                                                    mouse.accepted = false
                                                }//onReleased
                                            }//MouseArea
                                        }//Rectangle
                                    }//rowDelegate
                                    onCurrentRowChanged: {
                                        if (currentRow > -1) {
                                            myBodySectionPersonalizing.setCurrentBodydim(bodydimTableView.model.getName(currentRow))
                                            bodydimsection.clear()
                                            bodydimsectionass.enabled=true
                                        }
                                        else bodydimTableView.deselectAllBodydim()
                                    }
                                }
                            }
                        }

                        GroupBox {
                            id:bodydimsectionass
                            enabled: false
                            Layout.fillWidth : true
                            Layout.fillHeight : true
                            Layout.minimumWidth: step1Rect.Layout.minimumWidth
                            Layout.preferredWidth: step1Rect.Layout.preferredWidth

                            title: "Current Body dimension:"
                            ColumnLayout {
                                anchors.fill: parent
                                spacing: 0
                                Label {
                                    id: bodydimsectionText
                                    Layout.fillWidth : true
                                    Layout.fillHeight : true
                                    Layout.minimumWidth: bodydimsectionass.Layout.minimumWidth
                                    Layout.preferredWidth: bodydimsectionass.Layout.preferredWidth
                                    width: 17
                                    text: "Associated Body Sections:"
                                    horizontalAlignment: TextInput.AlignHCenter
                                }
                                ComboTableComponent {
                                    id: bodydimsection
                                    Layout.fillWidth : true
                                    Layout.fillHeight : true
                                    Layout.minimumWidth: bodydimsectionass.Layout.minimumWidth
                                    Layout.preferredWidth: bodydimsectionass.Layout.preferredWidth
                                    implicitTableHeight: 90
                                    internalComboList: myBodySectionPersonalizing.listBodysection
                                    internalTableModel: myBodySectionPersonalizing.modelBodysectiondim
                                    onAddInTable: {
                                        if (bodydimTableView.currentRow > -1)
                                            myBodySectionPersonalizing.addBodySectiondim(bodydimTableView.model.getName(bodydimTableView.currentRow), comboItem)
                                    }
                                    onSetCurrentItem: {
                                        if (bodydimTableView.currentRow > -1)
                                            myBodySectionPersonalizing.setCurrentBodysectiondim( tableItem)
                                    }
                                    onRemoveCurrentItem: {
                                        if (bodydimTableView.currentRow > -1)
                                            myBodySectionPersonalizing.removeBodySectiondim(bodydimTableView.model.getName(bodydimTableView.currentRow), tableItem)
                                    }
                                }
                            }
                        }
                        Button {
                            id: sourcebodydimButton
                            Layout.fillWidth : true
                            Layout.fillHeight : true
                            Layout.minimumWidth: step1Rect.Layout.minimumWidth
                            action: showtablesourceDim
                        }
                        Button {
                            id: exportButton
                            Layout.fillWidth : true
                            Layout.fillHeight : true
                            Layout.minimumWidth: step1Rect.Layout.minimumWidth
                            action: exportAction
                        }
                    }

                    //===== STEP 2 ======
                    ColumnLayout {
                        id: step2Rect
                        visible: false
                        Layout.fillWidth : true

                        GroupBox {
                            id: bodydeformGroup
                            Layout.fillWidth : true
                            Layout.fillHeight : true
                            Layout.minimumWidth: step2Rect.Layout.minimumWidth
                            Layout.preferredWidth: step2Rect.Layout.preferredWidth
                            title: "Target Body Dimenions"
                            ColumnLayout {
                                anchors.left: parent.left
                                anchors.right: parent.right
                                Button {
                                    id: loadtargetButton
                                    anchors.left: parent.left
                                    anchors.right: parent.right
                                    action: loadtargetAction

                                }
                                Button {
                                    id: targetbodydimButton
                                    Layout.fillWidth : true
                                    Layout.fillHeight : true
                                    Layout.minimumWidth: step2Rect.Layout.minimumWidth
                                    action: showtablesourcetargetDim
                                }
                            }
                        }

                        GroupBox {
                            id: targetvisuGroup
                            Layout.fillWidth : true
                            Layout.fillHeight : true
                            Layout.minimumWidth: step2Rect.Layout.minimumWidth
                            Layout.preferredWidth: step2Rect.Layout.preferredWidth
                            title: "Target visualization"
                            ColumnLayout {
                                CheckBox {
                                    id: optionShowTargetCheck

                                    Layout.fillWidth : true
                                    Layout.fillHeight : true
                                    width: parent.width
                                    text: qsTr("Show target contour")
                                    onClicked: {
                                        myBodySectionPersonalizing.optionShowTarget=checked
//                                        optionShowTargetControlPointCheck.enabled=checked
                                    }
                                    Component.onCompleted: checked = false
                                }
                                CheckBox {
                                    id: optionShowTargetControlPointCheck
                                    Layout.fillWidth : true
                                    Layout.fillHeight : true
//                                    enabled: false
                                    width: parent.width
                                    text: qsTr("Show target control points")
                                    onClicked: myBodySectionPersonalizing.optionShowTargetControlPoint=checked
                                    Component.onCompleted: checked = false
                                }
                            }
                        }

                        GroupBox {
                            id: deformationGroup
                            Layout.fillWidth : true
                            Layout.fillHeight : true
                            Layout.minimumWidth: step2Rect.Layout.minimumWidth
                            Layout.preferredWidth: step2Rect.Layout.preferredWidth
                            title: "Deformation"


                            ColumnLayout {
                                anchors.left: parent.left
                                anchors.right: parent.right
                                CheckBox {
                                    anchors.left: parent.left
                                    anchors.right: parent.right
                                    id: heightscalingCheckBox
                                    text: qsTr("Scale skeleton to the target height")
                                    onClicked: myBodySectionPersonalizing.optionScaleSkeleton=checked
                                    Component.onCompleted: checked = myBodySectionPersonalizing.optionScaleSkeleton
                                    Connections {
                                        target: myBodySectionPersonalizing
                                        onOptionScaleSkeletonChanged: heightscalingCheckBox.checked = myBodySectionPersonalizing.optionScaleSkeleton
                                    }
                                }
                                RowLayout {
                                    id: rowheightControlPoint
                                    Label {
                                        id: heightControlPointText
                                        enabled: heightscalingCheckBox.checked
                                        Layout.fillHeight : true
                                        width: parent.width*0.4
                                        text: "Set of control points"
                                        horizontalAlignment: TextInput.AlignHCenter
                                    }
                                    ComboBox {
                                        id: heightControlPointCombo
                                        enabled: heightscalingCheckBox.checked
                                        Layout.fillWidth : true
                                        Layout.fillHeight : true
                                        width: parent.width*0.6
                                        model: myBodySectionPersonalizing.hbmcontrolpoints
                                        Connections {
                                            target: myBodySectionPersonalizing
                                            onHeightcontrolPointsChanged: heightControlPointCombo.currentIndex = heightControlPointCombo.find(myBodySectionPersonalizing.heightControlPoints)
                                        }
                                        onCurrentIndexChanged: {
                                            if (heightControlPointCombo.currentIndex>0)
                                                myBodySectionPersonalizing.setHeightcontrolPoints( heightControlPointCombo.textAt(heightControlPointCombo.currentIndex))
                                        }
                                    }
                                }
                                Label {
                                    id: titleHeight
                                    enabled: heightscalingCheckBox.checked
                                    horizontalAlignment: TextInput.AlignHCenter
                                    Connections {
                                        target: context
                                        onModelChanged: titleHeight.text = qsTr("Height in " + context.modelLengthUnit)
                                    }
                                    Component.onCompleted: titleHeight.text = qsTr("Height in " + context.modelLengthUnit)
                                }

                                RowLayout {
                                    Label {
                                        id: currentHeightLabel
                                        enabled: heightscalingCheckBox.checked
                                        Layout.fillHeight : true
                                        width: parent.width*0.4
                                        text: "Current"
                                        horizontalAlignment: TextInput.AlignLeft
                                    }
                                    Text {
                                        id: currentHeightText
                                        enabled: heightscalingCheckBox.checked
                                        Layout.fillHeight : true
                                        width: parent.width*0.6
                                        text: myBodySectionPersonalizing.getHbmHeight()
                                        horizontalAlignment: TextInput.AlignLeft
                                        Connections {
                                            target: context
                                            onModelChanged: currentHeightText.text = myBodySectionPersonalizing.getHbmHeight()
                                        }
                                        Connections {
                                            target: myBodySectionPersonalizing
                                            onOptionScaleSkeletonChanged: currentHeightText.text = myBodySectionPersonalizing.getHbmHeight()
                                        }
                                    }

                                }
                                RowLayout {
                                    Label {
                                        id: targetHeightLabel
                                        enabled: heightscalingCheckBox.checked
                                        text: "Target"
                                        horizontalAlignment: TextInput.AlignLeft
                                    }
                                    TextField {
                                        id: targetHeightText
                                        enabled: heightscalingCheckBox.checked
                                        placeholderText:qsTr("Target height")
                                        text: myBodySectionPersonalizing.targetHeight
                                        onEditingFinished: {
                                            myBodySectionPersonalizing.targetHeight = text
                                        }
                                        Connections {
                                            target: myBodySectionPersonalizing
                                            onTargetHeightChanged: targetHeightText.text = myBodySectionPersonalizing.targetHeight
                                        }
                                        //                                        onTextChanged: myBodySectionPersonalizing.targetHeight = text
//                                        Component.onCompleted: text = myBodySectionPersonalizing.targetHeight
                                        //                                        Connections {
                                        //                                            target: myBodySectionPersonalizing
                                        //                                            onOptionAngularPositionChanged: angularpositionText.text = myBodySectionPersonalizing.optionAngularPosition
                                        //                                        }

                                    }
                                }
                                Button {
                                    id: applydeformationButton
                                    anchors.left: parent.left
                                    anchors.right: parent.right
                                    action: krigingAction

                                }
                            }
                        }
                    }

                    // STEP
                    GroupBox {
                        id: stepGroup
                        title: "STEP"
                        Layout.fillWidth : true

                        RowLayout {
                            anchors.fill: parent
                            spacing: 5
                            Button {
                                id: previousButton
                                text: "Previous"
                                iconSource: "qrc:///icon/arrow-left.png"
                                enabled: false
                                Layout.alignment: Qt.AlignHCenter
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
            nameBodySectionDialog.open()
    }
    Action {
        id: deleteBodysectionAction
        text: qsTr("Delete")
        onTriggered: {
            myBodySectionPersonalizing.deleteBodysection(myBodySectionPersonalizing.modelBodysection.get( bodysectionTableView.currentRow))
            bodysectionTableView.deselectAllBodysection()
        }
    }
    Action {
        id: renameBodysectionAction
        text: qsTr("Rename")
        onTriggered: {
            renameDialog.open()
        }
    }
    Action {
        id: newDim
        text: qsTr("Add New Dimension")
        onTriggered: {
            nameDimensionDialog.open()
        }
    }
    Action {
        id: deleteBodydimAction
        text: qsTr("Delete")
        onTriggered: {
            myBodySectionPersonalizing.deleteBodydim(myBodySectionPersonalizing.modelBodydim.getName( bodydimTableView.currentRow))
            bodydimTableView.currentRow=-1
        }
    }
    Action {
        id: renameBodydimAction
        text: qsTr("Rename")
        onTriggered: {
            renameBodyDimDialog.open()
        }
    }
    Action {
        id: showtablesourceDim
        text: qsTr("Dimension value on current HBM")
        onTriggered: {
            bodydimTableView.selection.clear()
            persoSourceTargetDialog.showtarget=false
            persoSourceTargetDialog.open()
        }
    }
    Action {
        id: showtablesourcetargetDim
        text: qsTr("Target Dimension value")
        onTriggered: {
            persoSourceTargetDialog.showtarget=true
            persoSourceTargetDialog.open()
        }
    }
    Action {
        id: loadtargetAction
        text: qsTr("Load Anthropometric Dimension Target")
        onTriggered: myBodySectionPersonalizing.loadTargets()
    }
    Action {
        id: exportAction
        text: qsTr("Export")
        onTriggered: exportBodySectionDialog.open()
    }
    Action {
        id: krigingAction
        text: qsTr("Apply Kriging")
        onTriggered: {
            myBodySectionPersonalizing.kriging()
//            myModelValidator.open()
        }
    }


    FileDialog {
        id: openBodySectionDialog
        title: qsTr("open Body Section file")
        nameFilters: [ "xml files (*.xml)" ]
        onAccepted: myBodySectionPersonalizing.importBodySection(openBodySectionDialog.fileUrl)
    }
    FileDialog {
        id: exportBodySectionDialog
        title: qsTr("export Body Section file")
        selectExisting: false
        nameFilters: [ "xml files (*.xml)" ]
        onAccepted: myBodySectionPersonalizing.exportBodySection(exportBodySectionDialog.fileUrl)
    }
    Dialog {
        id: nameBodySectionDialog
        title: qsTr("Name of the new Body Section")
        standardButtons: StandardButton.Ok | StandardButton.Cancel
        property bool spy
        onAccepted: {
            spy = myBodySectionPersonalizing.newBodysection(modelname.text)
            if (!(spy))
                warningDialog.open()
            else {
                //myBodySectionPersonalizing.setCurrentBodysection(modelname.text)
                bodysectionTableView.currentRow = bodysectionTableView.model.get(modelname.text)
                bodysectionTableView.selection.select(bodysectionTableView.currentRow, bodysectionTableView.currentRow)
                modelname.text=""
            }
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
            modelname.text=""
        }

    }
    Dialog {
        id: nameDimensionDialog
        title: qsTr("Name of the new Dimensin")
        standardButtons: StandardButton.Ok | StandardButton.Cancel
        property bool spy
        onAccepted: {
            spy = myBodySectionPersonalizing.newBodydim(newname.text, newtypeCombo.textAt(newtypeCombo.currentIndex))
            if (!(spy))
                warningDialog.open()
            else {
                //myBodySectionPersonalizing.setCurrentBodydim(newname.text)
                bodydimTableView.currentRow = bodydimTableView.model.get(newname.text)
                bodydimTableView.selection.select(bodydimTableView.currentRow, bodydimTableView.currentRow)
                newname.text=""
                newtypeCombo.currentIndex=0
            }
        }
        RowLayout {
            width: parent.width
            TextField {
                id: newname
                width: parent.width / 2
                Layout.fillWidth: true
                anchors.left: parent.left
                anchors.right: parent.right
                focus: true
                text: ""
            }
            ComboBox {
                id: newtypeCombo
                width: parent.width / 2
                model: mylistetype
            }

        }
        Component.onCompleted: {
            width=500;
            newname.text=""
            newtypeCombo.currentIndex=0
        }
    }
    Dialog {
        id: renameDialog
        title: qsTr("New name of the Body Section")
        standardButtons: StandardButton.Ok | StandardButton.Cancel
        property bool spy
        onAccepted: {
            renameDialog.spy = myBodySectionPersonalizing.renameBodysection(myBodySectionPersonalizing.modelBodysection.get( bodysectionTableView.currentRow), modelrename.text)
            if (!(spy))
                warningDialog.open()
            else {
                //myBodySectionPersonalizing.setCurrentBodysection(modelname.text)
                bodysectionTableView.currentRow = bodysectionTableView.model.get(modelrename.text)
                bodysectionTableView.selection.select(bodysectionTableView.currentRow, bodysectionTableView.currentRow)
                modelrename.text=""
            }
        }
        onVisibleChanged: {
            if (visible == true) {
                if (bodysectionTableView.currentRow > -1)
                    modelrename.text=myBodySectionPersonalizing.modelBodysection.get( bodysectionTableView.currentRow)
                else
                    modelrename.text=""
            }
        }
        TextField {
            id: modelrename
            Layout.fillWidth: true
            anchors.left: parent.left
            anchors.right: parent.right
            focus: true
        }
        Component.onCompleted: {
            width=500;
            if (bodysectionTableView.currentRow > -1)
                modelrename.text=myBodySectionPersonalizing.modelBodysection.get( bodysectionTableView.currentRow)
            else
                modelrename.text=""
        }
    }
    Dialog {
        id: renameBodyDimDialog
        title: qsTr("New name of the Body Dimension")
        standardButtons: StandardButton.Ok | StandardButton.Cancel
        property bool spy
        onAccepted: {
            spy = myBodySectionPersonalizing.renameBodydim(myBodySectionPersonalizing.modelBodydim.getName( bodydimTableView.currentRow), modelrenamedim.text)
            if (!(spy))
                warningDialog.open()
            else {
                //myBodySectionPersonalizing.setCurrentBodydim(newname.text)
                bodydimTableView.currentRow = bodydimTableView.model.get(modelrenamedim.text)
                bodydimTableView.selection.select(bodydimTableView.currentRow, bodydimTableView.currentRow)
                modelrenamedim.text=""
            }
        }
        onVisibleChanged: {
            if (visible == true) {
                if (bodydimTableView.currentRow>-1)
                    modelrenamedim.text=myBodySectionPersonalizing.modelBodydim.getName( bodydimTableView.currentRow)
                else
                    modelrenamedim.text=""
            }
        }
        TextField {
            id: modelrenamedim
            Layout.fillWidth: true
            anchors.left: parent.left
            anchors.right: parent.right
            focus: true
        }
        Component.onCompleted: {
            width=500;
            if (bodydimTableView.currentRow>-1)
                modelrenamedim.text=myBodySectionPersonalizing.modelBodydim.getName( bodydimTableView.currentRow)
            else
                modelrenamedim.text=""
        }
    }
    MessageDialog {
        id: warningDialog
        title: "WARNING:"
        icon: StandardIcon.Warning
        text: "This name already exist."
        standardButtons: StandardButton.Ok
    }

    ModelHistoryNameDialog {
        id: myModelValidator
        text: context.getValidHistoryName("Model Body Section Personalizer")
        onAccepted: {
            myBodySectionPersonalizing.setResultinHistory(myModelValidator.text);
//            context.modelChanged();
        }
    }

    // Style
    //    property Component buttonStyle: ButtonStyle {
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
