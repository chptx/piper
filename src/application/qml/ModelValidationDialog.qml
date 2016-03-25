import QtQuick 2.0
import QtQuick.Layouts 1.1
import QtQuick.Controls 1.3
import QtQuick.Dialogs 1.2
import QtQuick.Controls.Styles 1.4

Dialog {
    id: modelValidationDialog

    title: "Model validation"
    standardButtons: StandardButton.No | StandardButton.Yes
    Component.onCompleted: {width=500;validAction.enabled=false;}

    property alias text: modelname.text

    GridLayout {
        columns: 2
        rows: 2
        anchors.left: parent.left
        anchors.right: parent.right

        Label {
            id: label
            Layout.alignment: Qt.AlignLeft
            text: "Name of model in history"
        }



        Button {
            id: validButton
            Layout.rowSpan: 2
            height:  parent.height
            anchors.bottom: parent.bottom
            action: validAction
        }

        TextField {
            id: modelname
            font.pixelSize: 16
            font.bold: false

            Layout.fillWidth: true
            focus: true

            onTextChanged: validAction.enabled=true
            style: TextFieldStyle {
                textColor: "black"
                background: Rectangle {
                    radius: 2
                    implicitWidth: 100
                    implicitHeight: 24
                    border.color: "#333"
                    border.width: 1
                }
            }
        }



        Action {
            id: validAction
            text: qsTr("Check")
            onTriggered: {
                modelValidationDialog.text = context.getValidHistoryName(modelValidationDialog.text)
                validAction.enabled=false
            }
        }
    }
}
