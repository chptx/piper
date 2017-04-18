import Qt.labs.settings 1.0
import QtQuick.Dialogs 1.2
import QtQuick 2.3
import QtQuick.Window 2.2
import QtQuick.Controls 1.4
import QtQuick.Layouts 1.2
import Piper 1.0

Item {
    id: sectionProperties
    //anchors.fill:parent
    Layout.fillWidth : true
    ColumnLayout {
        id: sectionProp
        Layout.fillWidth : true
        property double value_axialrot: 0;
        property double value_tilt: 0;
        property double value_position: 0;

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
//            Connections {
//                target: _myBodySectionPersonalizing
//                onAnglerotationaxeChanged: sectionProp.value_axialrot = _myBodySectionPersonalizing.anglerotationaxe
//            }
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
//            Connections {
//                target: _myBodySectionPersonalizing
//                onAngletiltChanged: sectionProp.value_tilt = _myBodySectionPersonalizing.angletilt
//            }
        }
        GroupBox {
            id: controlPointGroup
            title: "Control Points"
            Layout.fillWidth : true
            RowLayout {
                id: cpColumn
                anchors.fill: parent
                Label {
                    id: angularpositionTitle
                    Layout.fillWidth : true
                    text: "angular Positions (°)\n between -180° and 180° "
                    horizontalAlignment: TextInput.AlignHCenter
                }
                TextField {
                    id: angularpositionText
                    Layout.fillWidth : true
                    placeholderText:qsTr("values between -180° and 180° separated by ;")
                    onEditingFinished: {
                        _myBodySectionPersonalizing.optionAngularPosition = text
                    }
                    Component.onCompleted: text = _myBodySectionPersonalizing.optionAngularPosition
//                    Connections {
//                        target: _myBodySectionPersonalizing
//                        onOptionAngularPositionChanged: angularpositionText.text = _myBodySectionPersonalizing.optionAngularPosition
//                    }
                }
                ColumnLayout {
                    width: parent.width
                    CheckBox {
                        id: optionCenterCheck
                        Layout.fillWidth : true
                        text: qsTr("at Center")
                        onClicked: _myBodySectionPersonalizing.optionCenter=checked
                        Component.onCompleted: checked = _myBodySectionPersonalizing.optionCenter
//                        Connections {
//                            target: _myBodySectionPersonalizing
//                            onOptionCenterChanged: optionCenterCheck.checked = _myBodySectionPersonalizing.optionCenter
//                        }
                    }
                    CheckBox {
                        id: optionMinMaxWidthCheck

                        Layout.fillWidth : true
                        text: qsTr("Min. Max Width")
                        onClicked: _myBodySectionPersonalizing.optionMinMaxWidth=checked
                        Component.onCompleted: checked = _myBodySectionPersonalizing.optionMinMaxWidth
//                        Connections {
//                            target: _myBodySectionPersonalizing
//                            onOptionMinMaxWidthChanged: optionMinMaxWidthCheck.checked = _myBodySectionPersonalizing.optionMinMaxWidth
//                        }
                    }
                    CheckBox {
                        id: optionMinMaxDepthCheck

                        Layout.fillWidth : true
                        text: qsTr("Min. Max Depth")
                        onClicked: _myBodySectionPersonalizing.optionMinMaxDepth=checked
                        Component.onCompleted: checked = _myBodySectionPersonalizing.optionMinMaxDepth
//                        Connections {
//                            target: _myBodySectionPersonalizing
//                            onOptionMinMaxDepthChanged: optionMinMaxDepthCheck.checked = _myBodySectionPersonalizing.optionMinMaxDepth
//                        }
                    }
                }
            }
        }
    }


    Connections {
        target: _myBodySectionPersonalizing
        onCurrentComponentChanged: {
            sectionProp.value_axialrot = _myBodySectionPersonalizing.anglerotationaxe
            sectionProp.value_tilt = _myBodySectionPersonalizing.angletilt
            angularpositionText.text = _myBodySectionPersonalizing.optionAngularPosition
            optionCenterCheck.checked = _myBodySectionPersonalizing.optionCenter
            optionMinMaxWidthCheck.checked = _myBodySectionPersonalizing.optionMinMaxWidth
            optionMinMaxDepthCheck.checked = _myBodySectionPersonalizing.optionMinMaxDepth
        }
    }
}
