import QtQuick 2.3
import QtQuick.Controls 1.2
import QtQuick.Layouts 1.1
import QtQuick.Dialogs 1.1

ApplicationWindow {
    id: applicationWindow
    visible: true
    width: 800
    height: 600
    title: qsTr("Piper")

    Action {
        id: openAction
        text: qsTr("Open")
        tooltip: qsTr("Open model")
        onTriggered: openDialog.open()
    }

    RowLayout {
        anchors.fill: parent
        ToolBar {
            anchors.fill: parent
            GridLayout {
                columns: 2
                ToolButton { action: openAction }
                ToolButton {
                    text: qsTr("Save")
                }
                ToolButton {
                    text: qsTr("Info")
                }
                ToolButton {
                    text: qsTr("Export")
                }
                ToolButton {
                    text: qsTr("About")
                    onClicked: aboutDialog.open()
                }
                ToolButton {
                    text: qsTr("Exit")
                    onClicked: Qt.quit();
                }
            }
        }

        Label {
            text: qsTr("Hello World")
            anchors.centerIn: parent
        }

    }

    statusBar: StatusBar {
        RowLayout {
//            anchors.fill: parent
            Label { text: "Model:" }
            Label {
                id: modelStatus
                text: "None"
            }
        }
    }

    FileDialog {
        id: openDialog
        title: qsTr("Open Model...")
        selectFolder: true
        selectExisting: true
        onAccepted: {
            modelStatus.text = openDialog.folder
            context.modelDir = openDialog.folder.toString()
        }
    }

    MessageDialog {
        id: aboutDialog
        title: "About"
        text: "About piper application, licence, version"
        standardButtons: StandardButton.Close
    }
}


