import Qt.labs.settings 1.0
import QtQuick.Dialogs 1.2
import QtQuick 2.3
import QtQuick.Window 2.2
import QtQuick.Controls 1.4
import QtQuick.Layouts 1.2
import QtQml.Models 2.2

import Piper 1.0
import piper.BodySectionPersonalizing 1.0
import piper.AnthropoModelDisplay 1.0

ModuleToolWindow
{
    title: "Anthropometric Component"
    width : childrenRect.width + 20
    height : childrenRect.height + 20
    id: window

    property BodySectionPersonalizing _myBodySectionPersonalizing
    property AnthropoModelDisplay _myAnthropoModelDisplay
    property MessageDialog _warningDialog

    property double _used_Bone
    property double _used_Skin

    property string currentsegment: ""

    Component {
        id: bodysectionProperties
        BodySection  { }
    }
    Component {
        id: bodysegmentProperties
        BodySegment  {
            Component.onCompleted: {
                _myAnthropoModelDisplay = window._myAnthropoModelDisplay
            }
        }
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
            //            currentIndex: {
            //                if (_myBodySectionPersonalizing!==null)
            //                    find(_myBodySectionPersonalizing.currentComponentType)
            //                else
            //                    -1
            //            }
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
            onModelChanged: {
                compparent.currentIndex=-1
            }

            onActivated:  {
                if (_myBodySectionPersonalizing !== null && index > -1 && _myBodySectionPersonalizing.currentComponentParent !== textAt(index)) {
                    _myBodySectionPersonalizing.currentComponentParent = textAt(index)
                }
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
            onClicked: {
                if (_myBodySectionPersonalizing.centerScaleOnParent !== checked)
                    _myBodySectionPersonalizing.centerScaleOnParent=checked
            }
            Component.onCompleted:  {
                if (_myBodySectionPersonalizing !== null)
                    checked = _myBodySectionPersonalizing.centerScaleOnParent
            }
        }

        GroupBox {
            id: compGroupParent
            checkable: true
            property double value_position: 0.0;
            Layout.columnSpan: 2
            Layout.fillWidth : true
            flat: false
            title: "Position on parent"
            onCheckedChanged: {
                _myBodySectionPersonalizing.isDefinedFromParent = checked
            }
            Component.onCompleted:  {
                if (_myBodySectionPersonalizing !== null)
                    checked = _myBodySectionPersonalizing.isDefinedFromParent
            }
            enabled: compparent.currentIndex > 0
            GridLayout {
                anchors.fill: parent
//                anchors.margins : itemMargin
                columns: 2
                enabled: compGroupParent.checked
                SpinSliderComponent {
                    id: positionComp
                    title: "position"
                    Layout.columnSpan: 2
                    Layout.fillWidth : true
                    incValue: 0.01
                    maxValue: 1
                    minValue: 0
                    decimals: 2
                    valueComponent: compGroupParent.value_position
                    onValueFinalized: {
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
                    onClicked: {
                        if (_myBodySectionPersonalizing.controlPointOnParent !== checked)
                            _myBodySectionPersonalizing.controlPointOnParent=checked
                    }
                    Component.onCompleted:  {
                        if (_myBodySectionPersonalizing !== null && checked !== _myBodySectionPersonalizing.controlPointOnParent)
                            checked = _myBodySectionPersonalizing.controlPointOnParent
                    }
                }
            }
        }

        GroupBox {
            id: paramCPParent
            Layout.columnSpan: 2
            Layout.fillWidth : true
            ColumnLayout {
                anchors.fill: parent
                SpinSliderComponent {
                    id: usedBoneComp
                    title: "Used for Bone"
                    Layout.fillWidth : true
//                    Layout.columnSpan: 2
                    incValue: 0.1
                    maxValue: 1.0
                    minValue: 0.0
                    decimals: 1
                    updateValueWhileDragging: true
                    valueComponent: _used_Bone
                    onValueFinalized: {
                        _used_Bone = valueComponent
                        _myBodySectionPersonalizing.setUseBone( valueComponent)
                    }
                }
                SpinSliderComponent {
                    id: usedSkinComp
                    title: "Used for skin"
                    Layout.fillWidth : true
//                    Layout.columsnSpan: 2
                    incValue: 0.1
                    maxValue: 1.0
                    minValue: 0.0
                    decimals: 1
                    valueComponent: _used_Skin
                    updateValueWhileDragging: true
                    onValueFinalized: {
                        _used_Skin = valueComponent
                        _myBodySectionPersonalizing.setUseSkin( valueComponent)
                    }
                }
            }
        }

        GroupBox {
            title: "Component Properties"
            id: grpProp
            Layout.columnSpan: 2
            Layout.fillWidth : true
            Layout.fillHeight : true
            width: compGroupProp.width
//            anchors.margins: itemMargin
            Loader {
                id: compGroupProp
                sourceComponent: bodysegmentProperties
            }
        }





        Connections {
            target: _myBodySectionPersonalizing
            onCurrentComponentChanged: {
                comptype.currentIndex = comptype.find(_myBodySectionPersonalizing.currentComponentType)
                compparent.currentIndex = compparent.find(_myBodySectionPersonalizing.currentComponentParent)
                compCenterCheck.checked = _myBodySectionPersonalizing.centerScaleOnParent
                compCenterCheck.enabled = _myBodySectionPersonalizing.currentComponentParent !== "none"
                compGroupParent.checked = _myBodySectionPersonalizing.isDefinedFromParent
                compGroupParent.value_position = _myBodySectionPersonalizing.currentComponentPosition
                compCpParent.checked = _myBodySectionPersonalizing.controlPointOnParent
                _used_Bone = _myBodySectionPersonalizing.useBone
                _used_Skin = _myBodySectionPersonalizing.useSkin
                if (currentsegment !== _myBodySectionPersonalizing.currentComponent) {
                    currentsegment = _myBodySectionPersonalizing.currentComponent
                    if (_myBodySectionPersonalizing.isCurrentSegment()) {
                        compGroupProp.sourceComponent = bodysegmentProperties
                    }
                    else {
                        compGroupProp.sourceComponent = bodysectionProperties
                    }

                }
            }
        }




    }


    Component.onCompleted: {
        adjustWindowSizeToContent(20, 20)
        height += 260
        width += 100
        setCurrentWindowSizeFixed()
    }




}



