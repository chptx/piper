import QtQuick 2.0
import QtQuick.Controls 1.4
import QtQuick.Layouts 1.0

import Piper 1.0

ColumnLayout {
    property alias defaultButton: defaultButton
    property alias addButton: addButton
    property alias removeButton: removeButton
    property alias spineInteractorButton: spineInteractorButton
    property alias cameraInteractorButton: cameraInteractorButton
    property alias selectVertebra: selectVertebra
    property alias selectedVertebraText: selectedVertebraText
    RowLayout {
        Layout.fillWidth: true
        Label {text: "Spline control points:"}

        Item {
            id: item1
            Layout.fillWidth: true
        }

        Button {
            id: defaultButton
            text: qsTr("Default")
        }

    }

    RowLayout {
        id: rowLayout2
        width: 100
        height: 100

        TextField {
            id: selectedVertebraText
            width: 80
            height: 20
            readOnly: true
            Layout.fillWidth: true
            font.pixelSize: 12
        }

        Button {
            id: selectVertebra
            text: qsTr("...")
            Layout.preferredWidth: 20
            tooltip: "Select spline control points..."
        }
    }

    RowLayout {
        id: rowLayout1
        width: 100
        height: 100
        Layout.fillWidth: true
        MouseInteractorToolButton {
            id: cameraInteractorButton
        }
        MouseInteractorToolButton {
            id: spineInteractorButton
        }
        Item {
            id: item2
            Layout.fillWidth: true
        }

        Button {
            id: addButton
            tooltip: "Add spine controller"
            iconSource: "qrc:///icon/list-add.png"
        }

        Button {
            id: removeButton
            tooltip: "Remove spine controller"
            iconSource: "qrc:///icon/list-remove.png"
        }

    }



}
