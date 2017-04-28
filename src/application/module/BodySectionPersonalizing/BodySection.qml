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

                internalComboList: myBodySectionPersonalizing.hbmentities
                internalTableModel: myBodySectionPersonalizing.entity
                onAddInTable: {
                    myBodySectionPersonalizing.setEntity(myBodySectionPersonalizing.currentComponent, comboItem)
                }
                onRemoveCurrentItem: {
                    myBodySectionPersonalizing.removeEntity(myBodySectionPersonalizing.currentComponent, tableItem)
                }
            }
        }
        SpinSliderComponentScaling {
            id: rotationComp
            title: "Rotation / normal section (-180° <-> 180°)"
            Layout.fillWidth : true
            incValue: 10
            maxValue: 180
            minValue: -180
            decimals: 1
            valueComponent: sectionProp.value_axialrot
            onValueFinalized: {
                sectionProp.value_axialrot = value
                myBodySectionPersonalizing.setAnglerotationaxe( value)
            }
//            Connections {
//                target: myBodySectionPersonalizing
//                onAnglerotationaxeChanged: sectionProp.value_axialrot = myBodySectionPersonalizing.anglerotationaxe
//            }
        }
        SpinSliderComponentScaling {
            id: tiltComp
            title: "Tilt section (-90° <-> 90°)"
            Layout.fillWidth : true
            incValue: 10
            maxValue: 90
            minValue: -90
            decimals: 1
            valueComponent: sectionProp.value_tilt
            onValueFinalized: {
                sectionProp.value_tilt = value
                myBodySectionPersonalizing.setAngletilt( value)
            }
//            Connections {
//                target: myBodySectionPersonalizing
//                onAngletiltChanged: sectionProp.value_tilt = myBodySectionPersonalizing.angletilt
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
                        myBodySectionPersonalizing.optionAngularPosition = text
                    }
                    Component.onCompleted: text = myBodySectionPersonalizing.optionAngularPosition
//                    Connections {
//                        target: myBodySectionPersonalizing
//                        onOptionAngularPositionChanged: angularpositionText.text = myBodySectionPersonalizing.optionAngularPosition
//                    }
                }
                ColumnLayout {
                    width: parent.width
                    CheckBox {
                        id: optionCenterCheck
                        Layout.fillWidth : true
                        text: qsTr("at Center")
                        onClicked: myBodySectionPersonalizing.optionCenter=checked
                        Component.onCompleted: checked = myBodySectionPersonalizing.optionCenter
//                        Connections {
//                            target: myBodySectionPersonalizing
//                            onOptionCenterChanged: optionCenterCheck.checked = myBodySectionPersonalizing.optionCenter
//                        }
                    }
                    CheckBox {
                        id: optionMinMaxWidthCheck

                        Layout.fillWidth : true
                        text: qsTr("Min. Max Width")
                        onClicked: myBodySectionPersonalizing.optionMinMaxWidth=checked
                        Component.onCompleted: checked = myBodySectionPersonalizing.optionMinMaxWidth
//                        Connections {
//                            target: myBodySectionPersonalizing
//                            onOptionMinMaxWidthChanged: optionMinMaxWidthCheck.checked = myBodySectionPersonalizing.optionMinMaxWidth
//                        }
                    }
                    CheckBox {
                        id: optionMinMaxDepthCheck

                        Layout.fillWidth : true
                        text: qsTr("Min. Max Depth")
                        onClicked: myBodySectionPersonalizing.optionMinMaxDepth=checked
                        Component.onCompleted: checked = myBodySectionPersonalizing.optionMinMaxDepth
//                        Connections {
//                            target: myBodySectionPersonalizing
//                            onOptionMinMaxDepthChanged: optionMinMaxDepthCheck.checked = myBodySectionPersonalizing.optionMinMaxDepth
//                        }
                    }
                }
            }
        }
    }


    Connections {
        target: myBodySectionPersonalizing
        onCurrentComponentChanged: {
            sectionProp.value_axialrot = myBodySectionPersonalizing.anglerotationaxe
            sectionProp.value_tilt = myBodySectionPersonalizing.angletilt
            angularpositionText.text = myBodySectionPersonalizing.optionAngularPosition
            optionCenterCheck.checked = myBodySectionPersonalizing.optionCenter
            optionMinMaxWidthCheck.checked = myBodySectionPersonalizing.optionMinMaxWidth
            optionMinMaxDepthCheck.checked = myBodySectionPersonalizing.optionMinMaxDepth
        }
    }
}
