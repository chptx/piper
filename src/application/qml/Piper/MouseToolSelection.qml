import QtQuick 2.5
import QtQuick.Controls 1.4
import QtQuick.Layouts 1.0

GroupBox {
    id: root
    title: "Mouse tool"
    enabled: context.hasModel
    Layout.preferredWidth: helpLabelWidth

    property var mouseToolActionArray: []
    property int mouseToolIconGridColumns: 4
    property int helpLabelWidth: 120

    ExclusiveGroup {
        id: mouseToolExclusiveGroup
        onCurrentChanged: {
            if (null === current) return;
            leftHelpLabel.text = current.leftButtonHelp;
            middleHelpLabel.text = current.middleButtonHelp;
            rightHelpLabel.text = current.rightButtonHelp;
        }
    }

    Component {
        id: mouseInteractorToolButton
        MouseInteractorToolButton { }
    }

    Component {
        id: mouseToolHelpLabel
        Label { }
    }

    ColumnLayout {
        GridLayout {
            id: mouseToolButtonRoot
            columns: mouseToolIconGridColumns
            Layout.fillWidth: true
        }
        CheckBox {
            id: doShowHelp
            Layout.alignment: Qt.AlignRight
            text: "Show help"
        }
        ColumnLayout {
            visible: doShowHelp.checked
            Layout.fillWidth: true
            ColumnLayout {
                spacing: 0
                Label {
                    text: "left:"
                    font.italic: true
                }
                Label {
                    id: leftHelpLabel
                    Layout.preferredWidth: helpLabelWidth
                    wrapMode: Text.Wrap
                }
            }
            ColumnLayout {
                spacing: 0
                Label {
                    text: "middle:"
                    font.italic: true
                }
                Label {
                    id: middleHelpLabel
                    Layout.preferredWidth: helpLabelWidth
                    wrapMode: Text.Wrap
                }
            }
            ColumnLayout {
                spacing: 0
                Label {
                    text: "right:"
                    font.italic: true
                }
                Label {
                    id: rightHelpLabel
                    Layout.preferredWidth: helpLabelWidth
                    wrapMode: Text.Wrap
                }
            }
        }

    }


    Component.onCompleted: {
        for (var i=0; i<mouseToolActionArray.length; ++i) {
            var mouseAction = mouseToolActionArray[i];
            mouseAction.exclusiveGroup = mouseToolExclusiveGroup;
            mouseInteractorToolButton.createObject(mouseToolButtonRoot, {"action": mouseAction});
        }
    }
}
