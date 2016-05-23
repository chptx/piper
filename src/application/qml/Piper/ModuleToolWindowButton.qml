import QtQuick 2.3
import QtQuick.Controls 1.4

Button {
    checkable: true
    checked: false
    property ModuleToolWindow toolWindow
    onClicked: {
        if (checked)
            toolWindow.show()
        else
            toolWindow.hide()
    }
    Connections {
        target: toolWindow
        onVisibleChanged: {checked = toolWindow.visible;}
    }
}
