import QtQuick 2.3
import QtQuick.Controls 1.2
import QtQuick.Controls.Styles 1.3
import QtQuick.Layouts 1.1
import QtQuick.Dialogs 1.1

ApplicationWindow {
    id: applicationWindow
    visible: true
    width: 800
    height: 600
    title: "Piper"

    style: ApplicationWindowStyle {
            background: null
        }

    Component.onCompleted: {
        infoAction.trigger()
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
            id: testSofaAction
            checkable: true
            text: qsTr("test Sofa")
            tooltip: qsTr("Test Sofa")
            onTriggered: {
                moduleLoader.setSource("qrc:///module/testSofa/testSofa.qml")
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
                        id: testSofaButton
                        action: testSofaAction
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


