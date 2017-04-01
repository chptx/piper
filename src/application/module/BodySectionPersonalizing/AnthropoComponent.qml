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
                //                console.log("onAccepted " + name.text)
                name.spy = _myBodySectionPersonalizing.renameComponent(_myBodySectionPersonalizing.currentComponent, name.text)
                //                if (!(spy))
                //                    _warningDialog.open()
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
            Connections {
                target: _myBodySectionPersonalizing
                onCurrentComponentChanged: comptype.currentIndex = comptype.find(_myBodySectionPersonalizing.currentComponentType)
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



