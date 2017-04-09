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
    property double _windowheight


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
                    warningDialog.open()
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
                if (_myBodySectionPersonalizing !== null)
                    find(_myBodySectionPersonalizing.currentComponentParent)
            }
            onModelChanged: {
                compparent.currentIndex=-1
                //compparent.currentIndex = compparent.find(_myBodySectionPersonalizing.currentComponentParent)
                console.log("onModelChanged new index " + compparent.currentIndex)
            }

            onCurrentIndexChanged:  {
                if (_myBodySectionPersonalizing !== null && currentIndex > -1 && _myBodySectionPersonalizing.currentComponentParent !== textAt(currentIndex)) {
                    console.log("set currentComponentParent " + textAt(currentIndex))
                    _myBodySectionPersonalizing.currentComponentParent = textAt(currentIndex)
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
            GridLayout {
                anchors.fill: parent
                anchors.margins : itemMargin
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
            title: "Component Properties"
            id: grpProp
            Layout.columnSpan: 2
            Layout.fillWidth : true
            Layout.fillHeight : true
            width: compGroupProp.width
            anchors.margins: itemMargin
            Loader {
                id: compGroupProp
                sourceComponent: bodysegmentProperties
            }
        }





        Connections {
            target: _myBodySectionPersonalizing
            onCurrentComponentChanged: {
                console.log("new current " + _myBodySectionPersonalizing.currentComponent)
                comptype.currentIndex = comptype.find(_myBodySectionPersonalizing.currentComponentType)
                compparent.currentIndex = compparent.find(_myBodySectionPersonalizing.currentComponentParent)
                compCenterCheck.checked = _myBodySectionPersonalizing.centerScaleOnParent
                compCenterCheck.enabled = _myBodySectionPersonalizing.currentComponentParent !== "none"
                compGroupParent.checked = _myBodySectionPersonalizing.isDefinedFromParent
                positionComp.valueComponent = _myBodySectionPersonalizing.currentComponentPosition
                compCpParent.checked = _myBodySectionPersonalizing.controlPointOnParent
                if (_myBodySectionPersonalizing.isCurrentSegment()) {
                    compGroupProp.sourceComponent = bodysegmentProperties
//                    minimumWidth=width;minimumHeight=_windowheight - 0;
//                    maximumWidth=width;maximumHeight=_windowheight - 0
//                    height = _windowheight - 0
                }
                else {
                    compGroupProp.sourceComponent = bodysectionProperties
//                    minimumWidth=width;minimumHeight=_windowheight + 0;
//                    maximumWidth=width;maximumHeight=_windowheight + 0
//                    height = _windowheight + 0
                }
            }
        }




    }


    Component.onCompleted: {
        adjustWindowSizeToContent(20, 20)
        _windowheight = height + 260
        height = _windowheight
        width += 180;
        setCurrentWindowSizeFixed()
    }




}



