import QtQuick 2.5
import QtQuick.Layouts 1.1
import QtQuick.Controls 1.4
import QtQuick.Dialogs 1.2
import Qt.labs.folderlistmodel 2.1

ComboBox {

    id: root

    property url folderUrl
    property url filePath

    currentIndex: 0

    ListModel {
        id: myListModel
    }

    FolderListModel {
        id: folderModel
        folder: root.folderUrl
//        folder: "file:///D:/Users/Wan/DevCpp/01-PIPER/piper/piper-exe2/share/spinePredictor/Scripts_release"
        nameFilters: ["*.m"]
        showDirs: false

        onCountChanged: {
            myListModel.clear()
            myListModel.append({"text" : "Select..."})
            for(var i=0; i<folderModel.count; ++i)
                myListModel.append({"text" : String(folderModel.get(i, "fileName"))})
            myListModel.append({"text" : "Other..."})
        }
    }


    model: myListModel

    Component.onCompleted: {
        rootPath = "file:/"+context.applicationDirPath
        setFilePath();
    }

    function setFilePath() {
        if (currentText.substr(0,7) === "file://") // user defined absolute path
            filePath = currentText
        else if (currentIndex > 0) // format rules provided with the piper application
            filePath = "file:" + folderModel.folder + currentText;
        else
            filePath="";
    }

    function addRulesFilePath(path) {
        model.insert(model.count-1, {text: path.toString()})
    }

    onCurrentIndexChanged: {
        if (currentIndex==model.count-1)
            selectOctaveScriptDialog.open();
        else
            setFilePath();
    }

    FileDialog {
        id: selectOctaveScriptDialog
        title: qsTr("Select Octave script file...")
        nameFilters: ["script (*.m)"]
        onAccepted: {
            filePath = selectOctaveScriptDialog.fileUrl
            root.addRulesFilePath(selectOctaveScriptDialog.fileUrl);
        }
        onRejected: {
            root.currentIndex=0;
        }
    }
}
