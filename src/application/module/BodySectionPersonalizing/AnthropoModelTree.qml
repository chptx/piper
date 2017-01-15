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
    width : childrenRect.width + 20
    height : childrenRect.height + 20
    id: window
    property string currentComponent:""

    property BodySectionPersonalizing _myBodySectionPersonalizing

    Connections {
        target: _myBodySectionPersonalizing
        onCurrentComponentChanged: {
            window.currentComponent = _myBodySectionPersonalizing.currentComponent
        }
    }

//    ItemSelectionModel {
//        id: sel
//        model: _myBodySectionPersonalizing.anthropoTree
//        onSelectionChanged: {
//            console.log("selected", selected)
//            console.log("deselected", deselected)
////            console.log("currentIndex", currentIndex)
////            _myBodySectionPersonalizing.setCurrentComponent(currentIndex)
//        }
//        onCurrentChanged: console.log("current", index)
//    }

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
        selectionMode: SelectionMode.SingleSelection
        selection: ItemSelectionModel {
            model: mytree.model
            onCurrentIndexChanged: {
                console.log("i am here")
                _myBodySectionPersonalizing.setCurrentComponent(model.data(currentIndex))
            }
        }
        //selection: sel
//        onCurrentIndexChanged: {
//            _myBodySectionPersonalizing.setCurrentComponent(model.data(currentIndex))
//            console.log("current index: "  + currentIndex +
//                        " current row: " + currentIndex.row)
//        }
//        onClicked: {
//            console.log("clicked", index)
//        }
        onDoubleClicked: isExpanded(index) ? collapse(index) : expand(index)
    }


    Component.onCompleted: {
        adjustWindowSizeToContent(20, 20)
        //setCurrentWindowSizeFixed()
    }
}


