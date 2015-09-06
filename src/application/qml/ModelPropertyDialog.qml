import QtQuick 2.0
import QtQuick.Controls 1.3
import QtQuick.Layouts 1.1
import QtQuick.Dialogs 1.2

Dialog {
    title: "Model Properties..."
    standardButtons: StandardButton.Ok | StandardButton.Cancel
    visible: false

/*    property url modelFilePath
      property url formatRulesFilePath
      property url modelRulesFilePath
	  */
    property alias modelLengthUnit : lengthUnitCombo.currentText

    Component.onCompleted: {width=500;}

    GridLayout {
        anchors.left: parent.left
        anchors.right: parent.right
        columns: 3
      /*  Label {
            Layout.alignment: Qt.AlignRight
            text: "Format rules file:"
        }*/
       /* ComboBox {
            id: formatRulesFileCombo
            Layout.fillWidth: true
            Layout.columnSpan: 2
            currentIndex: 0
            model: ListModel { // TODO: get the available format rules using Qt.labs.folderlistmodel in Qt5.5
                ListElement {text: "Formatrules_LSDyna_Fixed.xml"}
                ListElement {text: "Formatrules_LSDyna_Separator.xml"}
                ListElement {text: "Formatrules_PamCrash.xml"}
                ListElement {text: "Other..."}
            }

            Component.onCompleted: {setLocalFormatRulesPath();}

            function setLocalFormatRulesPath() {
                formatRulesFilePath = "file:" + context.applicationDirPath + "/" + currentText;
            }

            function addRulesFilePath(path) {
                model.insert(model.count-1, {text: path.toString()})
            }

            onCurrentIndexChanged: {
                if (currentIndex==model.count-1)
                    selectFormatRulesDialog.open();
                else
                    setLocalFormatRulesPath();
            }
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
		*/
        Label {
            Layout.alignment: Qt.AlignRight
            text: "Model units:"
        }
        ComboBox {
            id: lengthUnitCombo
            currentIndex: 3
            model: ListModel {
                ListElement {text: "m"}
                ListElement {text: "dm"}
                ListElement {text: "cm"}
                ListElement {text: "mm"}
            }
        }

    }

 /*   FileDialog {
        id: selectModelRulesDialog
        title: qsTr("Select model description...")
        nameFilters: ["xml (*.xml)"]
        onAccepted: {
            modelRulesFilePath = selectModelRulesDialog.fileUrl
            modelRulesFileText.text = selectModelRulesDialog.fileUrl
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

    FileDialog {
        id: selectFormatRulesDialog
        title: qsTr("Select format parser...")
        nameFilters: ["xml (*.xml)"]
        onAccepted: {
            formatRulesFilePath = selectFormatRulesDialog.fileUrl
            formatRulesFileCombo.addRulesFilePath(selectFormatRulesDialog.fileUrl);
        }
    }
	*/
}
