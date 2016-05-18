import QtQuick 2.3
import QtQuick.Controls 1.4
import QtQuick.Layouts 1.2
import piper.Check 1.0
import VtkQuick 1.0
import piper.VtkDisplay 1.0

import "qrc:/qml"



ModuleLayout {
    id: root

    Check {
        id: myCheck
    }

    Component.onCompleted: {
        visible = true;
    }

    anchors.fill: parent

    Component {
        id: diagnosticContent
        TextArea {
            id: display
            anchors.fill: parent
            textFormat: TextEdit.RichText
            readOnly: true
            text:myCheck.info
        }
    }

    Component {
        id: viewerContent

        Rectangle {
            anchors.fill: parent
            color : "dimgrey"
            VtkDisplay {
                id: vtkDisplay
            }
            VtkRenderWindow {
                id: vtkRenderWindow
                objectName: "CheckRenderWindow"
                anchors.fill: parent
                Component.onCompleted : {
                    vtkDisplay.frameBuffer= vtkRenderWindow
                    vtkDisplay.initialize();
                    vtkDisplay.loadContextData();
                    vtkDisplay.Refresh();
                }
            }
        }
    }

    Action {
        id: refreshAction
        text: qsTr("Refresh")
        shortcut: StandardKey.Refresh
        onTriggered: {
            myCheck.setDirty();
            myCheck.check();
        }
    }

    contentItem: diagnosticContent


    controlItem:
        ColumnLayout {
            anchors.right: parent.right
            anchors.left: parent.left

            GroupBox {
                id: groupBox1
                anchors.top: parent.top
                Layout.fillWidth: true
                title: qsTr("Mode")

                ColumnLayout {
                    id: columnLayout1
                    anchors.top: parent.top
                    spacing: 0

                    ExclusiveGroup { id: displayModeGroup }
                    Button {
                        id: buttonDiagnostic
                        anchors.right: parent.right
                        anchors.left: parent.left
                        text: qsTr("Diagnostic")
                        checkable: true
                        checked: true
                        exclusiveGroup: displayModeGroup
                        onCheckedChanged: {
                            if (checked) root.contentItem = diagnosticContent
                        }
                    }

                    Button {
                        id: button3dView
                        anchors.right: parent.right
                        anchors.left: parent.left
                        text: qsTr("3D view")
                        checkable: true
                        exclusiveGroup: displayModeGroup
                        onCheckedChanged: {
                            if (checked) root.contentItem = viewerContent
                        }
                    }
                }
            }

            Button {
                anchors.right: parent.right
                anchors.left: parent.left
                action: refreshAction
            }
        }
}
