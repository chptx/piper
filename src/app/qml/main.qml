import QtQuick 2.3
import QtQuick.Controls 1.2
import QtQuick.Layouts 1.1
import QtQuick.Dialogs 1.1

ApplicationWindow {
    id: applicationWindow
    visible: true
    width: 800
    height: 600
    title: "Piper"

    Action {
        id: openAction
        text: qsTr("Open")
        tooltip: qsTr("Open model")
        onTriggered: openDialog.open()
    }

    Action {
        id: saveAction
        text: qsTr("Save")
    }

    Action {
        id: quitAction
        text: qsTr("Quit")
        onTriggered: Qt.quit();
    }

    Action {
        id: aboutAction
        text: qsTr("About")
        onTriggered: aboutDialog.open()
    }

    Action {
        id: infoAction
        text: qsTr("Info")
        tooltip: qsTr("Display information on the current model")
    }

    menuBar: MenuBar {
        Menu {
            title: qsTr("&Model")
            MenuItem { action: openAction }
            MenuItem { action: saveAction }
            MenuItem { action: quitAction }
        }
        Menu {
            title: qsTr("&Help")
            MenuItem { action: aboutAction }
        }
    }

    toolBar: ToolBar {
        RowLayout {
            ToolButton { action: openAction }
            ToolButton { action: saveAction }
        }
    }

    RowLayout {
        anchors.fill: parent
        ColumnLayout {
            anchors.fill: parent
            GroupBox {
                title:qsTr("Module")
                ExclusiveGroup { id: moduleGroup }
                Button {
                    action: infoAction
                    exclusiveGroup: moduleGroup
                }
            }
            Loader {
                anchors.fill: parent
                id: moduleLoader
                active: false
            }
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
        icon: StandardIcon.Information
        title: "About"
        text: "About piper application, licence, version"
        standardButtons: StandardButton.Close
    }
}


