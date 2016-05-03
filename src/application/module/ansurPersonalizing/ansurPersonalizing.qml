import QtQuick 2.3
import QtQuick.Controls 1.2
import QtQuick.Layouts 1.0
import QtQuick.Dialogs 1.2

import VtkQuick 1.0
import piper.VtkDisplay 1.0

import piper.AnsurPersonalizing 1.0
import piper.ListSkinRegion 1.0

import "qrc:///qml"

Item {

    AnsurPersonalizing {
        id: myAnsurPersonalizing
    }
    ListSkinRegion {
        id: myListSkinRegion
    }
    Component.onCompleted: {
        console.log(" onCompleted ")
        visible = true;
    }

    property int margin: 10
    SplitView {
        anchors.fill: parent
        orientation: Qt.Horizontal
        Rectangle{
            id: visDisplay
            Layout.minimumWidth : 400
            Layout.fillHeight : true
            Layout.fillWidth : true
            color : "black"
            Component.onCompleted : {
                visible = true;
            }
            VtkRenderWindow{
                id: ansurRenderWindow
                objectName : "ansurRenderWindow"
                anchors.fill : parent
                Component.onCompleted : {
                    ansurDisplay.frameBuffer = Qt.binding(function(){ return ansurRenderWindow })
                    ansurDisplay.initialize()
                    ansurDisplay.loadContextData()
                    ansurDisplay.display()
                    myListSkinRegion.init()
                }
            }

        }
        ColumnLayout {
            Layout.minimumWidth: 200
            Layout.fillWidth: true
            GroupBox{
                id: bodySectionGroup
                title: "Body Section"
                Layout.fillWidth: true
                width:parent.width
                ColumnLayout {
                    width:parent.width
                    Button {
                        id: loadButton
                        Layout.fillWidth: true
                        action: importAnsurSection
                    }
                    Button {
                        id: newBodySectionButton
                        Layout.fillWidth: true
                        action: newSection
                    }
                    TableView {
                        id: bodysectionTableView
                        Layout.fillWidth: true
                        model: myAnsurPersonalizing.getModel()
                        headerVisible: false
                        selectionMode: SelectionMode.SingleSelection
                        TableViewColumn {
                            role: "NameRole"
                            title: "Name"
                            resizable: false
                        }
                        onCurrentRowChanged: myAnsurPersonalizing.setCurrent(model.get(currentRow))
                    }
                }
            }
            GroupBox {
                id: currentSectionGroup
                title: "Current Body Section"
                Layout.fillWidth: true
                ColumnLayout {
                    width:parent.width
                    ComboBox {
                        id: skinregionCombo
                        Layout.fillWidth: true
                        model: myListSkinRegion.data
                        Connections {
                            target: myAnsurPersonalizing
                            onSkinRegionChanged: skinregionCombo.currentIndex = myListSkinRegion.getindex(myAnsurPersonalizing.skinRegion)
                        }
                        onCurrentIndexChanged: myAnsurPersonalizing.setSkinRegion(skinregionCombo.currentText)
                    }
                }
            }

            GroupBox {
                id: controlPointGroup
                title: "Control Points"
                Layout.fillWidth: true
                ColumnLayout {
                    width:parent.width
                    Label {
                        id: positionTitle
                        Layout.fillWidth: true
                        anchors.top: parent.top
                        text: "angular Positions (°)"
                        horizontalAlignment: TextInput.AlignHCenter
                    }
                    TextField {
                        id: positionText
                        Layout.fillWidth: true
                        placeholderText:qsTr("values separated by ;")
                        onEditingFinished: {
                            myAnsurPersonalizing.optionPosition = text
                        }
                        Component.onCompleted: text = myAnsurPersonalizing.optionPosition
                        Connections {
                            target: myAnsurPersonalizing
                            onOptionCenterChanged: positionText.text = myAnsurPersonalizing.optionPosition
                        }
                    }
                    CheckBox {
                        id: optionCenterCheck
                        text: qsTr("at Center")
                        onClicked: myAnsurPersonalizing.optionCenter=checked
                        Component.onCompleted: checked = myAnsurPersonalizing.optionCenter
                        Connections {
                            target: myAnsurPersonalizing
                            onOptionCenterChanged: optionCenterCheck.checked = myAnsurPersonalizing.optionCenter
                        }
                    }
                    CheckBox {
                        id: optionMinMaxWidthCheck
                        text: qsTr("Min. Max Width")
                        onClicked: myAnsurPersonalizing.optionMinMaxWidth=checked
                        Component.onCompleted: checked = myAnsurPersonalizing.optionMinMaxWidth
                        Connections {
                            target: myAnsurPersonalizing
                            onOptionMinMaxWidthChanged: optionMinMaxWidthCheck.checked = myAnsurPersonalizing.optionMinMaxWidth
                        }
                    }
                    CheckBox {
                        id: optionMinMaxDepthCheck
                        text: qsTr("Min. Max Depth")
                        onClicked: myAnsurPersonalizing.optionMinMaxDepth=checked
                        Component.onCompleted: checked = myAnsurPersonalizing.optionMinMaxDepth
                        Connections {
                            target: myAnsurPersonalizing
                            onOptionMinMaxDepthChanged: optionMinMaxDepthCheck.checked = myAnsurPersonalizing.optionMinMaxDepth
                        }
                    }


                }
            }
        }


    }



    Action {
        id: importAnsurSection
        text: qsTr("Load Body Sections")
        shortcut: StandardKey.Refresh
        onTriggered:
            openBodySectionDialog.open()
    }

    Action {
        id: newSection
        text: qsTr("Add New Body Section")
        shortcut: StandardKey.Refresh
        //        onTriggered:
        //            openBodySectionDialog.open()
    }

    FileDialog {
        id: openBodySectionDialog
        title: qsTr("open Body Section file")
        onAccepted: {
            myAnsurPersonalizing.importAnsurSection(openBodySectionDialog.fileUrl)
            myAnsurPersonalizing.update();
        }
    }

}
