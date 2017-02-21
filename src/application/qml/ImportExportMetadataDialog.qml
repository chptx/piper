import QtQuick 2.0
import QtQuick.Controls 1.3
import QtQuick.Layouts 1.1
import QtQuick.Dialogs 1.2
import Qt.labs.settings 1.0



Dialog {
    id: root
    standardButtons: StandardButton.Ok | StandardButton.Cancel
    visible: false

    property alias metadataFilePath : metadataDialog.fileUrl
    property string operation : "import"

    Component.onCompleted: {
        if (operation === "import")
            root.title =  "Import metadata"
        else
            root.title =  "Export metadata"
    }

    Settings {
        id: settings // TODO: the settings from main.qml should be used here, this is a workaround for windows
        category: "application"

        property url recentMetadataFolder
        property bool anthropometry
        property bool entities
        property bool landmarks
        property bool controlpoint
        property bool genericmeta
        property bool joints
        property bool contacts
        property bool hbmParameter

//        Component.onCompleted: {
//            settings.anthropometry=true;
//            settings.entities=true;
//            settings.landmarks=true;
//            settings.controlpoint=true;
//            settings.genericmeta=true;
//            settings.joints=true;
//            settings.contacts=true;
//            settings.hbmParameter=true;

//        }
    }
    ColumnLayout {
        RowLayout {
            anchors.left: parent.left
            anchors.right: parent.right

            CheckBox {
                id: check_all
                text: "all metadatas"
                checked: (settings.anthropometry && settings.entities && settings.landmarks &&
                          settings.controlpoint && settings.genericmeta && settings.joints && settings.contacts && settings.hbmParameter)
                onClicked: {
                    check_anthropometry.checked=checked
                    check_entities.checked=checked
                    check_landmarks.checked=checked
                    check_controlpoint.checked=checked
                    check_joints.checked=checked
                    check_contacts.checked=checked
                    check_hbmParameter.checked=checked
                    check_genericmeta.checked=checked
                }

            }
            CheckBox {
                id: check_anthropometry
                text: "anthropometry"
                checked: settings.anthropometry
                onCheckedChanged: settings.anthropometry = checked
            }
            CheckBox {
                id: check_entities
                text: "entities"
                checked: settings.entities
                onCheckedChanged: settings.entities = checked
            }
            CheckBox {
                id: check_landmarks
                text: "landmarks"
                checked: settings.landmarks
                onCheckedChanged: settings.landmarks = checked
            }
            CheckBox {
                id: check_controlpoint
                text: "controlpoint"
                checked: settings.controlpoint
                onCheckedChanged: settings.controlpoint = checked
            }
            CheckBox {
                id: check_joints
                text: "joints"
                checked: settings.joints
                onCheckedChanged: settings.joints = checked
            }
            CheckBox {
                id: check_contacts
                text: "contacts"
                checked: settings.contacts
                onCheckedChanged: settings.contacts = checked
            }
            CheckBox {
                id: check_hbmParameter
                text: "hbmParameter"
                checked: settings.hbmParameter
                onCheckedChanged: settings.hbmParameter = checked
            }
            CheckBox {
                id: check_genericmeta
                text: "generic metadata"
                checked: settings.genericmeta
                onCheckedChanged: settings.genericmeta = checked
            }
        }

        RowLayout {
            anchors.left: parent.left
            anchors.right: parent.right
            Label {
                Layout.alignment: Qt.AlignRight
                text: "Metadata file:"
            }
            TextField {
                id: metadataFileText
                Layout.fillWidth: true
                placeholderText: qsTr("Select metadata file (*.pmr)")
            }
            Button {
                tooltip: qsTr("Metadata file (*.pmr)")
                iconSource: "qrc:///icon/document-open.png"
                onClicked: metadataDialog.open()
            }
        }
    }

    FileDialog {
        id: metadataDialog
        title: qsTr("save metadata ...")
        selectExisting: false
        nameFilters: ["Metadata files (*.pmr)"]
        onVisibleChanged:
        {
            if(visible)
                folder= settings.recentMetadataFolder;
        }
        onAccepted: {
            settings.recentMetadataFolder = folder;
            metadataFileText.text = metadataDialog.fileUrl
        }
    }
}
