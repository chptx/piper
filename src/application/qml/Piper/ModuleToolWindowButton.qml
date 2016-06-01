import QtQuick 2.5
import QtQuick.Controls 1.4
import QtQuick.Layouts 1.0

Button {
    id: root
    Layout.fillWidth: true
    checkable: true
    checked: false
    property ModuleToolWindow toolWindow
    property alias sequence : shortcut.sequence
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
    }
}
