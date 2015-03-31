import QtQuick 2.3
import QtQuick.Controls 1.2
import QtQuick.Controls.Styles 1.3
import QtQuick.Layouts 1.1
import QtQuick.Dialogs 1.1
import Qt.labs.settings 1.0
import piper.Kriging 1.0

import SofaBasics 1.0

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

    // sofa scene
    Scene {
        id: sofaScene
        asynchronous: true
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

     Kriging {
            id: myKrigingCtrlPtLoader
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
        id: newAction
        text: qsTr("New")
        tooltip: qsTr("New model")
        shortcut: StandardKey.New
        onTriggered: newModelDialog.open()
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
            context.openModel(source.text.toString())
        }
    }

    Action {
        id: clearRecentModelsAction
        text: qsTr("Clear recent")
        tooltip: qsTr("Clear recent models")
        onTriggered: recentModels.clear()
    }

//    Action {
//        id: debugAction
//        text: qsTr("Debug")
//        onTriggered: {
//            console.log("settings: "+settings.recentModels+settings.recentModels.length)
//            console.log("recentModels: "+recentModels.models+recentModels.models.length)
//        }
//    }


    Action {
        id: loadCtrlPtSrcAction
        text: qsTr("Load CtrlPtSrc")
        tooltip: qsTr("Load Source Control Point")
        onTriggered: openCtrlPtSrc.open()
    }

    Action {
        id: loadCtrlPtDestAction
        text: qsTr("Load CtrlPtDest")
        tooltip: qsTr("Load Target Control Point")
        onTriggered: openCtrlPtDest.open()
    }
    Action {
        id: loadCtrlPtWeightAction
        text: qsTr("Load CtrlPtWeight")
        tooltip: qsTr("Load Control Point Weight")
        onTriggered: openCtrlPtWeight.open()
    }

    QtObject {
        id: recentModels
        property int maxRecentModels: 5
//        property string models: []
        property string models: ""

        function onModelOpened() {
//            if (context.modelFile.toString()==="")
//                return
//            var i=models.indexOf(context.modelFile)
//            if (i!==-1) {
//                models.splice(i,1)
//            }
//            models.unshift(context.modelFile)
//            models=models.slice(0,maxRecentModels)
            models=context.modelFile
        }

        function clear() {
//            models = []
            models = ""
        }

        onModelsChanged: {
            updateRecentModelsMenu()
        }

        function updateRecentModelsMenu() {
            console.log("recentModels.updateRecentModelsMenu: " + models.length)
            menuRecentModels.clear()

//            for (var i=0; i<models.length; i++) {
//                var item = menuRecentModels.addItem(models[i])
//                item.action=openRecentAction
//            }
            var item = menuRecentModels.addItem(models)
            item.action=openRecentAction
            menuRecentModels.addSeparator()
            menuRecentModels.addItem( "clear" ).action=clearRecentModelsAction
        }
    }

    Action {
        id: saveAction
        text: qsTr("Save")
        shortcut: StandardKey.Save
        iconSource: "qrc:///icon/document-save.png"
        onTriggered: {
            if (context.modelFile.toString()==="")
                saveAsAction.trigger()
            else
                context.saveModel(context.modelFile)
        }
    }

    Action {
        id: saveAsAction
        text: qsTr("Save as")
        iconSource: "qrc:///icon/document-save.png"
        onTriggered: saveAsDialog.open()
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
            id: krigingAction
            checkable: true
            text: qsTr("kriging")
			tooltip: qsTr("Compute kriging deformation of the current model based on ControlPoints")
            onTriggered: {
                console.log("module kriging")
                moduleLoader.setSource("qrc:///module/Kriging/Kriging.qml")
            }
		}
        Action {
            id: sofaDisplayAction
            checkable: true
            text: qsTr("Sofa Display")
            tooltip: qsTr("Sofa Display")
            onTriggered: {
                moduleLoader.setSource("qrc:///module/sofaDisplay/SofaDisplay.qml")
            }
        }
        Action {
            id: sofaSmoothingAction
            checkable: true
            text: qsTr("Sofa Smoothing")
            tooltip: qsTr("Sofa Smoothing")
            onTriggered: {
                moduleLoader.setSource("qrc:///module/sofaSmoothing/sofaSmoothing.qml")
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
            enabled: !context.isBusy
            title: qsTr("&Model")
            MenuItem { action: newAction }
            MenuItem { action: openAction }
            MenuItem { action: loadCtrlPtSrcAction }
            MenuItem { action: loadCtrlPtDestAction }
            MenuItem { action: loadCtrlPtWeightAction }


            Menu {
                id: menuRecentModels
                title: qsTr("Recent models...")
            }
            MenuSeparator { }
            MenuItem { action: saveAction }
            MenuItem { action: saveAsAction }
            MenuSeparator { }
            MenuItem { action: quitAction }
        }
        Menu {
            enabled: !context.isBusy
            title: qsTr("&Help")
            MenuItem { action: aboutAction }
        }
    }

    toolBar: ToolBar {
        enabled: !context.isBusy
        RowLayout {
            ToolButton { action: openAction }
            ToolButton { action: saveAction }
//            ToolButton { action: debugAction }
        }
    }
    RowLayout {
        anchors.fill: parent
        spacing: 0
        enabled: !context.isBusy
        ColumnLayout {
            id: leftPanel
            anchors.top: parent.top
            anchors.bottom: parent.bottom
            Layout.minimumWidth: 100
            GridLayout {
                columns: 3
                ToolButton { action: openAction }
                ToolButton { action: saveAction }
            }
            GroupBox {
                anchors.bottom: parent.bottom
                anchors.left: parent.left
                anchors.right: parent.right
                GroupBox {
                    width: parent.width
                    anchors.top: parent.top
                    anchors.left: parent.left
                    anchors.right: parent.right
                    title:qsTr("Module")

                    ColumnLayout {
                        anchors.fill: parent
                        Button {
                            id: infoButton
                            Layout.fillWidth: true
                            action: checkAction
                        }
                        Button {
                            id: sofaDisplayButton
                            Layout.fillWidth: true
                            action: sofaDisplayAction
                        }
                        Button {
                            id: sofaSmoothingButton
                            Layout.fillWidth: true
                            action: sofaSmoothingAction
                        }
    //                        Button {
    //                            id: sofaPositioningButton
    //                            action: sofaPositioningAction
    //                        }
                        Button {
                            action: dummyAction
                            Layout.fillWidth: true
                        }
                    }
					Button {
						id: krigingButton
                        action: krigingAction
                    }
                    Button {
                        action: dummyAction
                    }
                }
            }
        }
        SplitView {
            Layout.fillHeight: true
            Layout.fillWidth: true
            orientation: Qt.Vertical
            Loader {
                id: moduleLoader
                asynchronous: false
                Layout.fillHeight: true
                Layout.fillWidth: true
                onStatusChanged: {
                    if (status === Loader.Null) console.log('moduleLoader: Null')
                    if (status === Loader.Loading) console.log('moduleLoader: Loading')
                    if (status === Loader.Ready) console.log('moduleLoader: Ready')
                    if (status === Loader.Error) console.log('moduleLoader: Error')
                }
            }
            TextArea {
                // TODO: scrollview should scroll to follow the content
                id: logMessage
                Layout.fillWidth: true
                Layout.minimumHeight: 100
                textFormat: TextEdit.RichText
                frameVisible: true
                readOnly: true
                text: context.logMessage
                Button {
                    text: "clear"
                    anchors.top: parent.top
                    anchors.right: parent.right
                    onClicked: {
                        context.clearLog();
                    }
                }
            }
        }
    }

    BusyIndicator {
        id: busyIndicator
        anchors.centerIn: parent
        width: 100
        height: width
        running: context.isBusy
    }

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
        id: newModelDialog
        title: qsTr("Select source model...")
        nameFilters: ["LS-Dyna (*.dyn *.k *.key *.xml)"]
        selectMultiple: true
        onAccepted: {
            context.newModel(newModelDialog.fileUrls)
            checkAction.trigger()
        }
    }

    FileDialog {
        id: openDialog
        title: qsTr("Open Model...")
        nameFilters: ["Model files (*.xml)"]
        onAccepted: {
            context.openModel(openDialog.fileUrl)
            checkAction.trigger()
        }
    }

     FileDialog {
        id: openCtrlPtSrc
        title: qsTr("Open source control point...")
        nameFilters: ["Model files (*.*)"]
onAccepted: {
         console.log("Open source control point")


         myKrigingCtrlPtLoader.loadCtrlPtSrc(openCtrlPtSrc.fileUrl)
         //   context.openModel(openDialog.fileUrl)
        }
    }
    FileDialog {
        id: openCtrlPtDest
        title: qsTr("Open target control point...")
        nameFilters: ["Model files (*.*)"]
onAccepted: {
        console.log("Open target control point.")

            myKrigingCtrlPtLoader.loadCtrlPtDest(openCtrlPtDest.fileUrl)
         //   context.openModel(openDialog.fileUrl)
        }
    }
    FileDialog {
        id: openCtrlPtWeight
        title: qsTr("Open control point weights...")
        nameFilters: ["Model files (*.*)"]
onAccepted: {
        console.log("Open control point weights.")

        myKrigingCtrlPtLoader.loadCtrlPtNugget(openCtrlPtWeight.fileUrl)
         
        }
    }

    FileDialog {
        id: saveAsDialog
        title: qsTr("Save model as...")
        selectExisting: false
        nameFilters: ["Model files (*.xml)"]
        onAccepted: {
            context.saveModel(saveAsDialog.fileUrl)
        }
    }

    MessageDialog {
        id: aboutDialog
        icon: StandardIcon.Information
        title: "About"
        text: "Piper application\n"
              +"version "+Qt.application.version+"\n"
              +"licence LGPL v3"
        standardButtons: StandardButton.Close
    }
}


