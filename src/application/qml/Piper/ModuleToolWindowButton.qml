import QtQuick 2.5
import QtQuick.Controls 1.4
import QtQuick.Layouts 1.2

Button {
    id: root
    Layout.fillWidth: true
    checkable: true
    checked: false
    iconSource: "qrc:/icon/window.png"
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
        sequence: "Ctrl+Shift+"+shortcutChar
    }
}
