import QtQuick 2.0
import QtQuick.Controls 1.3
import QtQuick.Layouts 1.1
import QtQuick.Dialogs 1.2

Dialog {
    title: "Open Project File"
    standardButtons: StandardButton.Ok | StandardButton.Cancel
    visible: false

    property url projectFilePath
    property alias reloadBaselineModel : reloadBaseLine.checked

    Component.onCompleted: {width=500;}

    ColumnLayout {
        anchors.left: parent.left
        anchors.right: parent.right
//        Layout.width: parent.width
        GridLayout {
            anchors.left: parent.left
            anchors.right: parent.right
            columns: 3

            Label {
                Layout.alignment: Qt.AlignRight
                text: "Project file:"
            }
            TextField {
                id: projectFileText
                Layout.fillWidth: true
                placeholderText: qsTr("Select PIPER project file")
            }
            Button {
                tooltip: qsTr("Select PIPER project file")
                iconSource: "qrc:///icon/document-open.png"
                onClicked: selectProjectDialog.open()
            }
        }

        CheckBox {
            id: reloadBaseLine
            Layout.alignment: Qt.AlignLeft
            text: qsTr("Load the FE original model in history of the project")
            checked: false
        }
    }




    FileDialog {
        id: selectProjectDialog
        title: qsTr("Select model...")
        nameFilters: ["*.ppj"]
        onAccepted: {
            projectFilePath = selectProjectDialog.fileUrl
            projectFileText.text = selectProjectDialog.fileUrl
        }
    }

}
