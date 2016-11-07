import Qt.labs.settings 1.0
import QtQuick.Dialogs 1.1
import QtQuick 2.3
import QtQuick.Window 2.2
import QtQuick.Controls 1.4
import QtQuick.Layouts 1.2
import Piper 1.0

ModuleToolWindow 
{
    title: "Anthropometry"

    AnthroPerso{
        id: ap
        anchors.fill: parent
        implicitWidth : 500
        implicitHeight : 500
    }
           
    Component.onCompleted: adjustWindowSizeToContent(20, 20)
}

       
