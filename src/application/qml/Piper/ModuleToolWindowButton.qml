import QtQuick 2.5
import QtQuick.Controls 1.4

Button {
    id: root
    checkable: true
    checked: false
    property ModuleToolWindow toolWindow
    property string shortcutChar

    onCheckedChanged: {
        if (checked)
            toolWindow.show()
        else
            toolWindow.hide()
    }
    Connections {
        target: toolWindow
        onVisibleChanged: {checked = toolWindow.visible;}
    }
    Shortcut {
        id: shortcut
        context: Qt.ApplicationShortcut
        onActivated: {checked=!checked;}
        sequence: "Shift+"+shortcutChar
    }
}
