import QtQuick.Controls 1.3
import QtQuick.Layouts 1.1
import QtQuick.Dialogs 1.2

Dialog {
    title: "New model..."
    standardButtons: StandardButton.Open | StandardButton.Cancel
    visible: false

    property url parserRulesFilePath
    property url modelFilePath

    GridLayout {
        anchors.left: parent.left
        anchors.right: parent.right
        width: 400
        columns: 3
        Label {
            Layout.alignment: Qt.AlignRight
            text: "Parser rules file:"
        }
        TextField {
            id: parserRulesFileText
            Layout.fillWidth: true
            placeholderText: qsTr("Select parser rules file")
        }
        Button {
            tooltip: qsTr("Select parser rules file")
            iconSource: "qrc:///icon/document-open.png"
            onClicked: selectParserRulesDialog.open()
        }

        Label {
            Layout.alignment: Qt.AlignRight
            text: "Model file:"
        }
        TextField {
            id: modelFileText
            Layout.fillWidth: true
            placeholderText: qsTr("Select model file")
        }
        Button {
            tooltip: qsTr("Select model file")
            iconSource: "qrc:///icon/document-open.png"
            onClicked: selectModelDialog.open()
        }
    }

    FileDialog {
        id: selectParserRulesDialog
        title: qsTr("Select parser rules...")
        nameFilters: ["xml (*.xml)"]
        onAccepted: {
            parserRulesFilePath = selectParserRulesDialog.fileUrl
            parserRulesFileText.text = selectParserRulesDialog.fileUrl
        }
    }

    FileDialog {
        id: selectModelDialog
        title: qsTr("Select model...")
        nameFilters: ["LS-Dyna (*.dyn *.k *.key)", "Pamcrash (*.pc *.inc)", "*.*"]
        onAccepted: {
            modelFilePath = selectModelDialog.fileUrl
            modelFileText.text = selectModelDialog.fileUrl
        }
    }
}
