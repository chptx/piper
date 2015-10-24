import QtQuick 2.0
import QtQuick.Layouts 1.1
import QtQuick.Controls 1.3
import QtQuick.Dialogs 1.2

ComboBox {
    id: root

    property url filePath

    currentIndex: 0
    model: ListModel { // TODO: get the available format rules using Qt.labs.folderlistmodel in Qt5.5
        ListElement {text: "Formatrules_LSDyna_Fixed.pfr"}
        ListElement {text: "Formatrules_LSDyna_Separator.pfr"}
        ListElement {text: "Formatrules_PamCrash.pfr"}
        ListElement {text: "Other..."}
    }

    Component.onCompleted: {setFilePath();}

    function setFilePath() {
        if (currentText.substr(0,7) === "file://") // user defined absolute path
            filePath = currentText
        else // format rules provided with the piper application
            filePath = "file:" + context.applicationDirPath + "/" + currentText;
        //console.log(filePath);
    }

    function addRulesFilePath(path) {
        model.insert(model.count-1, {text: path.toString()})
    }

    onCurrentIndexChanged: {
        if (currentIndex==model.count-1)
            selectFormatRulesDialog.open();
        else
            setFilePath();
    }

    FileDialog {
        id: selectFormatRulesDialog
        title: qsTr("Select piper format parser...")
        nameFilters: ["pfr (*.pfr)"]
        onAccepted: {
            filePath = selectFormatRulesDialog.fileUrl
            root.addRulesFilePath(selectFormatRulesDialog.fileUrl);
        }
		onRejected: {
			root.currentIndex=0;
		}
    }
}
