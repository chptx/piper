import QtQuick 2.3
import QtQml 2.2
import QtQuick.Controls 1.2
import QtQuick.Controls.Styles 1.3
import QtQuick.Layouts 1.1
import QtQuick.Dialogs 1.1
import Qt.labs.settings 1.0
import piper.Kriging 1.0
import piper.BodyDimPers 1.0

import SofaBasics 1.0

ApplicationWindow {
    id: applicationWindow
    title: "Piper"
    visible: true
    x:settingsWindow.x
    y:settingsWindow.y
    width: settingsWindow.width
    height: settingsWindow.height

    property int itemMargin: 10

    style: ApplicationWindowStyle {
            background: null
        }

    property var sofaScene: SofaApplication.scene

//    Connections {
//        target: context
//        onModelChanged: sofaScene.reload()
//    }

    Component.onCompleted: {
        SofaApplication.defaultInteractorName= "MoveCamera";
        context.modelFileChanged.connect(recentModels.onModelOpened);
        checkAction.trigger();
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

     BodyDimPers {
         id: myBodyDimPers
     }


    Settings {
        id: settingsWindow
        category: "applicationWindow"
        property int x
        property int y
        property int width: 800
        property int height: 600
    }

    Action {
        id: newAction
        text: qsTr("New")
        tooltip: qsTr("New model")
        shortcut: StandardKey.New
        onTriggered: newModelDialog.open()
    }

	Action {
        id: modelPropertiesAction
        text: qsTr("Properties")
        tooltip: qsTr("Model Properties")
        //shortcut: StandardKey.New
        onTriggered: modelPropertiesDialog.open()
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

    Settings {
        id: settings
        category: "application"
        property alias recentFiles: recentModels.models
    }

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
    Action {
        id: loadDBAction
        text: qsTr("Load DataBase")
        tooltip: qsTr("Load anthropometric DataBase")
        onTriggered: openDataBase.open()
    }

    QtObject {
        id: recentModels
        property int maxRecentModels: 5
        property string models: ""

        function onModelOpened() {
            if (context.modelFile.toString()==="")
                return
            var modelsList = models.split(";")
            if (modelsList.length===1 && modelsList[0].length===0)
                modelsList=[]
            var modelString = Qt.resolvedUrl(context.modelFile)
            var i=modelsList.indexOf(modelString)
            if (i!==-1) {
                modelsList.splice(i,1)
            }
            modelsList.unshift(modelString)
            modelsList=modelsList.slice(0,maxRecentModels)
            models=modelsList.join(";")
        }

        function clear() {
            models = ""
        }

        onModelsChanged: {
            updateRecentModelsMenu()
        }

        function updateRecentModelsMenu() {
            var modelsList = models.split(";")
            menuRecentModels.clear()

            for (var i=0; i<modelsList.length; i++) {
                if (modelsList[i].length === 0)
                    continue;
                var item = menuRecentModels.addItem(modelsList[i])
                item.action=openRecentAction
            }
            menuRecentModels.addSeparator()
            menuRecentModels.addItem( "clear" ).action=clearRecentModelsAction
        }

        Component.onCompleted:  {
            updateRecentModelsMenu();
        }

        Component.onDestruction: {
            settings.recentFiles=models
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
                context.saveModel(context.modelFile.toString())
        }
    }

    Action {
        id: saveAsAction
        text: qsTr("Save as")
        iconSource: "qrc:///icon/document-save.png"
        onTriggered: saveAsDialog.open()
    }

    Action {
        id: exportAction
        text: qsTr("Export Model")
        onTriggered: exportDialog.open();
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

    Action {
        id: showLogPanelAction
        shortcut: "F3"
        text: "Log Panel"
        tooltip: "show/hide log panel (F3)"
        checkable: true
        checked: logMessage.visible
        onTriggered: {
            logMessage.visible = !logMessage.visible;
        }
    }

    ExclusiveGroup {
        id: moduleGroup
        Action {
            id: checkAction
            checkable: true
            text: qsTr("Check")
            iconSource: "qrc:///icon/module_check.png"
            tooltip: qsTr("Check the current model")
            onTriggered: {
                console.log("module check")
                moduleLoader.setSource("qrc:///module/check/Check.qml")
            }
        }
		 Action {
            id: krigingAction
            checkable: true
            text: qsTr("Kriging")
            iconSource: "qrc:///icon/module_personalizing_kriging.png"
			tooltip: qsTr("Compute kriging deformation of the current model based on ControlPoints")
            onTriggered: {
                console.log("Kriging module")
                moduleLoader.setSource("qrc:///module/kriging/Kriging.qml")
            }
		}
        Action {
            id: bodyDimPersAction
            checkable: true
            text: qsTr("BodyDimPers")
            iconSource: "qrc:///icon/module_personalizing_kriging.png"
			tooltip: qsTr("Compute Target ControlPoints positions based on anthropometric dimension")
            onTriggered: {
                console.log("BodyDimensionPersonalizing module")
                moduleLoader.setSource("qrc:///module/bodyDimPers/BodyDimPers.qml")
            }
		}
        Action {
            id: sofaDisplayAction
            checkable: true
            text: qsTr("3D Display")
            iconSource: "qrc:///icon/module_display.png"
            tooltip: qsTr("3D Display")
            onToggled: {
                if (checked){
                    moduleLoader.setSource("qrc:///module/sofaDisplay/sofaDisplay.qml")
                }
            }
        }
        Action {
            id: sofaSmoothingAction
            checkable: true
            text: qsTr("Sofa Smoothing")
            iconSource: "qrc:///icon/module_smoothing.png"
            tooltip: qsTr("Sofa Smoothing")
            onToggled: {
                if (checked)
                    moduleLoader.setSource("qrc:///module/sofaSmoothing/sofaSmoothing.qml")
            }
        }
        Action {
            id: sofaPositioningAction
            checkable: true
            text: qsTr("Positioning")
            tooltip: qsTr("Physics based Positioning")
            iconSource: "qrc:///icon/module_positioning_physics.png"
            onToggled: {
                if (checked)
                    moduleLoader.setSource("qrc:///module/sofaPositioning/sofaPositioning.qml")
            }
        }
         Action {
            id: scalingParameterAction
            checkable: true
            text: qsTr("Scaling Parameter")
            tooltip: qsTr("Scaling Parameter")
            iconSource: "qrc:///icon/module_parameter.png"
            onTriggered: {
                moduleLoader.setSource("qrc:///module/scalingParameter/scalingParameter.qml")
            }
        }
    }

    menuBar: MenuBar {
        Menu {
            enabled: !context.isBusy
            title: qsTr("&Model")
            MenuItem { action: newAction }
            MenuItem { action: openAction }


            Menu {
                id: menuRecentModels
                title: qsTr("Recent models...")
            }
			MenuItem { action: modelPropertiesAction }
            MenuSeparator { }
            MenuItem { action: saveAction }
            MenuItem { action: saveAsAction }
            MenuSeparator { }
            MenuItem { action: exportAction }
            MenuSeparator { }
            MenuItem { action: quitAction }
        }
        Menu {
            id: menuKriging
            enabled: !context.isBusy
            title: qsTr("Kriging")
            MenuItem { action: loadCtrlPtSrcAction }
            MenuItem { action: loadCtrlPtDestAction }
            MenuItem { action: loadCtrlPtWeightAction }
            MenuItem { action: loadDBAction }
        }

        Menu {
            enabled: !context.isBusy
            title: qsTr("&Help")
            MenuItem { action: aboutAction }
        }
    }

    RowLayout {
        anchors.fill: parent
        spacing: 0
        Rectangle {
            clip: true
            color: "lightgrey"
            Layout.minimumWidth: 100
            Layout.fillHeight: true
            ColumnLayout {
                id: leftPanel
                anchors.fill: parent
                anchors.margins: 5
                enabled: !context.isBusy
                GridLayout {
                    id: iconGrid
                    Layout.alignment: Qt.AlignTop
                    columns: 4
                    ToolButton { action: openAction }
                    ToolButton { action: saveAction }
                }
                GroupBox {
                    width: parent.width
                    anchors.left: parent.left
                    anchors.right: parent.right
                    anchors.top: iconGrid.bottom
                    title:qsTr("Module")

                    ColumnLayout {
                        anchors.fill: parent
                        Button {
                            id: infoButton
                            action: checkAction
                            text: ""
                            style: ButtonStyle {
                                padding {
                                    left: 5
                                    right: 5
                                    top: 5
                                    bottom: 5
                                }
                            }
                        }
                        Button {
                            id: sofaDisplayButton
                            action: sofaDisplayAction
                            text: ""
                            style: ButtonStyle {
                                padding {
                                    left: 5
                                    right: 5
                                    top: 5
                                    bottom: 5
                                }
                            }
                        }
					//	Button {
					//		id: krigingButton
                     //   	action: krigingAction
                      //      text: ""
                       //     style: ButtonStyle {
                        //        padding {
                         //           left: 5
                          //          right: 5
                           //         top: 5
                            //        bottom: 5
                             //   }
                            //}
						//}
                        Button {
							id: bodyDimPersButton
                        	action: bodyDimPersAction
                            text: ""
                            style: ButtonStyle {
                                padding {
                                    left: 5
                                    right: 5
                                    top: 5
                                    bottom: 5
                                }
                            }
						}
                        Button {
                            id: sofaSmoothingButton
                            action: sofaSmoothingAction
                            text: ""
                            style: ButtonStyle {
                                padding {
                                    left: 5
                                    right: 5
                                    top: 5
                                    bottom: 5
                                }
                            }
                        }
						Button {
							id: sofaPositioningButton
                            action: sofaPositioningAction
                            text: ""
                            style: ButtonStyle {
                                padding {
                                    left: 5
                                    right: 5
                                    top: 5
                                    bottom: 5
                                }
                            }
                        }
                        Button {
                            id: scalingparameterButton
                            action: scalingParameterAction
                            text: ""
                            style: ButtonStyle {
                                padding {
                                    left: 5
                                    right: 5
                                    top: 5
                                    bottom: 5
                                }
                            }
                        }
                    }
                }
                Button {
                    anchors.bottom: leftPanel.bottom
                    anchors.right: leftPanel.right
                    action: showLogPanelAction
                }
            }
        }
        SplitView {
            Layout.fillHeight: true
            Layout.fillWidth: true
            orientation: Qt.Vertical
            Loader {
                id: moduleLoader
                Layout.fillHeight: true
                Layout.fillWidth: true
				Layout.minimumHeight: 100
                enabled: !context.isBusy
            }
            TextArea {
                // TODO: scrollview should scroll to follow the content
                id: logMessage
                Layout.fillWidth: true
                Layout.minimumHeight: 100
                enabled: true
                textFormat: TextEdit.RichText
                frameVisible: true
                readOnly: true
                text: context.logMessage
                Button {
                    text: "clear"
                    anchors.top: parent.top
                    anchors.topMargin: itemMargin
                    anchors.right: parent.right
                    anchors.rightMargin: itemMargin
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

    NewModelDialog {
        id: newModelDialog
        onAccepted: {
            context.newModel(newModelDialog.formatRulesFilePath, newModelDialog.modelRulesFilePath, newModelDialog.modelFilePath, newModelDialog.modelLengthUnit)
        }
    }

    ModelPropertiesDialog {
        id: modelPropertiesDialog
        onAccepted: {
            context.setModelProperties(modelPropertiesDialog.modelLengthUnit)
        }
    }

//    FileDialog {
//        id: newModelDialog
//        title: qsTr("Select source model...")
//        nameFilters: ["*.*","LS-Dyna (*.dyn *.k *.key *.xml)"]
//        selectMultiple: true
//        onAccepted: {
//            context.newModel(newModelDialog.fileUrls)
//        }
//    }

    FileDialog {
        id: openDialog
        title: qsTr("Open Model...")
        nameFilters: ["Model files (*.xml)"]
        onAccepted: {
            context.openModel(openDialog.fileUrl)
        }
    }

     FileDialog {
        id: openCtrlPtSrc
        title: qsTr("Open source control point...")
        nameFilters: ["Model files (*.*)"]
onAccepted: {
        busyIndicator:true
         console.log("Open source control point")
         myKrigingCtrlPtLoader.loadCtrlPtSrc(openCtrlPtSrc.fileUrl)
         busyIndicator:false
         //   context.openModel(openDialog.fileUrl)
        }
    }
    FileDialog {
        id: openCtrlPtDest
        title: qsTr("Open target control point...")
        nameFilters: ["Model files (*.*)"]
onAccepted: {
                busyIndicator:true
        console.log("Open target control point.")
            myKrigingCtrlPtLoader.loadCtrlPtDest(openCtrlPtDest.fileUrl)
               busyIndicator:false
         //   context.openModel(openDialog.fileUrl)
        }
    }
    FileDialog {
        id: openCtrlPtWeight
        title: qsTr("Open control point weights...")
        nameFilters: ["Model files (*.*)"]
onAccepted: {
                        busyIndicator:true
        console.log("Open control point weights.")
        myKrigingCtrlPtLoader.loadCtrlPtNugget(openCtrlPtWeight.fileUrl)
                            busyIndicator:false
        }
    }

    FileDialog {
        id: openDataBase
        title: qsTr("Open anthropometric database")
        nameFilters: ["Model files (*.xml)"]
onAccepted: {
            busyIndicator:true
        console.log("Open anthropometric database.")
        myBodyDimPers.loadDB(openDataBase.fileUrl)
                            busyIndicator:false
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

     FileDialog {
        id: exportDialog
        title: qsTr("export model in directory")
		selectMultiple: true
        selectExisting: true
		selectFolder: true
        onAccepted: {
            context.exportModel(exportDialog.fileUrl)
        }
    }
	
	MessageDialog {
        id: aboutDialog
        icon: StandardIcon.Information
        title: "About"
        text: "Piper application\n"
              +"version "+Qt.application.version+"\n"
              +"licence GPL v3"
        standardButtons: StandardButton.Close
    }
}


