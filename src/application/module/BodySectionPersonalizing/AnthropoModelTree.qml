import Qt.labs.settings 1.0
import QtQuick.Dialogs 1.2
import QtQuick 2.3
import QtQuick.Window 2.2
import QtQuick.Controls 1.4
import QtQuick.Layouts 1.2
import QtQml.Models 2.2

import Piper 1.0
import piper.BodySectionPersonalizing 1.0

ModuleToolWindow
{
    title: "Anthropometric Model"
    //width : childrenRect.width + 20
    height : childrenRect.height + 20
    id: window
    property string currentComponent :""

    property BodySectionPersonalizing _myBodySectionPersonalizing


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
            //            console.log("_myBodySectionPersonalizing.currentComponent " + _myBodySectionPersonalizing.currentComponent)
            window.currentComponent = _myBodySectionPersonalizing.currentComponent
        }
    }
    onCurrentComponentChanged: {
        //        console.log("onCurrentComponentChanged " + window.currentComponent + " - " + getIndexFromName(window.currentComponent))
        _myBodySectionPersonalizing.setCurrentComponent(window.currentComponent)
        if (window.currentComponent!=="") {
            mytree.selection.setCurrentIndex(getIndexFromName(window.currentComponent), ItemSelectionModel.ClearAndSelect)
        }
        else {
            mytree.selection.clearCurrentIndex()
        }
    }

    onVisibleChanged: {
        window.currentComponent = ""
        if (!visible) {
            anthropoComponent.close()
        }
    }

    AnthropoComponent {
        id: anthropoComponent
    }

    Menu { id: contextMenuTreeView
//        MenuItem {
//            action: newComponent
//        }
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

    TreeView {
        id: mytree
        anchors.fill: parent
        anchors.margins : itemMargin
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
            window.currentComponent = _myBodySectionPersonalizing.currentComponent
            //            console.log("onModelChanged " + currentIndex +/ " - " + window.currentComponent)
            expandAll()
        }
        selectionMode: SelectionMode.SingleSelection
        selection: ItemSelectionModel {
            model: mytree.model
            onCurrentChanged: {
                if (currentIndex.valid) {
                    window.currentComponent = model.get(currentIndex).name
                }
                else {
                    window.currentComponent = ""
                }
                //                console.log("onCurrentChanged " + currentIndex + " - " + window.currentComponent + " - " + model.get(currentIndex).name)
            }
        }
        onDoubleClicked: isExpanded(index) ? collapse(index) : expand(index)
        itemDelegate: Item {
            Text {
                anchors.verticalCenter: parent.verticalCenter
                color: {
                    //console.log(styleData.value + " - " + mytree.model.get(styleData.index).defined)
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


    Component.onCompleted: {
        adjustWindowSizeToContent(20, 20)
        height += 240;
        width += 200;
        anthropoComponent._myBodySectionPersonalizing = _myBodySectionPersonalizing
    }

    Action {
        id: newComponent
        text: qsTr("New Component")
        onTriggered:
            nameBodySegmentDialog.open()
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
}



