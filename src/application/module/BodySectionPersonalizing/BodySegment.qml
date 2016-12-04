import Qt.labs.settings 1.0
import QtQuick.Dialogs 1.2
import QtQuick 2.3
import QtQuick.Window 2.2
import QtQuick.Controls 1.4
import QtQuick.Layouts 1.2
import Piper 1.0
import piper.BodySectionPersonalizing 1.0
import piper.AnthropoModelDisplay 1.0

ModuleToolWindow
{
    title: "Body Segments"
    width : childrenRect.width + 20
    height : childrenRect.height + 20
    id: window
    property BodySectionPersonalizing _myBodySectionPersonalizing
    property AnthropoModelDisplay _myAnthropoModelDisplay
    property MessageDialog _warningDialog
    property string currentSegment:""
    onVisibleChanged: {
        //        console.log("bodysegment onVisibleChanged " + _myBodySectionPersonalizing.currentBodySegment)
        _myBodySectionPersonalizing.currentBodySegment=""
        //        console.log("bodysegment onVisibleChanged ok" + _myBodySectionPersonalizing.currentBodySegment)
    }
    onCurrentSegmentChanged: {
        //        console.debug("bodysegment onCurrentSegmentChanged start :" + _myBodySectionPersonalizing.currentBodySegment + " - " + window.currentSegment + " - " + bodySegmentTableView.currentRow)
        _myBodySectionPersonalizing.currentBodySegment=window.currentSegment
        bodySegmentTableView.selection.clear()
        bodysegment1.clear()
        bodysegment2.clear()
        if (window.currentSegment!=="") {
            bodySegmentTableView.currentRow = bodySegmentTableView.model.get(window.currentSegment)
            bodySegmentTableView.selection.select(bodySegmentTableView.currentRow, bodySegmentTableView.currentRow)
            currentSegmentGroup.enabled = true
        }
        else {
            bodySegmentTableView.currentRow = -1
            currentSegmentGroup.enabled = false
        }
        //        console.debug("bodysegment onCurrentSegmentChanged ok " + _myBodySectionPersonalizing.currentBodySegment + " - " + window.currentSegment + " - " + bodySegmentTableView.currentRow)
    }
    Connections {
        target: _myBodySectionPersonalizing
        onCurrentBodySegmentChanged: {
            //            console.log("bodysegment onCurrentBodySegmentChanged " + _myBodySectionPersonalizing.currentBodySegment + " - " + window.currentSegment)
            window.currentSegment = _myBodySectionPersonalizing.currentBodySegment
            //            console.log("bodysegment onCurrentBodySegmentChanged ok " + _myBodySectionPersonalizing.currentBodySegment + " - " + window.currentSegment)
        }
    }
    GridLayout
    {
        anchors.fill: parent
        anchors.margins : itemMargin
        columns: 2
        GroupBox {
            id: bodySegmentGroup
            title: "Body Segment"
            Layout.fillWidth : true
            Layout.fillHeight: true
            ColumnLayout {
                anchors.fill: parent
                spacing: 0
                Button {
                    id: newBodySegmentButton
                    Layout.fillWidth : true
                    action: newSegment
                }
                TableView {
                    id: bodySegmentTableView
                    Layout.fillWidth : true
                    Layout.fillHeight : true
                    Layout.minimumWidth: bodySegmentGroup.Layout.preferredWidth
                    Layout.preferredWidth: bodySegmentGroup.Layout.preferredWidth
                    model: _myBodySectionPersonalizing.modelBodySegment
                    headerVisible: false
                    selectionMode: SelectionMode.SingleSelection
                    TableViewColumn {
                        role: "NameRole"
                        title: "Name"
                        resizable: false
                    }
                    onModelChanged: {
//                        console.log("bodysegment onModelChanged " + _myBodySectionPersonalizing.currentBodySegment + " " + currentRow)
                        currentRow=-1
                        console.log("bodysegment onModelChanged cur/rentRow " +currentRow)
                    }
                    onCurrentRowChanged: {
                        if (currentRow > -1) {
//                            console.log("bodysegment onCurrentRowChanged " +  model.get(currentRow) + " " + currentRow)
                            window.currentSegment = model.get(currentRow)
                        }
                        else {
                            window.currentSegment=""
                        }
                    }
                    Menu { id: contextMenuBodySegment
                        MenuItem {
                            action: renameBodySegmentAction
                        }
                        MenuItem {
                            action: deleteBodySegmentAction
                        }
                    }
                    rowDelegate: Item {
                        Rectangle {
                            anchors {
                                left: parent.left
                                right: parent.right
                                verticalCenter: parent.verticalCenter
                            }//anchors
                            height: parent.height
                            color: styleData.selected ? 'lightblue' : 'white'
                            MouseArea {
                                anchors.fill: parent
                                acceptedButtons: Qt.RightButton
                                propagateComposedEvents: true
                                onReleased: {
                                    if (typeof styleData.row === 'number') {
                                        bodySegmentTableView.currentRow = styleData.row
                                        if (mouse.button === Qt.RightButton) {
                                            contextMenuBodySegment.popup()
                                        }//if
                                    }//if
                                    mouse.accepted = false
                                }//onReleased
                            }//MouseArea
                        }//Rectangle
                    }//rowDelegate
                }
            }
        }
        GroupBox {
            id: currentSegmentGroup
            enabled: false
            property double value_axialrot: 0;
            property double value_tilt: 0;
            property double value_position: 0;
            title: "Current Body Section"
            Layout.fillWidth : true
            anchors.margins: itemMargin
            ColumnLayout {
                anchors.fill: parent
                anchors.margins: itemMargin
                Label {
                    id: bodysegmentText
                    Layout.fillWidth : true
                    text: "Body Segment Axis"
                    horizontalAlignment: TextInput.AlignHCenter
                }
                ComboTableComponent {
                    id: bodysegment1
                    Layout.fillWidth : true
                    implicitTableHeight: 60

                    internalComboList: _myBodySectionPersonalizing.hbmlandmarks
                    internalTableModel: _myBodySectionPersonalizing.lislandmarkprox
                    onAddInTable: {
                        if (bodySegmentTableView.currentRow > -1)
                            _myBodySectionPersonalizing.setProxLandmark(bodySegmentTableView.model.get(bodySegmentTableView.currentRow), comboItem)
                    }
                    onSetCurrentItem: {
                        if (bodySegmentTableView.currentRow > -1) {
                            _myAnthropoModelDisplay.highlightSourceSegmentLandmark( tableItem, true)
                            bodysegment2.clear()
                        }
                    }
                    onRemoveCurrentItem: {
                        if (bodySegmentTableView.currentRow > -1)
                            _myBodySectionPersonalizing.removeProxLandBodySegment(bodySegmentTableView.model.get(bodySegmentTableView.currentRow), tableItem)
                    }
                }
                ComboTableComponent {
                    id: bodysegment2
                    Layout.fillWidth : true
                    implicitTableHeight: 60

                    internalComboList: _myBodySectionPersonalizing.hbmlandmarks
                    internalTableModel: _myBodySectionPersonalizing.lislandmarkdist
                    onAddInTable: {
                        if (bodySegmentTableView.currentRow > -1)
                            _myBodySectionPersonalizing.setDistLandmark(bodySegmentTableView.model.get(bodySegmentTableView.currentRow), comboItem)
                    }
                    onSetCurrentItem: {
                        if (bodySegmentTableView.currentRow > -1) {
                            bodysegment1.clear()
                            _myAnthropoModelDisplay.highlightSourceSegmentLandmark( tableItem, true)
                        }
                    }
                    onRemoveCurrentItem: {
                        if (bodySegmentTableView.currentRow > -1)
                            _myBodySectionPersonalizing.removeDistLandBodySegment(bodySegmentTableView.model.get(bodySegmentTableView.currentRow), tableItem)
                    }
                }
            }
        }
    }



    Action {
        id: newSegment
        text: qsTr("Add New Body Segment")
        onTriggered:
            nameBodySegmentDialog.open()
    }
    Action {
        id: deleteBodySegmentAction
        text: qsTr("Delete")
        onTriggered: {
            _myBodySectionPersonalizing.deleteBodySegment(window.currentSegment)
        }
    }
    Action {
        id: renameBodySegmentAction
        text: qsTr("Rename")
        onTriggered: {
            renameBodySegmentDialog.open()
        }
    }
    Dialog {
        id: nameBodySegmentDialog
        title: qsTr("Name of the new Body Segment")
        standardButtons: StandardButton.Ok | StandardButton.Cancel
        property bool spy
        onAccepted: {
            if (modelname.length > 0) {
                spy = _myBodySectionPersonalizing.newBodySegment(modelname.text)
                if (!(spy))
                    _warningDialog.open()
                else {
                    window.currentSegment = modelname.text
                    modelname.text=""
                }
            }
        }
        onVisibleChanged: {
            if (visible == true) {
                modelname.text=""
            }
        }
        TextField {
            id: modelname
            Layout.fillWidth: true
            anchors.left: parent.left
            anchors.right: parent.right
            focus: true
            text: ""
        }
        Component.onCompleted: {
            width=500;
            modelname.text=""
        }

    }
    Dialog {
        id: renameBodySegmentDialog
        title: qsTr("New name of the Body Segment")
        standardButtons: StandardButton.Ok | StandardButton.Cancel
        property bool spy
        onAccepted: {
            renameBodySegmentDialog.spy = _myBodySectionPersonalizing.renameBodySegment(_myBodySectionPersonalizing.modelBodySegment.get( bodySegmentTableView.currentRow), modelrename.text)
            if (!(spy))
                _warningDialog.open()
            else {
                _myBodySectionPersonalizing.currentBodySegment = modelrename.text
            }
        }
        onVisibleChanged: {
            if (visible == true) {
                if (bodySegmentTableView.currentRow > -1)
                    modelrename.text=_myBodySectionPersonalizing.modelBodySegment.get( bodySegmentTableView.currentRow)
                else
                    modelrename.text=""
            }
        }
        TextField {
            id: modelrename
            Layout.fillWidth: true
            anchors.left: parent.left
            anchors.right: parent.right
            focus: true
        }
        Component.onCompleted: {
            width=500;
            if (bodySegmentTableView.currentRow > -1)
                modelrename.text=_myBodySectionPersonalizing.modelBodySegment.get( bodySegmentTableView.currentRow)
            else
                modelrename.text=""
        }
    }

    Component.onCompleted: {
        adjustWindowSizeToContent(20, 20)
        setCurrentWindowSizeFixed()
    }
}


