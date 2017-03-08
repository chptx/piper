import QtQuick 2.0
import QtQuick.Controls 1.3
import QtQuick.Layouts 1.1
import QtQuick.Dialogs 1.2
import Qt.labs.settings 1.0



Dialog {
    title: "Import FE model"
    standardButtons: StandardButton.Ok | StandardButton.Cancel
    visible: false

    property alias formatRulesFilePath : formatRulesChooser.filePath
    property alias modelRulesFilePath : selectModelRulesDialog.fileUrl
//    property alias modelFilePath : selectModelDialog.fileUrl
//    property alias modelLengthUnit : lengthUnitChooser.currentText

    Component.onCompleted: {width=500;}

    Settings {
        id: settings // TODO: the settings from main.qml should be used here, this is a workaround for windows
        category: "application"

        property url recentFEModelImportFolder
    }

    GridLayout {
        anchors.left: parent.left
        anchors.right: parent.right
        columns: 3
        Label {
            Layout.alignment: Qt.AlignRight
            text: "Format rules file:"
        }
        FormatRulesChooser {
            id: formatRulesChooser
            Layout.fillWidth: true
            Layout.columnSpan: 2
        }

		Label {
            Layout.alignment: Qt.AlignRight
            text: "Model description file:"
        }
        TextField {
            id: modelRulesFileText
            Layout.fillWidth: true
            placeholderText: qsTr("Select model description file")
        }
        Button {
            tooltip: qsTr("Select model description file")
            iconSource: "qrc:///icon/document-open.png"
            onClicked: selectModelRulesDialog.open()
        }

//        Label {
//            Layout.alignment: Qt.AlignRight
//            text: "Model file:"
//        }
//        TextField {
//            id: modelFileText
//            Layout.fillWidth: true
//            placeholderText: qsTr("Select model file")
//        }
//        Button {
//            tooltip: qsTr("Select model file")
//            iconSource: "qrc:///icon/document-open.png"
//            onClicked: selectModelDialog.open()
//        }

//        Label {
//            Layout.alignment: Qt.AlignRight
//            text: "Model units:"
//        }
//        LengthUnitChooser {
//            id: lengthUnitChooser
//        }
    }

    FileDialog {
        id: selectModelRulesDialog
        title: qsTr("Select model description...")
        nameFilters: ["pmr (*.pmr)"]
        onVisibleChanged: {
            if(visible)
				if(context.doFolderExist(settings.recentFEModelImportFolder))
					folder = settings.recentFEModelImportFolder;
        }
        onAccepted: {
            settings.recentFEModelImportFolder = folder;
            modelRulesFileText.text = selectModelRulesDialog.fileUrl
        }
    }

//    FileDialog {
//        id: selectModelDialog
//        title: qsTr("Select model...")
//        nameFilters: ["LS-Dyna (*.dyn *.k *.key)", "Pamcrash (*.pc *.inc)", "*.*"]
//        onVisibleChanged: {
//            if(visible)
				if(context.doFolderExist(settings.recentFEModelImportFolder))
					folder = settings.recentFEModelImportFolder;
//        onAccepted: {
//            settings.recentFEModelImportFolder = folder;
//            modelFileText.text = selectModelDialog.fileUrl
//        }
//    }
}
