import Qt.labs.settings 1.0
import QtQuick.Dialogs 1.2
import QtQuick 2.3
import QtQuick.Window 2.2
import QtQuick.Controls 1.4
import QtQuick.Layouts 1.2
import Piper 1.0
import piper.BodySectionPersonalizing 1.0

ModuleToolWindow
{
    title: "Anthropometric Model"
    width : childrenRect.width + 20
    height : childrenRect.height + 20
    id: window

    property BodySectionPersonalizing _myBodySectionPersonalizing


    TreeView {
        anchors.fill: parent
        anchors.margins : itemMargin
        TableViewColumn {
            title: "Name"
            role: "name"
            width: 300
        }
        TableViewColumn {
            title: "Type"
            role: "type"
            width: 100
        }
        model: _myBodySectionPersonalizing.anthropoTree
    }


    Component.onCompleted: {
        adjustWindowSizeToContent(20, 20)
        //setCurrentWindowSizeFixed()
    }
}


