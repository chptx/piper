import QtQuick 2.3
import QtQml 2.2
import QtQuick.Controls 1.4
import QtQuick.Controls.Styles 1.3
import QtQuick.Layouts 1.1
import QtQuick.Dialogs 1.1
import Qt.labs.settings 1.0

import Piper 1.0
import piper.Kriging 1.0
import piper.BodyDimTargetGen 1.0

import SofaBasics 1.0
import SofaApplication 1.0

import "qrc:///module//bodyDimTargetGen" 1.0

ApplicationWindow {

    //Update the value of memory usage in the status bar
    function onMemoryUsageUpdated( number ){
        memValue.text = number;
    }

    function onModuleChanged( moduleNameUpdated ){
        moduleName.text = moduleNameUpdated;
    }

    id: applicationWindow
    //title: "Piper "+Qt.application.version+" "+context.projectFile.toString()
    visible: true
    x:settingsWindow.x
    y:settingsWindow.y
    width: settingsWindow.width
    height: settingsWindow.height

    property int itemMargin: 10
    property string currentModuleName
    onCurrentModuleNameChanged: updateApplicationWindowTitle()

    function updateApplicationWindowTitle() {
        applicationWindow.title = "Piper "+Qt.application.version+" | "+currentModuleName+" Module";
    }

    property var sofaScene: SofaScene { }
    Connections {
        target: sofaScene
        onStatusChanged: {
            if (sofaScene.ready)
                context.setNotBusy();
            else
                context.setBusy();
        }
    }

    // used when going directly from the interactive positioning module to the positioning deformation module
    // tells the deformation module to start directly
    property bool physPosiDeformAutoLoadTarget: false

//    Connections {
//        target: context
//        onModelChanged: sofaScene.reload()
//    }

    Component.onCompleted: {
        SofaApplication.defaultInteractorName= "MoveCamera";
        context.projectFileChanged.connect(recentProjects.onProjectOpened);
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

     BodyDimTargetGen {
         id: myBodyDimTargetGen
     }

     ModelHistoryNameDialog {
         id: renameModelHistoryDialog
         title: qsTr("Rename the current model")
         text: context.currentModel
         onAccepted: context.renameCurrentModel(text)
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
        tooltip: qsTr("New Empty Project")
        shortcut: StandardKey.New
        onTriggered: {
            context.newEmptyProject()
            }
        }
    
    Action {
        id: openAction
        text: qsTr("Open")
        tooltip: qsTr("Open Project")
        iconSource: "qrc:///icon/document-open.png"
        shortcut: StandardKey.Open
        onTriggered: openDialog.open()
    }

    Action {
        id: openRecentAction
        onTriggered: {
            context.openProject(source.text.toString())
        }
    }

    Action {
        id: clearRecentProjectsAction
        text: qsTr("Clear recent")
        tooltip: qsTr("Clear recent projects")
        onTriggered: recentProjects.clear()
    }
//    Action {
//        id: debugAction
//        text: qsTr("Debug")
//        onTriggered: {
//            console.log("settings: "+settings.recentProjects+settings.recentProjects.length)
//            console.log("recentProjects: "+recentProjects.models+recentProjects.models.length)
//        }
//    }

    Settings {
        id: settings
        category: "application"
        property alias recentProjects: recentProjects.projects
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
        id: recentProjects
        property int maxRecentProjects: 5
        property string projects: ""

        function onProjectOpened() {
            if (context.projectFile.toString()==="")
                return
            var projectsList = projects.split(";")
            if (projectsList.length===1 && projectsList[0].length===0)
                projectsList=[]
            var projectString = Qt.resolvedUrl(context.projectFile)
            var i=projectsList.indexOf(projectString)
            if (i!==-1) {
                projectsList.splice(i,1)
            }
            projectsList.unshift(projectString)
            projectsList=projectsList.slice(0,maxRecentProjects)
            projects=projectsList.join(";")
        }

        function clear() {
            projects = ""
        }

        onProjectsChanged: {
            updateRecentProjectsMenu()
        }

        function updateRecentProjectsMenu() {
            var projectsList = projects.split(";")
            menuRecentProjects.clear()

            for (var i=0; i<projectsList.length; i++) {
                if (projectsList[i].length === 0)
                    continue;
                var item = menuRecentProjects.addItem(projectsList[i])
                item.action=openRecentAction
            }
            menuRecentProjects.addSeparator()
            menuRecentProjects.addItem( "clear" ).action=clearRecentProjectsAction
        }

        Component.onCompleted:  {
            updateRecentProjectsMenu();
        }

        Component.onDestruction: {
            settings.recentProjects=projects
        }

    }

    Action {
        id: saveAction
        text: qsTr("Save")
        tooltip: "Save project"
        shortcut: StandardKey.Save
        iconSource: "qrc:///icon/document-save.png"
        onTriggered: {
            if (context.projectFile.toString()==="")
                saveAsAction.trigger()
            else
                context.saveProject(context.projectFile.toString())
        }
    }

    Action {
        id: saveAsAction
        text: qsTr("Save as")
        iconSource: "qrc:///icon/document-save.png"
        onTriggered: saveAsDialog.open()
    }

    Action {
        id: importFEmodelAction
        text: qsTr("Import HBM from vendor files")
        tooltip: qsTr("Import a human body finite element model from vendor files (lsdyna, pamcrash,...)")
        onTriggered: importFEModelDialog.open()
    }
    Action {
        id: importGeomModelAction
        text: qsTr("Import HBM from .obj files")
        tooltip: qsTr("Import a human body skeleton model from obj files")
        onTriggered: importGeomModelDialog.open()
    }

     Action {
        id: importModelAction
        enabled: true
        text: qsTr("Import Piper HBM")
        tooltip: qsTr("Import a Piper model, geometry and metadata")
        onTriggered: importModelDialog.open()
    }
    
     Action {
        id: importTargetAction
        enabled: context.hasModel
        text: qsTr("Import targets")
        tooltip: qsTr("Import targets from file")
        onTriggered: importTargetDialog.open()
    }
    Action {
        id: clearTargetAction
        text: "&Clear target"
        tooltip: "Remove all targets from the application target list"
        onTriggered: context.clearTarget()
    }

    Action {
        id: importenvAction
        enabled: context.hasModel
        text: qsTr("Manage &environment models")
        tooltip: qsTr("Manage finite element environment models")
        onTriggered: importEnvModelDialog.open()
    }
    
    Action {
        id: exportFEmodelAction
        enabled: context.hasModel
        text: qsTr("Export HBM to vendor files")
        tooltip: qsTr("Export a human body finite element model copying/updating its original vendor files")
        onTriggered: exportDialog.open();
    }
    
    Action {
        id: exportModelAction
        enabled: context.hasModel
        text: qsTr("Export Piper model")
        tooltip: qsTr("Export Piper model, geometry and metadata")
        onTriggered: exportModelDialog.open();
    }
    
    Action {
        id: exportTargetAction
        text: qsTr("Export targets")
        tooltip: qsTr("Export targets to file")
        onTriggered: exportTargetDialog.open()
    }
    
    Action {
        id: quitAction
        text: qsTr("Quit")
        shortcut: StandardKey.Quit
        onTriggered: Qt.quit();
    }

    Action {
        id: moduleParameterAction
        text: "Modules parameters"
        tooltip: "Edit modules parameters"
        iconSource: "qrc:///icon/configure.png"
        onTriggered: moduleParameterDialog.open()
    }

    Action {
        id: aboutAction
        text: qsTr("About")
        onTriggered: aboutDialog.open()
    }

    Action {
        id: showLogPanelAction
        shortcut: "F3" // TODO make it context: Qt.ApplicationShortcut
        text: "Log Panel"
        tooltip: "show/hide log panel (F3)"
        checkable: true
        checked: logMessage.visible
        onTriggered: {
            logMessage.visible = !logMessage.visible;
        }
    }

    //Open the User manual
    Action {
        id: openUserManualAction
        text: qsTr("User Manual")
        shortcut: "F1"
        onTriggered:{
            //If the file doesn't exist
            if(context.htmlDocFound === false){
                //Print warning in log panel
                context.logWarning("No documentation found !");
            }else{
                //Open the documentation file
                Qt.openUrlExternally(context.applicationDirPath+"/../share/doc/piper/html/index.html"); 
            }   			
         }
    }

    Action {
        id: renameCurrentModelAction
        text: "Rename current model"
        onTriggered: {
            renameModelHistoryDialog.open()
        }
    }

    Action {
        id: reloadFEmeshAction
        text: "Reload FE mesh"
        onTriggered: {
            context.reloadFEMesh()
        }
    }

    Action {
        id: bodyDimTargetGenAction
        //checkable: true
        text: qsTr("BodyDimTargetGen")
        //iconSource: "qrc:///icon/module_personalizing_kriging.png"
        tooltip: qsTr("Compute Target ControlPoints positions based on anthropometric dimension")
        onTriggered: myBodyDimTargetGenDialog.open()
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
                contextVtkDisplay.RemoveNonpersistentActors();
                applicationWindow.currentModuleName=text;
                moduleLoader.setSource("qrc:///module/check/Check.qml");
            }
        }
         Action {
            id: krigingAction
            checkable: true
            text: qsTr("Kriging")
            iconSource: "qrc:///icon/module_personalizing_kriging.png"
            tooltip: qsTr("Compute kriging deformation of the current model based on ControlPoints")
            onTriggered: {
                contextVtkDisplay.RemoveNonpersistentActors();
                applicationWindow.currentModuleName=text;
                moduleLoader.setSource("qrc:///module/kriging/Kriging.qml");
            }
        }
        Action {
            id: vtkDisplayAction
            checkable: true
            text: qsTr("3D Display")
            iconSource : "qrc:///icon/module_VTKdisplay.png"
            tooltip : qsTr("Vtk 3D Display")
            onTriggered: {
                contextVtkDisplay.RemoveNonpersistentActors();
                applicationWindow.currentModuleName=text;
                moduleLoader.setSource("qrc:///module/vtkDisplay/vtkDisplay.qml");
            }
        }
        Action {
            id: metaEditorAction
            checkable: true
            text: qsTr("MetaEditor")
            tooltip: qsTr("MetaEditor")
            iconSource : "qrc:///icon/module_metadata_editor.png"
            onTriggered: {
                contextVtkDisplay.RemoveNonpersistentActors();
                applicationWindow.currentModuleName=text;
                moduleLoader.setSource("qrc:///module/metaEditor/metaEditor.qml");
            }
        }
        Action {
            id: physPositioningInteractiveAction
            checkable: true
            text: qsTr("Positioning")
            tooltip: qsTr("Physics based Interactive Positioning")
            iconSource: "qrc:///icon/module_physics_positioning_interactive.png"
            onTriggered: {
                contextVtkDisplay.RemoveNonpersistentActors();
                applicationWindow.currentModuleName=text;
                moduleLoader.setSource("qrc:///module/sofaPositioning/sofaPositioning.qml");
                onModuleChanged(physPositioningInteractiveAction.text);
            }
        }
        Action {
            id: physPositioningDeformationAction
            checkable: true
            text: qsTr("Deformation")
            tooltip: qsTr("Physics based Positioning Deformation")
            iconSource: "qrc:///icon/module_physics_positioning_deformation.png"
            onTriggered: {
                contextVtkDisplay.RemoveNonpersistentActors();
                applicationWindow.currentModuleName=text;
                moduleLoader.setSource("qrc:///module/sofaPositioning/sofaDeforming.qml");
            }
        }
        Action {
            id: physPositioningDeformationFEMAction
            checkable: true
            text: qsTr("Deformation FEM")
            tooltip: qsTr("Physics based Positioning Deformation")
            iconSource: "qrc:///icon/module_physics_positioning_deformation.png"
            onTriggered: {
                applicationWindow.currentModuleName=text;
                moduleLoader.setSource("qrc:///module/sofaPositioning/sofaDeformingFEM.qml");
            }
        }
         Action {
            id: scalingParameterAction
            checkable: true
            text: qsTr("Parameter")
            tooltip: qsTr("Scaling Parameter")
            iconSource: "qrc:///icon/module_parameter.png"
            onTriggered : {
                contextVtkDisplay.RemoveNonpersistentActors();
                applicationWindow.currentModuleName=text;
                moduleLoader.setSource("qrc:///module/scalingParameter/scalingParameter.qml");
            }
        }
         Action {
            id: meshoptimizingAction
            checkable: true
            text: qsTr("Mesh")
            tooltip: qsTr("Mesh Optimization")
            iconSource: "qrc:///icon/module_smoothing.png"
            onTriggered: {
                contextVtkDisplay.RemoveNonpersistentActors();
                applicationWindow.currentModuleName=text;
                moduleLoader.setSource("qrc:///module/meshOptimizing/meshOptimizing.qml");
            }
        }
         Action {
            id: iitModuleAction
            checkable: true
            text: qsTr("IITD Module")
            tooltip: qsTr("IITD Module")
            iconSource: "qrc:///icon/module_iitd.png"
            onTriggered: {
                contextVtkDisplay.RemoveNonpersistentActors();
                applicationWindow.currentModuleName=text;
                moduleLoader.setSource("qrc:///module/iitd/iitd.qml");
            }
        }
         Action {
            id: bodysectionModuleAction
            checkable: true
            text: qsTr("Body Section")
            tooltip: qsTr("Body Section")
            iconSource: "qrc:///icon/module_bodysection.png"
            onTriggered: {
                contextVtkDisplay.RemoveNonpersistentActors();
                moduleLoader.setSource("qrc:///module/BodySectionPersonalizing/BodySectionPersonalizing.qml")
                applicationWindow.title= "Piper "+Qt.application.version+" | "+bodysectionModuleAction.text+" Module"
            }
        }
        
        Action {
            id: contourDeformationAction
            checkable: true
            text: qsTr("Contour")
            tooltip: qsTr("Contour")
            iconSource: "qrc:///icon/module_contour_deformation.png"
            onTriggered: {
                contextVtkDisplay.RemoveNonpersistentActors();
                applicationWindow.currentModuleName=text;
                moduleLoader.setSource("qrc:///module/contourDeformation/contourDeformation.qml");
            }
        }
    }

            
    menuBar: MenuBar {
        Menu {
            enabled: !context.isBusy
            title: qsTr("&Project")
            MenuItem { action: newAction }
            MenuItem { action: openAction }

            Menu {
                id: menuRecentProjects
                title: qsTr("Recent projects...")
            }
            MenuSeparator { }
            MenuItem { action: saveAction }
            MenuItem { action: saveAsAction }
            MenuSeparator { }
            Menu {
                id: menuImport
                title: qsTr("Import...")
                MenuItem { action: importFEmodelAction }
                MenuItem { action: importGeomModelAction}
                MenuItem { action: importModelAction }
            }
            //MenuItem { action: importFEmodelAction }
            Menu {
                id: menuExport
                title: qsTr("Export...")
                MenuItem { action: exportFEmodelAction }
                MenuItem { action: exportModelAction }
            }
            //MenuItem { action: exportFEmodelAction }
            MenuSeparator { }
            MenuItem { action: importenvAction }
            MenuItem { action: moduleParameterAction }
            MenuSeparator { }
            MenuItem { action: quitAction }
        }
        Menu {
            enabled: !context.isBusy
            title: "Target"
            MenuItem { action: clearTargetAction }
            MenuItem { action: importTargetAction }
            MenuItem { action: exportTargetAction }
        }
        Menu {
            id: menuKriging
            enabled: !context.isBusy
            title: qsTr("Personalization")
            MenuItem { action: bodyDimTargetGenAction}
            MenuItem { action: loadCtrlPtSrcAction }
            MenuItem { action: loadCtrlPtDestAction }
            MenuItem { action: loadCtrlPtWeightAction }
            MenuItem { action: loadDBAction }
        }

        Menu {
            id: menuHistory
            enabled: !context.isBusy && context.hasModel
            title: qsTr("Model History")
            Menu {
                id: menuHistoryAction
                title: qsTr("History action...")
                MenuItem { action: renameCurrentModelAction }
                MenuItem { action: reloadFEmeshAction }
            }
            MenuSeparator { }
            Instantiator {
                id: instHistory
                model: context.historylist
                delegate: MenuItem {
                    text: modelData
//                    enabled: {
//                        console.log("i am here")
//                        if (modelData===context.currentModel) {
//                            enabled=true}
//                        else {
//                            enabled=false}
//                    }
                    onTriggered: {
                        context.setCurrentModel(modelData)
                    }
                }
                onObjectAdded: menuHistory.insertItem(index, object)
                onObjectRemoved: menuHistory.removeItem(object)
            }
            style: MenuStyle { //ttrying to make bold the current model
                itemDelegate {
                    label: Label {
                        font.bold: styleData.text==context.currentModel ? true : false
                        text: styleData.text
                    }
                }
            }
        }
        Menu {
            enabled: !context.isBusy
            title: qsTr("&Help")
            MenuItem { action: aboutAction }
            MenuItem { action: openUserManualAction }
        }
    }

    Component {
        id: moduleButtonStyle
        ButtonStyle {
            background : Rectangle {
                implicitWidth: 100
                border.width: 0
                color: control.checked ? "dimgray" : "transparent"
            }
            label: ColumnLayout {
                Image {
                    Layout.alignment: Qt.AlignHCenter
                    source: control.iconSource
                }
                Label {
                    Layout.alignment: Qt.AlignHCenter
                    text: control.text
                    font.bold: true
                    color: control.checked ? "white" : "black"
                }
            }
        }
    }

    RowLayout {
        anchors.fill: parent

        ColumnLayout {
            id: leftPanel
            width: 117
            Layout.fillHeight: true
            Layout.fillWidth: true
            anchors.top: parent.top 
            anchors.bottom: parent.bottom
            anchors.left: parent.left
            anchors.margins: 5
            enabled: !context.isBusy

            GridLayout {
                id: iconGrid
                Layout.alignment: Qt.AlignTop
                columnSpacing: 0
                columns: 3
                ToolButton { action: openAction }
                ToolButton { action: saveAction }
                ToolButton { action: moduleParameterAction }
            }

           ScrollView {
                implicitWidth: parent.width
                anchors.top: iconGrid.bottom
                anchors.bottom: logPanelButton.top
                anchors.margins: 0

               ColumnLayout {
                    spacing: 0
                    Button {
                        id: infoButton
                        action: checkAction
                        activeFocusOnPress: true
                        style: moduleButtonStyle
                    }
//                    Button {
//                        id: vtkDisplayButton
//                        action: vtkDisplayAction
//                        activeFocusOnPress: true
//                        style: moduleButtonStyle
//                    }
                    Button {
                        id: metaEditorButton
                        action: metaEditorAction
                        activeFocusOnPress: true
                        style: moduleButtonStyle
                    }
                    Button {
                        id: krigingButton
                        action: krigingAction
                        activeFocusOnPress: true
                        style: moduleButtonStyle
                    }
                    Button {
                        action: physPositioningInteractiveAction
                        activeFocusOnPress: true
                        style: moduleButtonStyle
                    }
                    Button {
                        action: physPositioningDeformationAction
                        activeFocusOnPress: true
                        style: moduleButtonStyle
                    }
                    Button {
                        action: physPositioningDeformationFEMAction
                        activeFocusOnPress: true
                        style: moduleButtonStyle
                    }
                    Button {
                        id: scalingparameterButton
                        action: scalingParameterAction
                        activeFocusOnPress: true
                        style: moduleButtonStyle
                    }
                    Button {
                        id: iitModuleButton
                        action: iitModuleAction
                        activeFocusOnPress: true
                        style: moduleButtonStyle
                    }
                    Button {
                        id: contourDeformationButton
                        action: contourDeformationAction
                        activeFocusOnPress: true
                        style: moduleButtonStyle
                    }
                    Button {
                        id: meshoptimizingButton
                        action: meshoptimizingAction
                        activeFocusOnPress: true
                        style: moduleButtonStyle
                    }
                    Button {
                        id: bodysectionButton
                        action: bodysectionModuleAction
                        activeFocusOnPress: true
                        style: moduleButtonStyle
                    }
                }
            }
        //}

        Button {
            id: logPanelButton
            anchors.bottom: leftPanel.bottom
            anchors.right: leftPanel.right
            anchors.left: leftPanel.left
            //anchors.rightMargin: itemMargin
            action: showLogPanelAction	
        }
    }

    SplitView {
            anchors.top: parent.top
            anchors.bottom: parent.bottom
        Layout.fillHeight: true
        Layout.fillWidth: true
        orientation: Qt.Vertical
        Loader {
            id: moduleLoader
            Layout.fillWidth: true
                Layout.fillHeight: true
                Layout.minimumHeight: 400
            enabled: !context.isBusy
        }

        TextArea {
            id: logMessage
                anchors.left: parent.left
                anchors.right: parent.right
            Layout.fillWidth: true
            Layout.minimumHeight: 100
            enabled: true
            textFormat: TextEdit.RichText
            frameVisible: true
            readOnly: true
            text: context.logMessage
            function scroll_to_bottom() {
                logMessage.__verticalScrollBar.value = logMessage.__verticalScrollBar.maximumValue
                return;
            }
                function onimportantMessageReceived() {
                visible=true;
            }
            Component.onCompleted: {
                context.logMessageChanged.connect(logMessage.scroll_to_bottom);
                    context.importantMessageReceived.connect(logMessage.onimportantMessageReceived);
                onHeightChanged.connect(logMessage.scroll_to_bottom);
            }

            ColumnLayout {
                anchors.top: parent.top
                anchors.right: parent.right
                anchors.margins: itemMargin
                width: 100
                ComboBox {
                    Layout.fillWidth: true
                    model: ListModel {
                        ListElement {text: "Default" }
                        ListElement {text: "Verbose"}
                        ListElement {text: "Very Verbose"}
                    }
                    currentIndex: context.verboseLevel()
                    onCurrentIndexChanged : {context.setVerboseLevel(currentIndex);}
                }
                Button {
                    Layout.fillWidth: true
                    text: "clear"
                    onClicked: {
                        context.clearLog();
                    }
                }

                states: State
                {
                    name: "closing"; 
                    when: {
                        logPanelButton.pressed == true;
                    }
                    PropertyChanges
                    {
                        target: logMessage;
                        height: 0;
                    }
                }

                transitions: Transition
                {
                    from: ""; to: "closing"; reversible: true
                    ParallelAnimation
                    {
                        NumberAnimation{ properties: "height"; duration: 500; easing.type: Easing.InOutQuad; }
                    }
                }
            }
            }//TextArea
    }//SplitView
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
            spacing: 20
            RowLayout {
                spacing: 5
                Label { 
                    id: moduleName
                    font.bold: true
                }
                /*Label {
                    text: "Module" 
                    font.bold: true 
                }*/
            }
            RowLayout {
                spacing: 5
                Label { text: "Project:" }
                Label {
                    id: projectStatus
                    text: {
                        if (context.projectFile.toString().length==0)
                            {font.italic=true; projectStatus.text = "not yet saved";}
                        else
                            {font.italic=false; projectStatus.text = context.projectFile;}
                    }
                }
            }
            RowLayout {
                spacing: 5
                Label { text: "Current Model:" }
                Label {
                    id:modelStatus
                    text: context.currentModel
                }
            }
            RowLayout {
                spacing: 5
                Label { text: "Current Memory Use: " }
                Label { 
                    id: memValue
                }
                Label { text: " Mb" }
            }
        }
    }

    ImportFEModelDialog {
        id: importFEModelDialog
        onAccepted: {
            context.importModel(importFEModelDialog.formatRulesFilePath, importFEModelDialog.modelRulesFilePath, importFEModelDialog.modelFilePath, importFEModelDialog.modelLengthUnit)
        }
    }

    ImportGeomModelDialog {
        id: importGeomModelDialog
        onAccepted: {
            context.importModel( qsTr(""), importGeomModelDialog.modelRulesFilePath, importGeomModelDialog.modelFolderPath, importGeomModelDialog.modelLengthUnit)
        }
    }

     BodyDimTargetGenDialog {
         id: myBodyDimTargetGenDialog
    }

    ImportEnvModelDialog {
        id: importEnvModelDialog
    }


    ModuleParameter {
        id: moduleParameterDialog
    }

    FileDialog {
        id: openDialog
        title: qsTr("Open Project...")
        nameFilters: ["Project files (*.ppj)"]
        onAccepted: {
            context.openProject(openDialog.fileUrl)
        }
    }

    FileDialog {
        id: importModelDialog
        title: qsTr("Open Piper model...")
        nameFilters: ["Piper model files (*.pmd)"]
        onAccepted: {
            context.loadModel(importModelDialog.fileUrl)
        }
    }
    
    FileDialog {
        id: importTargetDialog
        title: qsTr("Import Target...")
        nameFilters: ["Target files (*.ptt)"]
        onAccepted: {
            context.loadTarget(importTargetDialog.fileUrl)
        }
    }

    FileDialog {
        id: exportTargetDialog
        title: qsTr("Export Target...")
        selectExisting: false
        nameFilters: ["Target files (*.ptt)"]
        onAccepted: {
            context.saveTarget(exportTargetDialog.fileUrl)
        }
    }

    FileDialog {
        id: openCtrlPtSrc
        title: qsTr("Open source control point...")
        nameFilters: ["Model files (*.*)"]
onAccepted: {
         console.log("Open source control point")
         myKrigingCtrlPtLoader.loadCtrlPtSrc(openCtrlPtSrc.fileUrl)
        }
    }
    FileDialog {
        id: openCtrlPtDest
        title: qsTr("Open target control point...")
        nameFilters: ["Model files (*.*)"]
onAccepted: {
        console.log("Open target control point.")
            myKrigingCtrlPtLoader.loadCtrlPtDest(openCtrlPtDest.fileUrl)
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
        id: openDataBase
        title: qsTr("Open anthropometric database")
        nameFilters: ["Model files (*.xml)"]
onAccepted: {
        console.log("Open anthropometric database.")
        myBodyDimTargetGen.loadDB(openDataBase.fileUrl)
}

    }

    FileDialog {
        id: saveAsDialog
        title: qsTr("Save project as...")
        selectExisting: false
        nameFilters: ["Project files (*.ppj)"]
        onAccepted: {
            context.saveProject(saveAsDialog.fileUrl)
        }
    }
    
    FileDialog {
        id: exportModelDialog
        title: qsTr("save model as...")
        selectExisting: false
        nameFilters: ["Project files (*.pmd)"]
        onAccepted: {
            context.saveModel(exportModelDialog.fileUrl)
        }
    }
    
    FileDialog {
        id: exportDialog
        title: qsTr("Export FE model - Select the destination folder")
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


