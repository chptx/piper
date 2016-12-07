import QtQuick 2.5
import QtQuick.Controls 1.4
import QtQuick.Layouts 1.3
import QtQuick.Dialogs 1.2
import Qt.labs.settings 1.0

Dialog {
    title: "Run a python script"
    standardButtons: StandardButton.Ok | StandardButton.Cancel
    visible: false

    property url scriptFilePath
    property alias scriptArguments : pythonScriptArgsText.text

    Component.onCompleted: {width=300;}

    GridLayout {
        anchors.left: parent.left
        anchors.right: parent.right
        columns: 3
        Label {
            Layout.alignment: Qt.AlignRight
            text: "Script:"
        }
        TextField {
            id: pythonScriptFileText
            readOnly: true
            Layout.fillWidth: true
            placeholderText: "Select python file"
        }
        Button {
            tooltip: "Select python file"
            iconSource: "qrc:///icon/document-open.png"
            onClicked: selectScriptDialog.open()
        }
        Label {
            Layout.alignment: Qt.AlignRight
            text: "Arguments:"
        }
        TextField {
            id: pythonScriptArgsText
            Layout.fillWidth: true
            Layout.columnSpan: 2
            placeholderText: "Script argments"
        }
    }

    Settings {
        id: settings
        category: "application"
        property url recentScriptFolder
    }

    FileDialog {
        id: selectScriptDialog
        title: qsTr("Select a python script...")
        nameFilters: ["Python files (*.py)"]
        onVisibleChanged: {
            if (visible)
                folder = settings.recentScriptFolder
        }
        onAccepted: {
            settings.recentScriptFolder =folder;
            scriptFilePath = selectScriptDialog.fileUrl
            pythonScriptFileText.text = selectScriptDialog.fileUrl
        }
    }
}
