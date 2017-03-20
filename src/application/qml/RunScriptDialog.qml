import QtQuick 2.5
import QtQuick.Controls 1.4
import QtQuick.Layouts 1.3
import QtQuick.Dialogs 1.2
import Qt.labs.settings 1.0

Dialog {
    id: root
    title: "Run a python script"
    standardButtons: StandardButton.Ok | StandardButton.Cancel
    visible: false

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
            text: "Description:"
        }
        TextArea {
            id: pythonScriptDescriptionText
            Layout.fillWidth: true
            Layout.fillHeight: true
            Layout.columnSpan: 2
            Layout.minimumHeight: 30
            readOnly: true
            function update() {
                text = pythonScript.description();
                if (0 == pythonScriptDescriptionText.text.length)
                    text = "No description available";
            }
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

    function update() {
        pythonScriptFileText.text = pythonScript.pathUrl();
        pythonScriptDescriptionText.update();
        pythonScriptArgsText.text = pythonScript.args().join(" ");
    }

    onVisibleChanged: {
        if (visible) update();
    }

    onAccepted: {
        var args;
        if (pythonScriptArgsText.text.length > 0)
            args = pythonScriptArgsText.text.split(" ");
        else
            args = [];
        pythonScript.setArgs(args);
        scripting.runScript();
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
            settings.recentScriptFolder = folder;
            pythonScript.setPathUrl(selectScriptDialog.fileUrl);
            root.update();
        }
    }
}
