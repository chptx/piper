import QtQuick 2.0
import QtQuick.Controls 1.2
import QtQuick.Layouts 1.0
import Qt.labs.settings 1.0
import QtQuick.Dialogs 1.1
import QtQuick.Controls.Styles 1.2
import QtGraphicalEffects 1.0

Button
{
    id: colorPicker
    property string titleBarValue
    property color colorSelected
    property Item item
    text: "Change Color"
    tooltip: "Color picker"

    ColorDialog {
        title: colorPicker.titleBarValue
        id: colorDialog
        onAccepted: {
            colorPicker.colorSelected  = colorDialog.color
        }
        Component.onCompleted: visible = false
    }

    onClicked:
    {
        colorDialog.open()

    }
    style: ButtonStyle {
        background: Rectangle {
            color: colorDialog.color
        }
    }
}
