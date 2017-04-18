import QtQuick 2.0
import QtQuick.Layouts 1.0
import Qt.labs.settings 1.0
import QtQuick.Controls 1.2
import QtQuick.Dialogs 1.1

import Piper 1.0

ModuleToolWindow {
    id: root
    title: "Contour CL"
    minimumHeight: 400
    minimumWidth: 450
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
                    enabled: false
                    onClicked: {
                        myContourPersonalization.generateContBusyIndicator(1)
                    }
                }               
                FileDialog {
                    id: openContourCLXMLDialog
                    title: qsTr("Open ContourCL xml File...")
                    nameFilters: ["Contour files (*.xml)"]
                    onAccepted: {
                        console.log(openContourCLXMLDialog.fileUrl.toString())
                        if (myContourPersonalization.validateContourCLXml(
                                    openContourCLXMLDialog.fileUrl)) {
                            myContourPersonalization.loadContourCLXml(
                                        openContourCLXMLDialog.fileUrl)
                            fullModelOpacity.value = 0.2
                            generateFullBodyContours.enabled = true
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
                                contextMetaManager.setIsModelChanged(true)
                            }
                        } else {
                            messageDialog.text = "Invalid contourCL xml file!"
                            messageDialog.visible = true
                        }
                    }
                }
            }
            RowLayout{
                Button {
                    id: loadtargetButton
                    Layout.fillWidth : true
                    action: loadtargetAction
                }
                Button {
                    id: importtargetButton
                    Layout.fillWidth : true
                    action: importTargetAction
                }
            }
        }

        RowLayout {
            ExclusiveGroup {
                id: tabPositionGroup
            }
            RadioButton {
                text: "Circumference"
                checked: true
                exclusiveGroup: tabPositionGroup
                onCheckedChanged: {
                    if (checked === true) {
                        circumferenceSection.visible = true
                    } else {
                        circumferenceSection.visible = false
                    }
                }
            }
            RadioButton {
                text: "Length"
                exclusiveGroup: tabPositionGroup
                onCheckedChanged: {
                    if (checked === true) {
                        lengthSection.visible = true
                        lengthTableView.getList()
                    } else {
                        lengthSection.visible = false
                    }
                }
            }
        }

        ColumnLayout {
            id: tools
            enabled: false

            ColumnLayout {
                id: circumferenceSection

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
                    property variant circums
                    property variant vals
                    property variant roles
                    property variant numbers
                    function getList() {
                        listModel.clear()
                        nb = 0
                        vals = myContourPersonalization.getContourActorList()
                        circums = myContourPersonalization.getContourCircumferenceList()
                        for (var i = 0; i < vals.length; i++) {
                            listModel.append({
                                                 name: vals[i], circum: circums[i]
                                             })
                            nb++
                        }
                    }
                    TableViewColumn {
                        role: "name"
                        title: "Contours"
                    }
                    TableViewColumn {
                        role: "circum"
                        title: "Circumference"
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
                        onMetadataChanged: {
                            tableView.getList()
                            tools.enabled = true
                        }
                    }
                }
                RowLayout {
                    Layout.fillWidth: true
                    GroupBox {
                        id: scaleContourGroupBox
                        enabled: false
                        Layout.fillWidth: true
                        ColumnLayout {
                            RowLayout {
                                GroupBox {
                                    ColumnLayout {
                                        RowLayout {
                                            Layout.fillWidth: true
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
                                                        if (tableView.selection.contains(
                                                                    i)) {
                                                            myContourPersonalization.scaleBRContours(
                                                                        scaleContour.value,
                                                                        listModel.get(
                                                                            i).name)
                                                        }
                                                    }
                                                }
                                            }
                                        }
                                    }
                                }
                                Button {
                                    text: "Personalize"
                                    Layout.fillWidth: true
                                    onClicked: {
                                        for (var i = 0; i < listModel.count; i++) {
                                            if (tableView.selection.contains(
                                                        i)) {
                                                myContourPersonalization.personalizeBusyIndicator(
                                                            listModel.get(
                                                                i).name, false)
                                            }
                                        }
                                    }
                                }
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
            }

            ColumnLayout {
                id: lengthSection
                visible: false
                ListModel {
                    id: lengthListModel
                }
                TableView {
                    id: lengthTableView
                    Layout.minimumHeight: 100
                    Layout.fillHeight: true
                    Layout.fillWidth: true
                    clip: true
                    focus: false
                    headerVisible: true
                    selectionMode: SelectionMode.SingleSelection
                    model: lengthListModel
                    property variant vals
                    property variant roles
                    property variant numbers
                    function getList() {
                        lengthListModel.clear()
                        nb = 0
                        vals = myContourPersonalization.getContourBRList()
                        for (var i = 0; i < vals.length; i++) {
                            lengthListModel.append({
                                                       name: vals[i]
                                                   })
                            nb++
                        }
                    }
                    TableViewColumn {
                        role: "name"
                        title: "Body Regions"
                    }
                    Connections {
                        target: lengthTableView.selection
                        onSelectionChanged: {
                            lengthToolsGroupBox.enabled = true
                        }
                    }
                    Component.onCompleted: {
                        getList()
                    }
                    Connections {
                        target: context
                        onMetadataChanged: {
                            lengthTableView.getList()
                        }
                    }
                }
                RowLayout {
                    Layout.fillWidth: true
                    GroupBox {
                        id: lengthToolsGroupBox
                        enabled: false
                        Layout.fillWidth: true
                        ColumnLayout {
                            RowLayout {
                                GroupBox {
                                    ColumnLayout {
                                        RowLayout {
                                            Layout.fillWidth: true
                                            Label {
                                                text: "Scale Body Region Length : "
                                            }
                                            SpinBox {
                                                id: scaleBRLength
                                                decimals: 2
                                                minimumValue: 0.00
                                                maximumValue: 100.00
                                                stepSize: 0.10
                                                value: 1.00
                                                onValueChanged: {
                                                    for (var i = 0; i
                                                         < lengthListModel.count; i++) {
                                                        if (lengthTableView.selection.contains(
                                                                    i)) {
                                                            myContourPersonalization.scaleContourBRLength(
                                                                        scaleBRLength.value,
                                                                        lengthListModel.get(
                                                                            i).name)
                                                        }
                                                    }
                                                }
                                            }
                                        }
                                    }
                                }
                                Button {
                                    text: "Personalize"
                                    Layout.fillWidth: true
                                    onClicked: {
                                        for (var i = 0; i < lengthListModel.count; i++) {
                                            if (lengthTableView.selection.contains(
                                                        i)) {
                                                myContourPersonalization.personalizeBusyIndicator(
                                                            lengthListModel.get(
                                                                i).name, true)
                                            }
                                        }
                                    }
                                }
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
    Action {
        id: loadtargetAction
        enabled: context.hasModel
        text: qsTr("Use current targets")
        tooltip: qsTr("Use targets that are currently loaded within the internal target list")
        onTriggered: myContourPersonalization.loadTargets()
    }
    Action {
        id: importTargetAction
        enabled: context.hasModel
        text: qsTr("Load targets from file")
        tooltip: qsTr("Import targets from file")
        onTriggered: importTargetDialog.open()
    }
    FileDialog {
        id: importTargetDialog
        title: qsTr("Import target...")
        nameFilters: ["Target files (*.ptt)"]
        onAccepted: myContourPersonalization.loadTargetsFromFile(importTargetDialog.fileUrl)
    }
}
