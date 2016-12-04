import Qt.labs.settings 1.0
import QtQuick.Dialogs 1.2
import QtQuick 2.3
import QtQuick.Window 2.2
import QtQuick.Controls 1.4
import QtQuick.Layouts 1.2
import Piper 1.0
import piper.BodySectionPersonalizing 1.0
import piper.AnthropoModelDisplay 1.0

ModuleToolWindow
{
    title: "Body Sections"
    width : childrenRect.width + 20
    height : childrenRect.height + 20
    id: window
    property BodySectionPersonalizing _myBodySectionPersonalizing
    //property AnthropoModelDisplay _myAnthropoModelDisplay
    property MessageDialog _warningDialog
    property string currentSection:""
    onVisibleChanged: {
        //        console.log("bodysection onVisibleChanged " + _myBodySectionPersonalizing.currentBodySection)
        _myBodySectionPersonalizing.currentBodySection=""
        //        console.log("bodysection onVisibleChanged ok" + _myBodySectionPersonalizing.currentBodySection)
    }
    onCurrentSectionChanged: {
        //        console.debug("bodysection onCurrentSectionChanged start :" + _myBodySectionPersonalizing.currentBodySection + " - " + window.currentSection + " - " + bodysectionTableView.currentRow)
        _myBodySectionPersonalizing.currentBodySection=window.currentSection
        bodysectionTableView.selection.clear()
        if (window.currentSection!=="") {
            bodysectionTableView.currentRow = bodysectionTableView.model.get(window.currentSection)
            bodysectionTableView.selection.select(bodysectionTableView.currentRow, bodysectionTableView.currentRow)
            currentSectionGroup.enabled=true
            controlPointGroup.enabled=true
        }
        else {
            bodysectionTableView.currentRow = -1
            currentSectionGroup.enabled=false
            controlPointGroup.enabled=false
        }
        //        console.debug("bodysection onCurrentSectionChanged ok " + _myBodySectionPersonalizing.currentBodySection + " - " + window.currentSection + " - " + bodysectionTableView.currentRow)
    }
    Connections {
        target: _myBodySectionPersonalizing
        onCurrentBodySectionChanged: {
            //            console.log("bodysection onCurrentBodySegmentChanged " + _myBodySectionPersonalizing.currentBodySection + " - " + window.currentSection)
            window.currentSection = _myBodySectionPersonalizing.currentBodySection
            //            console.log("bodysection onCurrentBodySegmentChanged ok " + _myBodySectionPersonalizing.currentBodySection + " - " + window.currentSection)
        }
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
                    TableViewColumn {
                        role: "NameRole"
                        title: "Name"
                        resizable: false
                    }
                    onModelChanged: {
//                        console.log("bodysection onModelChanged " + _myBodySectionPersonalizing.currentBodySection + " " + currentRow)
                        currentRow=-1
                        console.log("bodysection onModelChanged cur/rentRow " +currentRow)
                    }
                    onCurrentRowChanged: {
                        if (currentRow > -1) {
//                            console.log("bodysegment onCurrentRowChanged " +  model.get(currentRow) + " " + currentRow)
                            window.currentSection = model.get(currentRow)
                        }
                        else {
                            window.currentSection=""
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
                RowLayout {
                    Layout.fillWidth : true
                    Label {
                        id: bodysegmentText
                        Layout.fillWidth : true
                        text: "Body Segment"
                        horizontalAlignment: TextInput.AlignHCenter
                    }
                    ComboBox {
                        id: segment
                        Layout.fillWidth : true
                        model: _myBodySectionPersonalizing.listBodySegment
                        Component.onCompleted: segment.find(_myBodySectionPersonalizing.bodySegment)
                        onActivated: {
                            if (index > 0) {
                                segment.currentIndex = index
                                _myBodySectionPersonalizing.setBodySegment(segment.textAt(segment.currentIndex))
                            }
                        }
                        onModelChanged: {
                            if (bodysectionTableView.currentRow > -1)
                                currentIndex = segment.find(_myBodySectionPersonalizing.bodySegment)
                        }
                        Connections {
                            target: _myBodySectionPersonalizing
                            onBodySegmentChanged: {
                                segment.currentIndex = segment.find(_myBodySectionPersonalizing.bodySegment)
                            }
                        }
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
            _myBodySectionPersonalizing.deleteBodysection(window.currentSection)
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
            if (modelname.length > 0) {
                spy = _myBodySectionPersonalizing.newBodysection(modelname.text)
                if (!(spy))
                    _warningDialog.open()
                else {
                    window.currentSection = modelname.text
                    modelname.text=""
                }            }
        }
        onVisibleChanged: {
            if (visible == true) {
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
        id: renameDialog
        title: qsTr("New name of the Body Section")
        standardButtons: StandardButton.Ok | StandardButton.Cancel
        property bool spy
        onAccepted: {
            renameDialog.spy = _myBodySectionPersonalizing.renameBodysection(_myBodySectionPersonalizing.modelBodysection.get( bodysectionTableView.currentRow), modelrename.text)
            if (!(spy))
                _warningDialog.open()
            else {
                _myBodySectionPersonalizing.currentBodySection = modelrename.text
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


