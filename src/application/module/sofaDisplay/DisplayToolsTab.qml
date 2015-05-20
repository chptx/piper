import QtQuick 2.0
import QtQuick.Layouts 1.0
import Qt.labs.settings 1.0
import QtQuick.Controls 1.2
import QtQuick.Dialogs 1.1

/*
import SofaBasics 1.0
import SofaTools 1.0
import SofaWidgets 1.0

import piper.SofaDisplay 1.0
*/

ScrollView {
    id: displayToolsTab
horizontalScrollBarPolicy: Qt.ScrollBarAlwaysOff
//anchors.fill: parent
Layout.fillWidth: true
height: 65
width: 80

ColumnLayout {
    anchors.fill: parent

    Layout.fillWidth: true
    height: 74

    Rectangle {
        //  anchors.fill: parent
        Layout.fillWidth: true
height: 80
//width: 80
       border.width: 5

        //Layout.fillHeight: true
        // anchors.fill: parent
        Button{
             text: "none"
			tooltip: "clear selection"
id: toto
        }
          }
    } 
}
