import QtQuick 2.0
import QtQuick.Layouts 1.0
import Qt.labs.settings 1.0
import QtQuick.Controls 1.2
import QtQuick.Dialogs 1.1

import Piper 1.0

ModuleToolWindow {
    id: root
    title: "Repositioning"
    minimumHeight: 400
    minimumWidth: 400
    property int nb: 0

    MessageDialog {
        id: messageDialog
        visible: false
        title: "Alert"
        text: " text for message dialog "
        onAccepted: {

        }
    }

    ColumnLayout {
        anchors.fill: parent
        anchors.centerIn: parent
        ColumnLayout {
            RowLayout {
                GroupBox {
                    id: groupBox
                    ColumnLayout {

                        Button {
                            id: loadContourCLButton
                            text: "Load ContourCL file"
                            Layout.fillWidth: true
                            onClicked: {
                                openContourCLXMLDialog.open()
                            }
                        }
                        Button {
                            id: generateFullBodyContours
                            text: qsTr("Generate contours")
                            Layout.fillWidth: true
                            onClicked: {
                                myContourPersonalization.generateContBusyIndicator(
                                            1)
                            }
                        }

                        FileDialog {
                            id: openContourCLXMLDialog
                            title: qsTr("Open ContourCL xml File...")
                            nameFilters: ["Contour files (*.xml)"]
                            onAccepted: {
                                console.log(openContourCLXMLDialog.fileUrl.toString(
                                                ))
                                if (myContourPersonalization.validateContourCLXml(
                                            openContourCLXMLDialog.fileUrl)) {
                                    myContourPersonalization.loadContourCLXml(
                                                openContourCLXMLDialog.fileUrl)
                                    fullModelOpacity.value = 0.2
                                    messageDialog.text = "ContourCL File Loaded."
                                    var vals = contextMetaManager.ui_getUndefinedContourCLElements()
                                    var complete = true
                                    var message = "The following metadata are missing , please create them in the metaeditor for proper functioning :\n\nMETADATA\t\t\t\tTYPE\n"
                                    for (var elem in vals) {
                                        if (elem == "")
                                            elem = "Missing name" + "\t" + vals[elem][0] + "\n"
                                        else
                                            message += elem + "\t" + vals[elem][0] + "\n"
                                        complete = false
                                    }
                                    if (complete == false) {
                                        messageDialog.text = message
                                        messageDialog.visible = true
                                    }
                                    if (contextMetaManager.getIsModelChanged(
                                                ) === false) {
                                        contextMetaManager.setIsModelChanged(
                                                    true)
                                    }
                                } else {
                                    messageDialog.text = "Invalid contourCL xml file!"
                                    messageDialog.visible = true
                                }
                            }
                        }
                    }
                }
            }
        }

        ColumnLayout {
            ListModel {
                id: listModel
            }
            TableView {
                id: tableView
                Layout.minimumHeight: 100
                Layout.fillHeight: true
                Layout.fillWidth: true
                clip: true
                focus: false
                headerVisible: true
                selectionMode: SelectionMode.SingleSelection
                model: listModel
                property variant vals
                property variant roles
                property variant numbers
                function getList() {
                    listModel.clear()
                    nb = 0
                    vals = myContourPersonalization.getContourActorList()
                    for (var i = 0; i < vals.length; i++) {
                        listModel.append({
                                             name: vals[i]
                                         })
                        nb++
                    }
                }
                TableViewColumn {
                    role: "name"
                    title: "Contours"
                }
                Connections {
                    target: tableView.selection
                    onSelectionChanged: {
                        scaleContourGroupBox.enabled = true
                    }
                }

                Component.onCompleted: {
                    getList()
                }
                Connections {
                    target: context
                    onVisDataLoaded: {
                        tableView.getList()
                    }
                }
                Connections {
                    target: context
                    onMetadataChanged: {
                        tableView.getList()
                    }
                }
            }
            RowLayout {
                GroupBox {
                    id: scaleContourGroupBox
                    enabled: false
                    ColumnLayout {
                        RowLayout {
                            Label {
                                text: "Scale Contour : "
                            }
                            SpinBox {
                                id: scaleContour
                                decimals: 2
                                minimumValue: 0.00
                                maximumValue: 10.00
                                stepSize: 0.10
                                value: 1.00
                                onValueChanged: {
                                    for (var i = 0; i < listModel.count; i++) {
                                        if (tableView.selection.contains(i)) {
                                            myContourPersonalization.scaleBRContours(
                                                        scaleContour.value,
                                                        listModel.get(i).name)
                                        }
                                    }
                                }
                            }
                            Button {
                                text: "Save Contours"
                                Layout.fillWidth: true
                                onClicked: {
                                    for (var i = 0; i < listModel.count; i++) {
                                        if (tableView.selection.contains(i)) {
                                            myContourPersonalization.saveBRContours(
                                                        listModel.get(i).name)
                                        }
                                    }
                                }
                            }
                            Button {
                                text: "Personalize"
                                Layout.fillWidth: true
                                onClicked: {
                                    myContourPersonalization.personalize()
                                }
                            }
                        }
                        RowLayout {
                            Button {
                                text: "Reset Contours"
                                Layout.fillWidth: true
                                onClicked: {
                                    myContourPersonalization.resetContours()
                                }
                            }
                        }
                    }
                }
            }
            RowLayout {
                GroupBox {
                    ColumnLayout {
                        RowLayout {
                            CheckBox {
                                id: checkVisFullModel
                                text: qsTr("Display Contours")
                                checked: true
                                onClicked: {
                                    if (checked == true) {
                                        myContourPersonalization.generateContBusyIndicator(
                                                    1)
                                    } else {
                                        myContourPersonalization.generateContBusyIndicator(
                                                    0)
                                    }
                                }
                            }
                        }
                    }
                }
                GroupBox {
                    ColumnLayout {
                        RowLayout {
                            Label {
                                text: "Model Opacity : "
                            }
                            SpinBox {
                                id: fullModelOpacity
                                decimals: 2
                                minimumValue: 0.00
                                maximumValue: 1.00
                                stepSize: 0.10
                                value: 1.00
                                onValueChanged: {
                                    myContourPersonalization.setOpacity(
                                                fullModelOpacity.value)
                                }
                            }
                        }
                    }
                }
                GroupBox {
                    ColumnLayout {
                        RowLayout {
                            Label {
                                text: "ContourCL Opacity : "
                            }
                            SpinBox {
                                id: clOpacity
                                decimals: 2
                                minimumValue: 0.00
                                maximumValue: 1.00
                                stepSize: 0.10
                                value: 1.00
                                onValueChanged: {
                                    myContourPersonalization.setCLOpacity(
                                                clOpacity.value)
                                }
                            }
                        }
                    }
                }
            }
        }
    }
}
