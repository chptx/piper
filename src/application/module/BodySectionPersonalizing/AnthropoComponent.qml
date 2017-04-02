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

        Connections {
            target: _myBodySectionPersonalizing
            onCurrentComponentChanged: {
                comptype.currentIndex = comptype.find(_myBodySectionPersonalizing.currentComponentType)
                compparent.currentIndex = compparent.find(_myBodySectionPersonalizing.currentComponentParent)
                compCenterCheck.checked = _myBodySectionPersonalizing.centerScaleOnParent
                compCenterCheck.enabled = _myBodySectionPersonalizing.currentComponentParent !== "none"
            }
        }


    }


    Component.onCompleted: {
        adjustWindowSizeToContent(20, 20)
        //        height += 240;
        width += 200;
        setCurrentWindowSizeFixed()
    }

}



