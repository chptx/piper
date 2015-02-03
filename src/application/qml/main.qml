import QtQuick 2.3
import QtQuick.Controls 1.2
import QtQuick.Controls.Styles 1.3
import QtQuick.Layouts 1.1
import QtQuick.Dialogs 1.1
import Qt.labs.settings 1.0

ApplicationWindow {
    id: applicationWindow
    title: "Piper"
    visible: true
    x:settingsWindow.x
    y:settingsWindow.y
    width: settingsWindow.width
    height: settingsWindow.height

    style: ApplicationWindowStyle {
            background: null
        }

    Component.onCompleted: {
        context.modelFileChanged.connect(recentModels.onModelOpened)
        checkAction.trigger()
    }

    Component.onDestruction: {
        settingsWindow.x = applicationWindow.x
        settingsWindow.y = applicationWindow.y
        settingsWindow.width = applicationWindow.width
        settingsWindow.height = applicationWindow.height
    }

    Settings {
        id: settingsWindow
        category: "applicationWindow"
        property int x
        property int y
        property int width: 800
        property int height: 600
    }

    Settings {
        id: settings
        category: "application"
        property alias recentModels: recentModels.models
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
        id: openRecentAction
        onTriggered: {
            context.modelFile = source.text.toString()
        }
    }

    Action {
        id: clearRecentModelsAction
        text: qsTr("Clear recent")
        tooltip: qsTr("Clear recent models")
        onTriggered: recentModels.clear()
    }

    QtObject {
        id: recentModels
        property int maxRecentModels: 5
        property var models

        function onModelOpened() {
            var i=models.indexOf(context.modelFile)
            if (i!=-1) {
                models.splice(i,1)
            }
            models.unshift(context.modelFile)
            models=models.slice(0,maxRecentModels)
        }

        function clear() {
            models = []
        }

        onModelsChanged: {
            updateRecentModelsMenu()
        }

        function updateRecentModelsMenu() {
            menuRecentModels.clear()
            for (var i=0; i<models.length; i++) {
                var item = menuRecentModels.addItem(models[i])
                item.action=openRecentAction
            }
            menuRecentModels.addSeparator()
            menuRecentModels.addItem( "clear" ).action=clearRecentModelsAction
        }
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
            id: checkAction
            checkable: true
            text: qsTr("Check")
            tooltip: qsTr("Check the current model")
            onTriggered: {
                console.log("module check")
                moduleLoader.setSource("qrc:///module/check/Check.qml")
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
            id: sofaPositioningAction
            checkable: true
            text: qsTr("Sofa Positioning")
            tooltip: qsTr("Sofa Positioning")
            onTriggered: {
                moduleLoader.setSource("qrc:///module/sofaPositioning/sofaPositioning.qml")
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
            Menu {
                id: menuRecentModels
                title: qsTr("Recent models...")
            }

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

//    Rectangle {
//        clip: true
//        color: "lightgrey"
//        anchors.fill: parent
    RowLayout {
        anchors.fill: parent
            ColumnLayout {
                anchors.fill: parent
                GroupBox {
                    title:qsTr("Module")
                    ColumnLayout {
                        Button {
                            id: infoButton
                            action: checkAction
                        }
                        Button {
                            id: testSofaButton
                            action: testSofaAction
                        }
//                        Button {
//                            id: sofaPositioningButton
//                            action: sofaPositioningAction
//                        }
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
// }
    statusBar: StatusBar {
        RowLayout {
            Label { text: "Model:" }
            Label {
                id: modelStatus
                text: context.modelFile
            }
        }
    }

    FileDialog {
        id: openDialog
        title: qsTr("Open Model...")
        nameFilters: ["Model files (*.xml)"]
        onAccepted: {
            context.modelFile = openDialog.fileUrl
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


