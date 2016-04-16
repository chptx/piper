import QtQuick 2.3
import QtQuick.Controls 1.2
import QtQuick.Layouts 1.0
import QtQuick.Dialogs 1.2

import VtkQuick 1.0
import piper.VtkDisplay 1.0

import piper.AnsurPersonalizing 1.0
import "qrc:///qml"

Item {

    AnsurPersonalizing {
        id: myAnsurPersonalizing
    }

    Component.onCompleted: {
        visible = true;
    }

    property int margin: 10
    SplitView {
        anchors.fill: parent
        orientation: Qt.Horizontal
        Rectangle{
            id: visDisplay
            Layout.minimumWidth : 400
            Layout.fillHeight : true
            Layout.fillWidth : true
            color : "black"
            Component.onCompleted : {
                visible = true;
            }
            VtkRenderWindow{
                id: ansurRenderWindow
                objectName : "ansurRenderWindow"
                anchors.fill : parent
                Component.onCompleted : {
                    ansurDisplay.frameBuffer = Qt.binding(function(){ return ansurRenderWindow })
                    ansurDisplay.initialize()
                    ansurDisplay.loadContextData()
                    ansurDisplay.display()
                }
            }

        }

        Rectangle {
            id: optimGUI
            width: 300
            color: "#aaa2a2"
            Layout.minimumWidth: 300
            Layout.fillHeight: true
            anchors.top: parent.top
            anchors.right: parent.right

            Button {
                anchors.top: buttonapply.bottom
                anchors.topMargin: margin
                anchors.right: parent.right
                anchors.rightMargin: margin
                action: importAnsurSection
            }
        }
    }


    Action {
        id: importAnsurSection
        text: qsTr("ANSUR_controlpoints")
        shortcut: StandardKey.Refresh
        onTriggered:
            openANSURDialog.open()
    }

    FileDialog {
        id: openANSURDialog
        title: qsTr("open ANSUR_Section file")
        onAccepted: {
            myAnsurPersonalizing.importAnsurSection(openANSURDialog.fileUrl)
        }
    }

}
