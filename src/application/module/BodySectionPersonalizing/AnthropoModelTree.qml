import Qt.labs.settings 1.0
import QtQuick.Dialogs 1.2
import QtQuick 2.3
import QtQuick.Window 2.2
import QtQuick.Controls 1.4
import QtQuick.Layouts 1.2
import QtQml.Models 2.2

import Piper 1.0
import piper.BodySectionPersonalizing 1.0
import piper.AnthropoModelDisplay 1.0

ModuleToolWindow
{
    title: "Anthropometric Model"
    //width : childrenRect.width + 20
    height : childrenRect.height + 20
    id: window
    property string currentComponent :""

    property BodySectionPersonalizing _myBodySectionPersonalizing
    property AnthropoModelDisplay _myAnthropoModelDisplay
    property MessageDialog _warningDialog



    function getIndexFromName(name) {
        var indexes = mytree.model.getAllIndexes()
        for(var i = 0; i < indexes.length; i ++){
            var index = indexes[i]
            var curname = mytree.model.get(index).name
            if (curname === name)
                return index
        }
        return index
    }

    function expandAll(){
        var indexes = mytree.model.getAllIndexes()
        for(var i = 0; i < indexes.length; i ++){
            mytree.expand(indexes[i])
        }
    }


    Connections {
        target: _myBodySectionPersonalizing
        onCurrentComponentChanged: {
            console.log("onCurrentComponentChanged tree " + window.currentComponent)
            if (visible)
                window.currentComponent = _myBodySectionPersonalizing.currentComponent
        }
    }
    onCurrentComponentChanged: {
        console.log("window.currentComponent set " + window.currentComponent)
        _myBodySectionPersonalizing.setCurrentComponent(window.currentComponent)
        if (window.currentComponent!=="") {
            mytree.selection.setCurrentIndex(getIndexFromName(window.currentComponent), ItemSelectionModel.ClearAndSelect)
        }
        else {
            mytree.selection.clearCurrentIndex()
        }
    }

    onVisibleChanged: {
        if (!visible) {
            anthropoComponent.close()
            window.currentComponent = ""
        }
    }

    AnthropoComponent {
        id: anthropoComponent
    }

    Menu { id: contextMenuTreeView
        MenuItem {
            action: editComponent
        }
        MenuItem {
            action: deleteComponent
        }
        MenuItem {
            action: deleteComponentAndChild
        }
    }
    ColumnLayout {
        anchors.fill: parent
        anchors.margins : itemMargin
        Button {
            id: loadButton
            Layout.fillWidth : true
            action: importAnthropoModel
        }
        Button {
            id: exportButton
            Layout.fillWidth : true
            action: exportAction
        }
        Button {
            id: newCompButton
            Layout.fillWidth : true
            action: newComponent
        }

        TreeView {
            id: mytree
            anchors.left: parent.left
            anchors.right: parent.right
            anchors.bottom: parent.bottom
            anchors.top: newCompButton.bottom
            Layout.fillWidth : true
            Layout.fillHeight: true
//            height: 320

//            anchors.margins : itemMargin
            TableViewColumn {
                title: "Name"
                role: "name"
                width: 200
            }
            TableViewColumn {
                title: "Type"
                role: "type"
                width: 100
            }
            model: _myBodySectionPersonalizing.anthropoTree
            onModelChanged: {
                    console.log("window.onModelChanged " + window.currentComponent + " - " + _myBodySectionPersonalizing.currentComponent)
                    expandAll()
                    if (_myBodySectionPersonalizing.currentComponent!=="") {
                        window.currentComponent = _myBodySectionPersonalizing.currentComponent
                        mytree.selection.setCurrentIndex(getIndexFromName(window.currentComponent), ItemSelectionModel.ClearAndSelect)
                    }
                    else {
                        mytree.selection.clearCurrentIndex()
                    }
            }
            selectionMode: SelectionMode.SingleSelection
            selection: ItemSelectionModel {
                model: mytree.model
                onCurrentChanged: {
                    console.log("INDEX onCurrentChanged")
                        if (currentIndex.valid) {
                            window.currentComponent = model.get(currentIndex).name
                        }
                        else {
                            window.currentComponent = ""
                        }
                }
            }
            onDoubleClicked: isExpanded(index) ? collapse(index) : expand(index)
            itemDelegate: Item {
                Text {
                    anchors.verticalCenter: parent.verticalCenter
                    color: {
                        mytree.model.get(styleData.index).defined ? "black" : "red"
                    }
                    text: styleData.value
                }
            }
            rowDelegate: Item {
                Rectangle {
                    anchors {
                        left: parent.left
                        right: parent.right
                        verticalCenter: parent.verticalCenter
                    }
                    height: parent.height
                    color: styleData.selected ? 'lightblue' : 'white'
                    MouseArea {
                        anchors.fill: parent
                        acceptedButtons: Qt.RightButton
                        propagateComposedEvents: true
                        onReleased: {
                            if (styleData.selected) {
                                if (mouse.button === Qt.RightButton) {
                                    contextMenuTreeView.popup()
                                }//if
                            }//if
                            mouse.accepted = false
                        }//onReleased
                    }//MouseArea
                }//Rectangle
            }//rowDelegate
        }

    }
    Component.onCompleted: {
        adjustWindowSizeToContent(20, 20)
        height += 240;
        width += 200;
        anthropoComponent._myBodySectionPersonalizing = _myBodySectionPersonalizing
        anthropoComponent._myAnthropoModelDisplay = _myAnthropoModelDisplay
        anthropoComponent._warningDialog = _warningDialog
    }

    Action {
        id: newComponent
        text: qsTr("New Component")
        onTriggered:
            nameComponentDialog.open()
    }
    Action {
        id: editComponent
        text: qsTr("Edit Component")
        onTriggered:
            anthropoComponent.show()
    }
    Action {
        id: deleteComponent
        text: qsTr("Delete Component")
        onTriggered: {
            _myBodySectionPersonalizing.deleteComponent(window.currentComponent)
        }
    }
    Action {
        id: deleteComponentAndChild
        text: qsTr("Delete Component and Child")
        onTriggered:
            _myBodySectionPersonalizing.deleteComponentAndChild(window.currentComponent)
    }

    Dialog {
        id: nameComponentDialog
        title: qsTr("Name of the new Component")
        standardButtons: StandardButton.Ok | StandardButton.Cancel
        property bool spy
        onAccepted: {
            if (newname.text.length > 0) {
                spy = _myBodySectionPersonalizing.newComponent(newname.text, newtypeCombo.textAt(newtypeCombo.currentIndex))
                if (!spy)
                    _warningDialog.open()
            }
        }
        onVisibleChanged: {
            if (visible == true) {
                newname.text=""
            }
        }
        RowLayout {
            width: parent.width
            TextField {
                id: newname
                Layout.fillWidth: true
                focus: true
                text: ""
            }
            ComboBox {
                id: newtypeCombo
                Layout.fillWidth: true
                model: [ "SEGMENT", "SECTION" ]
                Component.onCompleted: width=120
            }

        }
        Component.onCompleted: {
            width=500;
            newname.text=""
            newtypeCombo.currentIndex=0
        }
    }


    Action {
        id: importAnthropoModel
        text: qsTr("Import Anthropo. Model")
        tooltip: qsTr("Import Anthropometric Model")
        onTriggered: {
            openBodySectionDialog.open()
        }
    }
    FileDialog {
        id: openBodySectionDialog
        title: qsTr("Export Anthropo. Model")
        nameFilters: [ "xml files (*.xml)" ]
        onAccepted:{
            myBodySectionPersonalizing.importAnthropoModel(openBodySectionDialog.fileUrl)
            settings.recentAnthroModelImportFolder = folder
        }
        onVisibleChanged:
        {
            if(visible)
                if(context.doFolderExist(settings.recentAnthroModelImportFolder))
                    folder = settings.recentAnthroModelImportFolder
        }
    }
    Action {
        id: exportAction
        text: qsTr("Export Body Section")
        onTriggered: exportBodySectionDialog.open()
    }

    FileDialog {
        id: exportBodySectionDialog
        title: qsTr("export Body Section file")
        selectExisting: false
        nameFilters: [ "xml files (*.xml)" ]
        onAccepted:{
            settings.recentAnthroModelImportFolder = folder
            myBodySectionPersonalizing.exportAnthropoModel(exportBodySectionDialog.fileUrl)
        }
        onVisibleChanged:
        {
            if(visible)
                if(context.doFolderExist(settings.recentAnthroModelImportFolder))
                    folder = settings.recentAnthroModelImportFolder
        }
    }

    Settings
    {
        id: settings
        category: "application"
        property url recentAnthroModelImportFolder
    }

}



