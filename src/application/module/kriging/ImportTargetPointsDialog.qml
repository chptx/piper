import Qt.labs.settings 1.0
import QtQuick 2.3
import QtQuick.Window 2.2
import QtQuick.Controls 1.4
import QtQuick.Layouts 1.2
import QtQuick.Dialogs 1.2

import Piper 1.0
import piper.Kriging 1.0

Dialog {
    title: "Import target 3D control Points"
    id: windowControlPoints
    visible: false

    property url selectedFilePath
    property alias name: setname.text
    property KrigingModule _kriging

    Component.onCompleted: {
        height= 120;
        width=500;
    }

    onVisibleChanged: {
        selectedFilePathText.text =""
        setname.text = _kriging.getValidTargetPointName()
    }

    GridLayout {
        anchors.left: parent.left
        anchors.right: parent.right
        columns: 3
        Label {
            text: "Name of target point set:"
            Layout.alignment: Qt.AlignRight
            Layout.columnSpan: 1
        }
        TextField {
            id: setname
            Layout.fillWidth: true
            Layout.columnSpan: 2
            text: _kriging.getValidTargetPointName()
        }
        Label {
            Layout.alignment: Qt.AlignRight
            text: "Control Point file:"
        }
        TextField {
            id: selectedFilePathText
            Layout.fillWidth: true
            placeholderText: qsTr("Select Target Point file")
        }
        Button {
            tooltip: qsTr("Select Target Point file")
            iconSource: "qrc:///icon/document-open.png"
            onClicked: selectControlPointDialog.open()
        }
    }

    FileDialog {
        id: selectControlPointDialog
        title: qsTr("Select Target Point file...")
        nameFilters: ["files (*.*)"]
        onAccepted: {
            selectedFilePath = selectControlPointDialog.fileUrl
            selectedFilePathText.text = selectControlPointDialog.fileUrl
        }
    }

}

