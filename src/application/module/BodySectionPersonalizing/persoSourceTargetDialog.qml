import QtQuick 2.3
import QtQuick.Controls 1.3
import QtQuick.Layouts 1.1
import QtQuick.Dialogs 1.2


Dialog {
    id: root
    title: "Personalization Target"
    standardButtons: StandardButton.Close

    property variant tablemodel
    property bool showtarget

    Component.onCompleted: {width=500;}

    Layout.fillWidth : true
    Layout.fillHeight : true


    TableView {
        id: sourcetargetTable

        anchors.right: parent.right
        anchors.left: parent.left
        model: root.tablemodel
        headerVisible: true
        selectionMode: SelectionMode.SingleSelection
        TableViewColumn {
            role: "NameDimRole"
            title: "Body Dimension"
            resizable: true
        }
        TableViewColumn {
            role: "TypeDimRole"
            title: "Type"
            resizable: true
        }
        TableViewColumn {
            role: "NameSectionRole"
            title: "Body Section"
            resizable: true
        }
        TableViewColumn {
            role: "ValueSourceRole"
            title: "Value"
            resizable: true
        }
        TableViewColumn {
            role: "ValueTargetRole"
            title: "Value"
            resizable: true
            visible: root.showtarget
        }
    }

}
