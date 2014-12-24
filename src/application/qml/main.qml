import QtQuick 2.3
import QtQuick.Controls 1.2
import QtQuick.Layouts 1.1
import QtQuick.Dialogs 1.1
import Qt.labs.settings 1.0

ApplicationWindow {
    id: applicationWindow
    title: "Piper"
    visible: true
    x:settings.x
    y:settings.y
    width: settings.width
    height: settings.height

    Component.onCompleted: {
        infoAction.trigger()
    }

    Component.onDestruction: {
        settings.x = applicationWindow.x
        settings.y = applicationWindow.y
        settings.width = applicationWindow.width
        settings.height = applicationWindow.height
    }

    Settings {
        id: settings
        category: "applicationWindow"
        property int x
        property int y
        property int width: 800
        property int height: 600
    }

    Action {
        id: openAction
        text: qsTr("Open")
        tooltip: qsTr("Open model")
        iconSource: "qrc:///icon/document-open.png"
        shortcut: StandardKey.Open
        onTriggered: openDialog.open()
    }

    Action {
        id: saveAction
        text: qsTr("Save")
        shortcut: StandardKey.Save
        iconSource: "qrc:///icon/document-save.png"
    }

    Action {
        id: quitAction
        text: qsTr("Quit")
        shortcut: StandardKey.Quit
        onTriggered: Qt.quit();
    }

    Action {
        id: aboutAction
        text: qsTr("About")
        onTriggered: aboutDialog.open()
    }

    ExclusiveGroup {
        id: moduleGroup
        Action {
            id: infoAction
            checkable: true
            text: qsTr("Info")
            tooltip: qsTr("Display information on the current model")
            onTriggered: {
                console.log("module info")
                moduleLoader.setSource("qrc:///module/info/Info.qml")
            }
        }
        Action {
            id: dummyAction
            checkable: true
            text: "dummy"
            onTriggered: {
                console.log("module dummy")
                moduleLoader.setSource("")
            }
        }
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
                ColumnLayout {
                    Button {
                        id: infoButton
                        action: infoAction
                    }
                    Button {
                        action: dummyAction
                    }
                }
            }
        }
        Loader {
            id: moduleLoader
            Layout.fillHeight: true
            Layout.fillWidth: true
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
        nameFilters: ["Model files (*.xml)"]
        onAccepted: {
            modelStatus.text = openDialog.fileUrl
            context.modelFile = openDialog.fileUrl.toString()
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


