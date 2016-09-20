import Qt.labs.settings 1.0
import QtQuick.Dialogs 1.2
import QtQuick 2.3
import QtQuick.Window 2.2
import QtQuick.Controls 1.4
import QtQuick.Layouts 1.2
import Piper 1.0
import piper.BodySectionPersonalizing 1.0

ModuleToolWindow
{
    title: "Body Dimensions"
    width : childrenRect.width + 20
    height : childrenRect.height + 20
    id: window


    property BodySectionPersonalizing _myBodySectionPersonalizing
    property PersoSourceTargetDialog _persoSourceTargetDialog
    property MessageDialog _warningDialog


    onVisibleChanged: {
        deselectAllBodydim()
    }


    function deselectAllBodydim() {
        _myBodySectionPersonalizing.setCurrentBodydim("")
        bodydimTableView.currentRow=-1
        bodydimTableView.selection.clear()
    }

    ColumnLayout
    {
        anchors.fill: parent
        anchors.margins : itemMargin
        Button {
            id: newBodyDimButton
            Layout.fillWidth : true
            action: newDim
        }
        TableView {
            id: bodydimTableView
            Layout.fillWidth : true
            height: 240
            model: _myBodySectionPersonalizing.modelBodydim
            headerVisible: true
            selectionMode: SelectionMode.SingleSelection

            onModelChanged: {
                if (currentRow > -1) {
                    //_myBodySectionPersonalizing.setCurrentBodydim(bodydimTableView.model.getName(currentRow))
                    bodydimsectionTableView.clear()
                    bodydimTableView.selection.select(currentRow, currentRow)
                    if (bodydimTableView.model.getRef(currentRow) !== "Select")
                        bodydimsectionass.enabled=true
                    else
                        bodydimsectionass.enabled=false
                }
                else {
                    deselectAllBodydim()
                    bodydimsectionass.enabled=false
                }
            }

            TableViewColumn {
                id: col_name
                role: "NameRole"
                title: "Name"
                movable: false
                resizable: true
                width: 200
            }
            TableViewColumn {
                id: col_type
                role:"TypeRole"
                title: "Type"
                resizable: false
                movable: false
                width: 80
                delegate: Item {
                    ComboBox {
                        id: typeCombo
                        enabled: false
                        anchors.fill:parent
                        model: mylistetype
                        Component.onCompleted: {
                            currentIndex= find(bodydimTableView.model.getType(styleData.row))
                        }
                        onActivated: {
                            if (bodydimTableView.currentRow > -1) {
                                _myBodySectionPersonalizing.setBodydimType(bodydimTableView.model.getName(bodydimTableView.currentRow),  typeCombo.textAt(index))
                            }
                        }
                        Connections {
                            target: bodydimTableView
                            onCurrentRowChanged: {
                                if (bodydimTableView.currentRow > -1 && bodydimTableView.currentRow === styleData.row)
                                    typeCombo.enabled=true
                                else
                                    typeCombo.enabled=false
                            }
                        }
                        Connections {
                            target: bodydimTableView
                            onModelChanged: {
                                if (bodydimTableView.currentRow > -1 && bodydimTableView.currentRow === styleData.row)
                                    typeCombo.enabled=true
                                else
                                    typeCombo.enabled=false
                            }
                        }
                    }
                }
            }

            TableViewColumn {
                id: col_ref
                role:"RefRole"
                title: "Ref Body Section"
                resizable: false
                movable: false
                width: 120
                delegate: Item {
                    ComboBox {
                        id: typeComboRef
                        enabled: false
                        anchors.fill:parent
                        model: _myBodySectionPersonalizing.listBodysection
                        Component.onCompleted: {
                            currentIndex= find(bodydimTableView.model.getRef(styleData.row))
                        }
                        onActivated: {
                            if (bodydimTableView.currentRow > -1 && index > 0) {
                                _myBodySectionPersonalizing.setBodydimRef(bodydimTableView.model.getName(bodydimTableView.currentRow),  typeComboRef.textAt(index))
                                _myBodySectionPersonalizing.setCurrentBodysectiondim( typeComboRef.textAt(index))
                            }
                            else if (bodydimTableView.currentRow > -1 && index == 0) {
                                _myBodySectionPersonalizing.removeBodydimRef(bodydimTableView.model.getName(bodydimTableView.currentRow),  typeComboRef.textAt(index))
                            }
                        }
                        Connections {
                            target: bodydimTableView
                            onCurrentRowChanged: {
                                if (bodydimTableView.currentRow > -1 && bodydimTableView.currentRow === styleData.row)
                                    typeComboRef.enabled=true
                                else
                                    typeComboRef.enabled=false
                            }
                        }
                        Connections {
                            target: bodydimTableView
                            onModelChanged: {
                                if (bodydimTableView.currentRow > -1 && bodydimTableView.currentRow === styleData.row)
                                    typeComboRef.enabled=true
                                else
                                    typeComboRef.enabled=false
                            }
                        }
                    }
                }
            }

            Menu { id: contextMenuBodyDim
                MenuItem {
                    action: renameBodydimAction
                }
                MenuItem {
                    action: deleteBodydimAction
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
                                bodydimTableView.currentRow = styleData.row
                                if (mouse.button === Qt.RightButton) {
                                    contextMenuBodyDim.popup()
                                }//if
                            }//if
                            mouse.accepted = false
                        }//onReleased
                    }//MouseArea
                }//Rectangle
            }//rowDelegate
            onCurrentRowChanged: {
                if (currentRow > -1) {
                    _myBodySectionPersonalizing.setCurrentBodydim(bodydimTableView.model.getName(currentRow))
                    bodydimsectionTableView.clear()
                    bodydimTableView.selection.select(currentRow, currentRow)

                    if (bodydimTableView.model.getRef(currentRow) !== "Select")
                        bodydimsectionass.enabled=true
                    else
                        bodydimsectionass.enabled=false
                }
                else {
                    deselectAllBodydim()
                    bodydimsectionass.enabled=false
                }
            }
        }
        GroupBox {
            id:bodydimsectionass
            enabled: false
            Layout.fillWidth : true

            title: "Current Body dimension:"
            ColumnLayout {
                anchors.fill: parent
                spacing: 0
                Label {
                    id: bodydimsectionText
                    Layout.fillWidth : true
                   width: 17
                    text: "Associated Body Sections:"
                    horizontalAlignment: TextInput.AlignHCenter
                }
                ComboTableSpinComponent {
                    id: bodydimsectionTableView
                    Layout.fillWidth : true
                    implicitTableHeight: 90
                    internalComboList: _myBodySectionPersonalizing.listBodysection
                    internalTableModel: _myBodySectionPersonalizing.modelBodysectiondim
                    onAddInTable: {
                        if (bodydimTableView.currentRow > -1) {
                            _myBodySectionPersonalizing.addBodySectiondim(bodydimTableView.model.getName(bodydimTableView.currentRow), comboItem)
                            _myBodySectionPersonalizing.setCurrentBodysectiondim( comboItem)
                        }
                    }
                    onSetCurrentItem: {
                        if (bodydimTableView.currentRow > -1)
                            _myBodySectionPersonalizing.setCurrentBodysectiondim( tableItem)
                    }
                    onRemoveCurrentItem: {
                        if (bodydimTableView.currentRow > -1)
                            _myBodySectionPersonalizing.removeBodySectiondim(bodydimTableView.model.getName(bodydimTableView.currentRow), tableItem)
                    }
                    onSetWeight: {
                        _myBodySectionPersonalizing.setBodysectiondimWeight(bodydimTableView.model.getName(bodydimTableView.currentRow), bodydimsectionTableView.internalTableModel.getName(tableItem), weight)
                    }
//                    Connections {
//                        target: _myBodySectionPersonalizing
//                        onCurrentBodySectiondimChanged: bodydimsectionTableView.setCurrent( _myBodySectionPersonalizing.getCurrentBodySectionDim())
//                    }
                }
            }
        }
        Button {
            id: sourcebodydimButton
            Layout.fillWidth : true
            action: showtablesourceDim
        }



    }

    Action {
        id: newDim
        text: qsTr("Add New Dimension")
        onTriggered: {
            nameDimensionDialog.open()
        }
    }
    Action {
        id: deleteBodydimAction
        text: qsTr("Delete")
        onTriggered: {
            _myBodySectionPersonalizing.deleteBodydim(_myBodySectionPersonalizing.modelBodydim.getName( bodydimTableView.currentRow))
            bodydimTableView.currentRow=-1
        }
    }
    Action {
        id: renameBodydimAction
        text: qsTr("Rename")
        onTriggered: {
            renameBodyDimDialog.open()
        }
    }
    Action {
        id: showtablesourceDim
        text: qsTr("Dimension value on current HBM")
        onTriggered: {
            bodydimTableView.selection.clear()
            _persoSourceTargetDialog.showtarget=false
            _persoSourceTargetDialog.show()
            _persoSourceTargetDialog.width= 700

        }
    }
    Dialog {
        id: nameDimensionDialog
        title: qsTr("Name of the new Dimension")
        standardButtons: StandardButton.Ok | StandardButton.Cancel
        property bool spy
        onAccepted: {
            if (newname.text.length > 0) {
                spy = _myBodySectionPersonalizing.newBodydim(newname.text, newtypeCombo.textAt(newtypeCombo.currentIndex))
                if (!(spy))
                    _warningDialog.open()
                else {
                    //_myBodySectionPersonalizing.setCurrentBodydim(newname.text)
                    bodydimTableView.currentRow = bodydimTableView.model.get(newname.text)
//                    bodydimTableView.selection.clear()
//                    bodydimTableView.selection.select(bodydimTableView.currentRow, bodydimTableView.currentRow)
                    newname.text=""
                    newtypeCombo.currentIndex=0
                }
            }
        }
        RowLayout {
            width: parent.width
            TextField {
                id: newname
                width: parent.width / 2
                Layout.fillWidth: true
                anchors.left: parent.left
                anchors.right: parent.right
                focus: true
                text: ""
            }
            ComboBox {
                id: newtypeCombo
                width: parent.width / 2
                model: mylistetype
            }

        }
        Component.onCompleted: {
            width=500;
            newname.text=""
            newtypeCombo.currentIndex=0
        }
    }
    Dialog {
        id: renameBodyDimDialog
        title: qsTr("New name of the Body Dimension")
        standardButtons: StandardButton.Ok | StandardButton.Cancel
        property bool spy
        onAccepted: {
            spy = _myBodySectionPersonalizing.renameBodydim(_myBodySectionPersonalizing.modelBodydim.getName( bodydimTableView.currentRow), modelrenamedim.text)
            if (!(spy))
                _warningDialog.open()
            else {
                //_myBodySectionPersonalizing.setCurrentBodydim(newname.text)
                bodydimTableView.currentRow = bodydimTableView.model.get(modelrenamedim.text)
                bodydimTableView.selection.select(bodydimTableView.currentRow, bodydimTableView.currentRow)
                modelrenamedim.text=""
            }
        }
        onVisibleChanged: {
            if (visible == true) {
                if (bodydimTableView.currentRow>-1)
                    modelrenamedim.text=_myBodySectionPersonalizing.modelBodydim.getName( bodydimTableView.currentRow)
                else
                    modelrenamedim.text=""
            }
        }
        TextField {
            id: modelrenamedim
            Layout.fillWidth: true
            anchors.left: parent.left
            anchors.right: parent.right
            focus: true
        }
        Component.onCompleted: {
            width=500;
            if (bodydimTableView.currentRow>-1)
                modelrenamedim.text=_myBodySectionPersonalizing.modelBodydim.getName( bodydimTableView.currentRow)
            else
                modelrenamedim.text=""
        }
    }
    MessageDialog {
        id: _warningDialog
        title: "WARNING:"
        icon: StandardIcon.Warning
        text: "This name already exist."
        standardButtons: StandardButton.Ok
    }
    Component.onCompleted: {
        adjustWindowSizeToContent(20, 220)
        setCurrentWindowSizeFixed()
    }
}


