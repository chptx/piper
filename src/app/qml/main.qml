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

    RowLayout {
        anchors.fill: parent
        ToolBar {
            anchors.fill: parent
            GridLayout {
                columns: 2
                ToolButton {
                    text: qsTr("Open")
                    tooltip: qsTr("Open model")
                    onClicked: dialogOpen.open()
                }
                ToolButton {
                    text: qsTr("Save")
                }
                ToolButton {
                    text: qsTr("Hello World")
                }
                ToolButton {
                    text: qsTr("Export")
                }
                ToolButton {
                    text: qsTr("About")
                    onClicked: dialogAbout.open()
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
                id: statusModel
                text: "None"
            }
        }
    }

    FileDialog {
        id: dialogOpen
        title: qsTr("Open Model...")
        selectFolder: true
        selectExisting: true
        onAccepted: {
            statusModel.text = dialogOpen.folder
            context.modelDir = dialogOpen.folder.toString()
        }
    }

    MessageDialog {
        id: dialogAbout
        title: "About"
        text: "About piper application, licence, version"
        standardButtons: StandardButton.Close
    }
}


