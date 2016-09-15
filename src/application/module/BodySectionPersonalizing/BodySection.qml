import Qt.labs.settings 1.0
import QtQuick.Dialogs 1.2
import QtQuick 2.3
import QtQuick.Window 2.2
import QtQuick.Controls 1.4
import QtQuick.Layouts 1.2
import Piper 1.0
import piper.BodySectionPersonalizing 1.0

ModuleToolWindow
{
    title: "Body Sections"
    width : childrenRect.width + 20
    height : childrenRect.height + 20
    id: window


    property BodySectionPersonalizing _myBodySectionPersonalizing
    property MessageDialog _warningDialog

    onVisibleChanged: {
        deselectAllBodysection()
    }


    function deselectAllBodysection() {
        _myBodySectionPersonalizing.setCurrentBodysection("")
        bodysectionTableView.currentRow=-1
        bodysectionTableView.selection.clear()
    }

    GridLayout
    {
        anchors.fill: parent
        anchors.margins : itemMargin
        columns: 2
        GroupBox {
            id: bodySectionGroup
            title: "Body Section"
            Layout.fillWidth : true
            Layout.fillHeight: true
            ColumnLayout {
                anchors.fill: parent
                spacing: 0


                Button {
                    id: newBodysectionButton
                    Layout.fillWidth : true
                    action: newSection

                }
                TableView {
                    id: bodysectionTableView
                    Layout.fillWidth : true
                    Layout.fillHeight : true
                    Layout.minimumWidth: bodySectionGroup.Layout.preferredWidth
                    Layout.preferredWidth: bodySectionGroup.Layout.preferredWidth
                    model: _myBodySectionPersonalizing.modelBodysection
                    headerVisible: false
                    selectionMode: SelectionMode.SingleSelection

                    function deselectAllBodysection() {
                        _myBodySectionPersonalizing.setCurrentBodysection("")
                        bodysectionTableView.currentRow=-1
                        bodysectionTableView.selection.clear()
                        currentSectionGroup.enabled=false
                        controlPointGroup.enabled=false
                    }

                    TableViewColumn {
                        role: "NameRole"
                        title: "Name"
                        resizable: false
                    }
                    onCurrentRowChanged: {
                        if (currentRow > -1) {
                            _myBodySectionPersonalizing.setCurrentBodysection(model.get(currentRow))
                            bodysegment1.clear()
                            bodysegment2.clear()
                            currentSectionGroup.enabled=true
                            controlPointGroup.enabled=true
                        }
                        else {
                            deselectAllBodysection()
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
            anchors.margins: itemMargin
            ColumnLayout {
                id: columnSection
                anchors.fill: parent
                anchors.margins: itemMargin
                RowLayout {
                    id: rowSkin
                    Layout.fillWidth : true
                    Label {
                        id: skinregionText
                        Layout.fillWidth : true
                        text: "Skin region"
                        horizontalAlignment: TextInput.AlignHCenter
                    }
                    ComboTableComponent {
                        id: skinregionComboTable
                        Layout.fillWidth : true
                        implicitTableHeight: 60

                        internalComboList: _myBodySectionPersonalizing.hbmskinentities
                        internalTableModel: _myBodySectionPersonalizing.skinRegion
                        onAddInTable: {
                            if (bodysectionTableView.currentRow > -1)
                                _myBodySectionPersonalizing.setSkinRegion(bodysectionTableView.model.get(bodysectionTableView.currentRow), comboItem)
                        }
                        onSetCurrentItem: {
                            //                                                if (bodysectionTableView.currentRow > -1)
                            //                                                    _myBodySectionPersonalizing.updateSkinregion( tableItem)
                        }
                        onRemoveCurrentItem: {
                            if (bodysectionTableView.currentRow > -1)
                                _myBodySectionPersonalizing.removeskinregion(bodysectionTableView.model.get(bodysectionTableView.currentRow), tableItem)
                        }
                    }
                }
//                RowLayout {
//                    id: rowFrame
//                    Label {
//                        id: reframeText
//                        Layout.fillHeight : true
//                        width: parent.width*0.4
//                        text: "Reference Frame"
//                        horizontalAlignment: TextInput.AlignHCenter
//                    }
//                    ComboBox {
//                        id: refframeCombo
//                        Layout.fillWidth : true
//                        Layout.fillHeight : true
//                        width: parent.width*0.6
//                        model: _myBodySectionPersonalizing.hbmframeentities
//                        Connections {
//                            target: _myBodySectionPersonalizing
//                            onRefFrameChanged: refframeCombo.currentIndex = refframeCombo.find(_myBodySectionPersonalizing.refFrame)
//                        }
//                        onCurrentIndexChanged: {
//                            if (refframeCombo.currentIndex>-1)
//                                _myBodySectionPersonalizing.setRefFrame( refframeCombo.textAt(refframeCombo.currentIndex))
//                        }
//                    }
//                }
                Label {
                    id: bodysegmentText
                    Layout.fillWidth : true
                    text: "Body Segment Axis"
                    horizontalAlignment: TextInput.AlignHCenter
                }
                ComboTableComponent {
                    id: bodysegment1
                    Layout.fillWidth : true
                    implicitTableHeight: 60

                    internalComboList: _myBodySectionPersonalizing.hbmlandmarks
                    internalTableModel: _myBodySectionPersonalizing.lislandmarkprox
                    onAddInTable: {
                        if (bodysectionTableView.currentRow > -1)
                            _myBodySectionPersonalizing.setProxLandmark(bodysectionTableView.model.get(bodysectionTableView.currentRow), comboItem)
                    }
                    onSetCurrentItem: {
                        if (bodysectionTableView.currentRow > -1) {
                            _myBodySectionPersonalizing.updateSegmentLandmarks( tableItem)
                            bodysegment2.clear()
                        }
                    }
                    onRemoveCurrentItem: {
                        if (bodysectionTableView.currentRow > -1)
                            _myBodySectionPersonalizing.removeProxLandBodySection(bodysectionTableView.model.get(bodysectionTableView.currentRow), tableItem)
                    }
                }
                ComboTableComponent {
                    id: bodysegment2
                    Layout.fillWidth : true
                    implicitTableHeight: 60

                    internalComboList: _myBodySectionPersonalizing.hbmlandmarks
                    internalTableModel: _myBodySectionPersonalizing.lislandmarkdist
                    onAddInTable: {
                        if (bodysectionTableView.currentRow > -1)
                            _myBodySectionPersonalizing.setDistLandmark(bodysectionTableView.model.get(bodysectionTableView.currentRow), comboItem)
                    }
                    onSetCurrentItem: {
                        if (bodysectionTableView.currentRow > -1) {
                            bodysegment1.clear()
                            _myBodySectionPersonalizing.updateSegmentLandmarks( tableItem)
                        }
                    }
                    onRemoveCurrentItem: {
                        if (bodysectionTableView.currentRow > -1)
                            _myBodySectionPersonalizing.removeDistLandBodySection(bodysectionTableView.model.get(bodysectionTableView.currentRow), tableItem)
                    }
                }
                SpinSliderComponent {
                    id: positionComp
                    title: "position"
                    Layout.fillWidth : true
                    incValue: 0.1
                    maxValue: 1
                    minValue: 0
                    decimals: 2
                    valueComponent: currentSectionGroup.value_position
                    onValueComponentChanged: {
                        currentSectionGroup.value_position = positionComp.valueComponent
                        _myBodySectionPersonalizing.setPosition( positionComp.valueComponent)
                    }
                    Connections {
                        target: _myBodySectionPersonalizing
                        onPositionChanged: currentSectionGroup.value_position = _myBodySectionPersonalizing.position
                    }
                }
                SpinSliderComponent {
                    id: rotationComp
                    title: "Rotation / normal section (-180° <-> 180°)"
                    Layout.fillWidth : true
                    incValue: 10
                    maxValue: 180
                    minValue: -180
                    decimals: 1
                    valueComponent: currentSectionGroup.value_axialrot
                    onValueComponentChanged: {
                        currentSectionGroup.value_axialrot = valueComponent
                        _myBodySectionPersonalizing.setAnglerotationaxe( valueComponent)
                    }
                    Connections {
                        target: _myBodySectionPersonalizing
                        onAnglerotationaxeChanged: currentSectionGroup.value_axialrot = _myBodySectionPersonalizing.anglerotationaxe
                    }
                }
                SpinSliderComponent {
                    id: tiltComp
                    title: "Tilt section (-90° <-> 90°)"
                    Layout.fillWidth : true
                    incValue: 10
                    maxValue: 90
                    minValue: -90
                    decimals: 1
                    valueComponent: currentSectionGroup.value_tilt
                    onValueComponentChanged: {
                        currentSectionGroup.value_tilt = valueComponent
                        _myBodySectionPersonalizing.setAngletilt( valueComponent)
                    }
                    Connections {
                        target: _myBodySectionPersonalizing
                        onAngletiltChanged: currentSectionGroup.value_tilt = _myBodySectionPersonalizing.angletilt
                    }
                }
            }
        }
        GroupBox {
            id: controlPointGroup
            enabled: false
            title: "Control Points"
            Layout.fillWidth : true
            Layout.columnSpan: 2
            RowLayout {
                id: cpColumn
                anchors.fill: parent
                Label {
                    id: angularpositionTitle
                    Layout.fillWidth : true
                    text: "angular Positions (°)"
                    horizontalAlignment: TextInput.AlignHCenter
                }
                TextField {
                    id: angularpositionText
                    Layout.fillWidth : true
                    placeholderText:qsTr("values separated by ;")
                    onEditingFinished: {
                        _myBodySectionPersonalizing.optionAngularPosition = text
                    }
                    Component.onCompleted: text = _myBodySectionPersonalizing.optionAngularPosition
                    Connections {
                        target: _myBodySectionPersonalizing
                        onOptionAngularPositionChanged: angularpositionText.text = _myBodySectionPersonalizing.optionAngularPosition
                    }
                }
                ColumnLayout {
                    width: parent.width
                    CheckBox {
                        id: optionCenterCheck
                        Layout.fillWidth : true
                        text: qsTr("at Center")
                        onClicked: _myBodySectionPersonalizing.optionCenter=checked
                        Component.onCompleted: checked = _myBodySectionPersonalizing.optionCenter
                        Connections {
                            target: _myBodySectionPersonalizing
                            onOptionCenterChanged: optionCenterCheck.checked = _myBodySectionPersonalizing.optionCenter
                        }
                    }
                    CheckBox {
                        id: optionMinMaxWidthCheck

                        Layout.fillWidth : true
                        text: qsTr("Min. Max Width")
                        onClicked: _myBodySectionPersonalizing.optionMinMaxWidth=checked
                        Component.onCompleted: checked = _myBodySectionPersonalizing.optionMinMaxWidth
                        Connections {
                            target: _myBodySectionPersonalizing
                            onOptionMinMaxWidthChanged: optionMinMaxWidthCheck.checked = _myBodySectionPersonalizing.optionMinMaxWidth
                        }
                    }
                    CheckBox {
                        id: optionMinMaxDepthCheck

                        Layout.fillWidth : true
                        text: qsTr("Min. Max Depth")
                        onClicked: _myBodySectionPersonalizing.optionMinMaxDepth=checked
                        Component.onCompleted: checked = _myBodySectionPersonalizing.optionMinMaxDepth
                        Connections {
                            target: _myBodySectionPersonalizing
                            onOptionMinMaxDepthChanged: optionMinMaxDepthCheck.checked = _myBodySectionPersonalizing.optionMinMaxDepth
                        }
                    }
                }
            }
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
            _myBodySectionPersonalizing.deleteBodysection(_myBodySectionPersonalizing.modelBodysection.get( bodysectionTableView.currentRow))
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



    Dialog {
        id: nameBodySectionDialog
        title: qsTr("Name of the new Body Section")
        standardButtons: StandardButton.Ok | StandardButton.Cancel
        property bool spy
        onAccepted: {
            spy = _myBodySectionPersonalizing.newBodysection(modelname.text)
            if (!(spy))
                _warningDialog.open()
            else {
                //_myBodySectionPersonalizing.setCurrentBodysection(modelname.text)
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
        title: qsTr("Name of the new Dimension")
        standardButtons: StandardButton.Ok | StandardButton.Cancel
        property bool spy
        onAccepted: {
            spy = _myBodySectionPersonalizing.newBodydim(newname.text, newtypeCombo.textAt(newtypeCombo.currentIndex))
            if (!(spy))
                _warningDialog.open()
            else {
                //_myBodySectionPersonalizing.setCurrentBodydim(newname.text)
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
            renameDialog.spy = _myBodySectionPersonalizing.renameBodysection(_myBodySectionPersonalizing.modelBodysection.get( bodysectionTableView.currentRow), modelrename.text)
            if (!(spy))
                _warningDialog.open()
            else {
                //_myBodySectionPersonalizing.setCurrentBodysection(modelname.text)
                bodysectionTableView.currentRow = bodysectionTableView.model.get(modelrename.text)
                bodysectionTableView.selection.select(bodysectionTableView.currentRow, bodysectionTableView.currentRow)
                modelrename.text=""
            }
        }
        onVisibleChanged: {
            if (visible == true) {
                if (bodysectionTableView.currentRow > -1)
                    modelrename.text=_myBodySectionPersonalizing.modelBodysection.get( bodysectionTableView.currentRow)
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
                modelrename.text=_myBodySectionPersonalizing.modelBodysection.get( bodysectionTableView.currentRow)
            else
                modelrename.text=""
        }
    }

    Component.onCompleted: {
        adjustWindowSizeToContent(20, 20)
        setCurrentWindowSizeFixed()
    }
}


