import Qt.labs.settings 1.0
import QtQuick.Dialogs 1.2
import QtQuick 2.3
import QtQuick.Window 2.2
import QtQuick.Controls 1.4
import QtQuick.Layouts 1.2
import QtQml.Models 2.2

import Piper 1.0
import piper.BodySectionPersonalizing 1.0

ModuleToolWindow
{
    title: "Anthropometric Component"
    width : childrenRect.width + 20
    height : childrenRect.height + 20
    id: window

    property BodySectionPersonalizing _myBodySectionPersonalizing





    MessageDialog {
        id: warningDialog
        title: "WARNING:"
        icon: StandardIcon.Warning
        text: "This name already exist."
        standardButtons: StandardButton.Ok
    }

    GridLayout {
        anchors.fill: parent
        anchors.margins : itemMargin
        columns: 2
        Label {
            Layout.columnSpan: 1
            Layout.fillWidth : true
            text: "Name"
        }
        TextField {
            id: name
            Layout.columnSpan: 1
            Layout.fillWidth : true
            readOnly: false
            text: _myBodySectionPersonalizing.currentComponent
            placeholderText: qsTr("component name")
            property bool spy
            onAccepted: {
                name.spy = _myBodySectionPersonalizing.renameComponent(_myBodySectionPersonalizing.currentComponent, name.text)
                if (spy) {
                    _myBodySectionPersonalizing.currentComponent = name.text
                }
                else {
                    _warningDialog.open()
                    name.text = _myBodySectionPersonalizing.currentComponent
                }
                name.focus=false
            }
            Connections {
                target: _myBodySectionPersonalizing
                onCurrentComponentChanged: name.text = _myBodySectionPersonalizing.currentComponent
            }
        }
        Label {
            Layout.columnSpan: 1
            Layout.fillWidth : true
            text: "Type"
        }
        ComboBox {
            id: comptype
            Layout.columnSpan: 1
            Layout.fillWidth : true
            model: [ "SECTION", "SEGMENT" ]
            enabled: false
            currentIndex: {
                if (_myBodySectionPersonalizing!==null)
                    find(_myBodySectionPersonalizing.currentComponentType)
                else
                    -1
            }
            onModelChanged:  {
                if (_myBodySectionPersonalizing != null)
                    comptype.currentIndex = comptype.find(_myBodySectionPersonalizing.currentComponentType)
            }
        }
        Label {
            Layout.columnSpan: 1
            Layout.fillWidth : true
            text: "Parent"
        }
        ComboBox {
            id: compparent
            Layout.columnSpan: 1
            Layout.fillWidth : true
            model: _myBodySectionPersonalizing.listComponents
            enabled: true
            currentIndex: {
                if (_myBodySectionPersonalizing!==null)
                    find(_myBodySectionPersonalizing.currentComponentParent)
                else
                    -1
            }
            onModelChanged: {
                if (_myBodySectionPersonalizing !== null)
                    compparent.currentIndex = compparent.find(_myBodySectionPersonalizing.currentComponentParent)
            }
            onCurrentIndexChanged:  {
                if (_myBodySectionPersonalizing !== null && _myBodySectionPersonalizing.currentComponentParent != currentText)
                    _myBodySectionPersonalizing.setCurrentComponentParent(currentText)
            }

        }

        Label {
            Layout.columnSpan: 1
            Layout.fillWidth : true
            text: "center scaling"
        }
        CheckBox {
            id: compCenterCheck
            Layout.fillWidth : true
            enabled: _myBodySectionPersonalizing.currentComponentParent !== "none"
            text: qsTr("on parent")
            onClicked: _myBodySectionPersonalizing.centerScaleOnParent=checked
            Component.onCompleted:  {
                if (_myBodySectionPersonalizing !== null)
                    checked = _myBodySectionPersonalizing.centerScaleOnParent
            }
        }

        GroupBox {
            id: compGroupParent
            checkable: true
            property double value_position: 0.0;
            Layout.fillWidth : true
            Layout.columnSpan: 2
            title: "Position on parent"
            onCheckedChanged: {
                _myBodySectionPersonalizing.isDefinedFromParent = checked
            }
            Component.onCompleted:  {
                if (_myBodySectionPersonalizing !== null)
                    checked = _myBodySectionPersonalizing.isDefinedFromParent
            }
            GridLayout {
                anchors.fill: parent
                anchors.margins : itemMargin
                columns: 2
                enabled: compGroupParent.checked
                SpinSliderComponent {
                    id: positionComp
                    title: "position"
                    Layout.columnSpan: 2
                    incValue: 0.01
                    maxValue: 1
                    minValue: 0
                    decimals: 2
                    valueComponent: compGroupParent.value_position
                    onValueFinalized: {
                        console.log("onValueFinalized " + positionComp.valueComponent)
                        if (_myBodySectionPersonalizing !== null) {
                            compGroupParent.value_position = positionComp.valueComponent
                            _myBodySectionPersonalizing.currentComponentPosition = positionComp.valueComponent
                        }
                    }
                }
                Label {
                    Layout.columnSpan: 1
                    text: "Define Contol Point"
                }
                CheckBox {
                    id: compCpParent
                    //                    text: qsTr("on parent")
                    onClicked: _myBodySectionPersonalizing.controlPointOnParent=checked
                    Component.onCompleted:  {
                        if (_myBodySectionPersonalizing !== null && checked !== _myBodySectionPersonalizing.controlPointOnParent)
                            checked = _myBodySectionPersonalizing.controlPointOnParent
                    }
                }

            }
        }

        GroupBox {
            id: sectionProp
            Layout.fillWidth : true
            Layout.columnSpan: 2
            title: "Component Properties"
            property double value_axialrot: 0;
            property double value_tilt: 0;
            property double value_position: 0;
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

                        internalComboList: _myBodySectionPersonalizing.hbmentities
                        internalTableModel: _myBodySectionPersonalizing.entity
                        onAddInTable: {
                                _myBodySectionPersonalizing.setEntity(_myBodySectionPersonalizing.currentComponent, comboItem)
                        }
                        onRemoveCurrentItem: {
                                _myBodySectionPersonalizing.removeEntity(_myBodySectionPersonalizing.currentComponent, tableItem)
                        }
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
                    valueComponent: sectionProp.value_axialrot
                    onValueFinalized: {
                        sectionProp.value_axialrot = valueComponent
                        _myBodySectionPersonalizing.setAnglerotationaxe( valueComponent)
                    }
                    Connections {
                        target: _myBodySectionPersonalizing
                        onAnglerotationaxeChanged: sectionProp.value_axialrot = _myBodySectionPersonalizing.anglerotationaxe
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
                    valueComponent: sectionProp.value_tilt
                    onValueFinalized: {
                        sectionProp.value_tilt = valueComponent
                        _myBodySectionPersonalizing.setAngletilt( valueComponent)
                    }
                    Connections {
                        target: _myBodySectionPersonalizing
                        onAngletiltChanged: sectionProp.value_tilt = _myBodySectionPersonalizing.angletilt
                    }
                }
            }
        }
        GroupBox {
            id: controlPointGroup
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



        Connections {
            target: _myBodySectionPersonalizing
            onCurrentComponentChanged: {
                console.log("onCurrentComponentChanged ")
                comptype.currentIndex = comptype.find(_myBodySectionPersonalizing.currentComponentType)
                compparent.currentIndex = compparent.find(_myBodySectionPersonalizing.currentComponentParent)
                compCenterCheck.checked = _myBodySectionPersonalizing.centerScaleOnParent
                compCenterCheck.enabled = _myBodySectionPersonalizing.currentComponentParent !== "none"
                compGroupParent.checked = _myBodySectionPersonalizing.isDefinedFromParent
                positionComp.valueComponent = _myBodySectionPersonalizing.currentComponentPosition
                compCpParent.checked = _myBodySectionPersonalizing.controlPointOnParent
            }
        }


    }


    Component.onCompleted: {
        adjustWindowSizeToContent(20, 20)
        //        height += 240;
//        width += 200;
//        setCurrentWindowSizeFixed()
    }

}



