import QtQuick 2.5
import QtQuick.Controls 1.4
import QtQuick.Layouts 1.3
import QtQuick.Dialogs 1.2
import Qt.labs.settings 1.0
import Qt.labs.folderlistmodel 2.1

import Piper 1.0

Dialog {
    id: root
    title: "Run a python script"
    standardButtons: StandardButton.Ok | StandardButton.Cancel
    visible: false

    Component.onCompleted: {width=500;}

    FolderListModel {
        id: standardScriptsModel
        folder: Qt.resolvedUrl("file:"+context.shareDirPath()+"/python/scripting")
        nameFilters: [ "*.py" ]
        showDirs: false
        showFiles: true
    }

    GridLayout {
        anchors.fill: parent
//        anchors.right: parent.right
        columns: 3
        Label {
            Layout.alignment: Qt.AlignRight | Qt.AlignTop
            text: "Script:"
        }
        Rectangle {
            color: "white"
            Layout.fillWidth: true
            Layout.fillHeight: true
            Layout.minimumHeight: 50
            ListView {
                id: standardScriptListView
                anchors.fill: parent
                model: standardScriptsModel
                delegate: standardScriptDelegate
                currentIndex: -1

                Component {
                    id: standardScriptDelegate
                    Rectangle {
                        width: standardScriptListView.width
                        height: scriptLabel.height
                        color: ListView.isCurrentItem ? "steelblue" : "transparent"
                        Label {
                            id: scriptLabel
                            text: fileName
                        }
                        MouseArea {
                            anchors.fill: parent
                            onClicked: standardScriptListView.currentIndex = index
                        }
                    }
                }
                onCurrentIndexChanged: {
                    if (-1 === currentIndex)
                        return;
                    pythonScript.setPathUrl(standardScriptsModel.get(currentIndex, "fileURL"));
                    root.update();
                }
            }
            ToolTip {
                text: "Select a supported python script"
            }
        }

        Button {
            tooltip: "Select your custom python script"
            iconSource: "qrc:///icon/document-open.png"
            onClicked: selectScriptDialog.open()
        }

        Label {
            Layout.alignment: Qt.AlignRight
            text: "Path:"
        }
        TextField {
            id: pythonScriptFileText
            readOnly: true
            Layout.columnSpan: 2
            Layout.fillWidth: true
            placeholderText: "Select python script"
        }
        Label {
            Layout.alignment: Qt.AlignRight | Qt.AlignTop
            text: "Description:"
        }
        TextArea {
            id: pythonScriptDescriptionText
            Layout.fillWidth: true
            Layout.columnSpan: 2
            Layout.fillHeight: true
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
            standardScriptListView.currentIndex = -1;
            settings.recentScriptFolder = folder;
            pythonScript.setPathUrl(selectScriptDialog.fileUrl);
            root.update();
        }
    }
}
