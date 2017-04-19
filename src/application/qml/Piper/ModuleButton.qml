import QtQuick 2.0
import QtQuick.Controls 1.4
import QtQuick.Layouts 1.3
import QtQuick.Controls.Styles 1.4

Button {
    Component {
        id: moduleButtonStyle
        ButtonStyle {
            background : Rectangle {
                Layout.fillWidth: true
                border.width: 0
                color: control.checked ? "steelblue" : "transparent"
            }
            label: ColumnLayout {
                spacing: 1
                Image {
                    Layout.alignment: Qt.AlignHCenter
                    source: control.iconSource
                    sourceSize.width: 36
                    Label {
                        anchors.centerIn: parent
                        text: control.action.letter
                        color: control.action.color
                        font.pixelSize: 24
                        font.bold: true
                    }
                }
                Label {
                    Layout.alignment: Qt.AlignHCenter
                    text: control.text
                    color: control.checked ? "white" : "black"
                }
            }
        }
    }

    activeFocusOnPress: true
    style: moduleButtonStyle
    iconSource: "qrc:///icon/module_background.png"
}
