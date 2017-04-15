import Qt.labs.settings 1.0
import QtQuick.Dialogs 1.2
import QtQuick 2.3
import QtQuick.Window 2.2
import QtQuick.Controls 1.4
import QtQuick.Layouts 1.2
import Piper 1.0
import piper.BodySectionPersonalizing 1.0
import piper.AnthropoModelDisplay 1.0


Rectangle {
    id: tab
    

    property variant modelDimension
    property variant dimensionType
    property variant componentList
    property variant dimensionComponent
    property int currentDimension:-1;
    
    


    onVisibleChanged:{
        bodydimTableView.currentRow=-1
        bodydimTableView.selection.clear()
    }


    color: "lightgray"
    ColumnLayout
    {
        anchors.fill: parent
        anchors.margins : itemMargin
        Button {
            id: newDimSegButton
            Layout.fillWidth : true
            action: newDimSeg
        }
        TableView {
            id: bodydimTableView
            Layout.fillWidth: true
            height: 240
            model: tab.modelDimension
            headerVisible: true
            selectionMode: SelectionMode.SingleSelection
            //currentRow: tab.currentDimension
            
            TableViewColumn {
                id: col_name
                role: "NameRole"
                title: "Name"
                movable: false
                resizable: true
                width: 160
            }
            TableViewColumn {
                id: col_type
                role:"TypeRole"
                title: "Type"
                resizable: false
                movable: false
                width: 160
                delegate: Item {
                    ComboBox {
                        id: typeCombo
                        //enabled: bodydimTableView.currentRow === styleData.row
                        anchors.fill:parent
                        model: tab.dimensionType
                        Component.onCompleted: {
                            currentIndex= find(bodydimTableView.model.getType(styleData.row))
                        }
                        onActivated: {
                            console.log("click " + bodydimTableView.model.getName(styleData.row) + " - " +typeCombo.textAt(index))
                            _myBodySectionPersonalizing.setBodydimType(bodydimTableView.model.getName(styleData.row),  typeCombo.textAt(index))
                        }
                    }
                }
            }

            TableViewColumn {
                id: col_ref
                role:"RefRole"
                title: "Ref Anthropo Comp"
                resizable: true
                movable: false
                width: 140
                delegate: Item {
                    ComboBox {
                        id: typeComboRef
                        anchors.fill:parent
                        property bool spy
                        model: tab.componentList
                        Component.onCompleted: {
                            currentIndex= find(bodydimTableView.model.getRef(styleData.row))
                        }
                        onModelChanged: {
                            if (styleData.row > -1) {
                                currentIndex= find(bodydimTableView.model.getRef(styleData.row))
                            }
                        }
                        onActivated: {
                            if (bodydimTableView.currentRow > -1 && index > 0) {
                                spy = _myBodySectionPersonalizing.setBodydimRef(bodydimTableView.model.getName(styleData.row),  typeComboRef.textAt(index))
                                if (spy) {
                                    bodydimsectionTableView.setCurrent( typeComboRef.textAt(index))
                                    _myAnthropoModelDisplay.highlightDimensionComponent( typeComboRef.textAt(index), true)
                                    bodydimsectionTableView.internalTableModel = _myBodySectionPersonalizing.modelAnthropoComp(_myBodySectionPersonalizing.currentBodyDim)
                                }
                                else {
                                    index = typeComboRef.find("Select")
                                }
                            }
                            else if (bodydimTableView.currentRow > -1 && index == 0) {
                                _myBodySectionPersonalizing.removeBodydimRef(bodydimTableView.model.getName(styleData.row),  typeComboRef.textAt(index))
                                _myAnthropoModelDisplay.highlightDimensionComponent( typeComboRef.textAt(index), true)
                                bodydimsectionTableView.internalTableModel = _myBodySectionPersonalizing.modelAnthropoComp(_myBodySectionPersonalizing.currentBodyDim)
                            }
                        }
                    }
                }
            }

            TableViewColumn {
                id: col_relative
                role:"RelativeRole"
                title: "Relative Dim"
                resizable: true
                movable: false
                width: 140
                delegate: Item {
                    CheckBox {
                        id: checkRelative
//                        enabled: bodydimTableView.currentRow === styleData.row
                        anchors.fill:parent
                        Component.onCompleted: {
                            checked= bodydimTableView.model.getIsRelative(styleData.row)
                        }
                        onClicked: {
                            _myBodySectionPersonalizing.setBodydimRelative(bodydimTableView.model.getName(styleData.row), checked)
                            bodydimsectionTableView.internalTableModel = _myBodySectionPersonalizing.modelAnthropoComp(_myBodySectionPersonalizing.currentBodyDim)
                        }
                    }
                }
            }




            onCurrentRowChanged: {
                if (currentRow > -1) {
                    console.log("onCurrentRowChanged table  " +  model.getName(currentRow))
                    _myBodySectionPersonalizing.currentBodyDim = model.getName(currentRow)
                }
                else
                    _myBodySectionPersonalizing.currentBodyDim = ""
                bodydimsectionTableView.internalTableModel = _myBodySectionPersonalizing.modelAnthropoComp(_myBodySectionPersonalizing.currentBodyDim)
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
                    }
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
        }
        GroupBox {
            id:bodydimsectionass
            enabled: bodydimTableView.currentRow>-1
            Layout.fillWidth : true

            title: "Current Body Dimension:"
            ColumnLayout {
                anchors.fill: parent
                spacing: 0
                Label {
                    id: bodydimsectionText
                    Layout.fillWidth : true
                    width: 17
                    text: "Associated Anthropo Component:"
                    horizontalAlignment: TextInput.AlignHCenter
                }
                ComboTableSpinComponent {
                    id: bodydimsectionTableView
                    Layout.fillWidth : true
                    implicitTableHeight: 90
                    internalComboList: tab.componentList
                    internalTableModel: tab.dimensionComponent
                    onAddInTable: {
                        if (bodydimTableView.currentRow > -1) {
                            if (_myBodySectionPersonalizing.addAnthropoComp(bodydimTableView.model.getName(bodydimTableView.currentRow), comboItem)) {
                                bodydimsectionTableView.setCurrent( comboItem)
                                _myAnthropoModelDisplay.highlightDimensionComponent( comboItem, true)
                                bodydimsectionTableView.internalTableModel = _myBodySectionPersonalizing.modelAnthropoComp(_myBodySectionPersonalizing.currentBodyDim)
                            }
                        }
                    }
                    onSetCurrentItem: {
                        if (bodydimTableView.currentRow > -1) {
                            console.log("onSetCurrentItem " + tableItem)
                            _myAnthropoModelDisplay.highlightDimensionComponent( tableItem, true)
                        }
                    }
                    onRemoveCurrentItem: {
                        if (bodydimTableView.currentRow > -1) {
                            _myBodySectionPersonalizing.removeAnthropoComp(bodydimTableView.model.getName(bodydimTableView.currentRow), tableItem)
                            bodydimsectionTableView.internalTableModel = _myBodySectionPersonalizing.modelAnthropoComp(_myBodySectionPersonalizing.currentBodyDim)
                        }
                    }
                    onSetWeight: {
                        if (bodydimTableView.currentRow > -1) {
                            _myBodySectionPersonalizing.setAnthropoCompWeight(bodydimTableView.model.getName(bodydimTableView.currentRow), bodydimsectionTableView.internalTableModel.getName(tableItem), weight)
                            bodydimsectionTableView.internalTableModel = _myBodySectionPersonalizing.modelAnthropoComp(_myBodySectionPersonalizing.currentBodyDim)
                        }
                    }
                }
            }
        }

        Action {
            id: newDimSeg
            text: qsTr("Add New Dimension for segment")
            onTriggered: {
                nameDimensionDialog.open()
            }
        }
        Action {
            id: deleteBodydimAction
            text: qsTr("Delete")
            onTriggered: {
                _myBodySectionPersonalizing.deleteBodydim(bodydimTableView.model.getName( bodydimTableView.currentRow))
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
        Dialog {
            id: nameDimensionDialog
            title: qsTr("Name of the new Dimension")
            standardButtons: StandardButton.Ok | StandardButton.Cancel
            property bool spy
            onAccepted: {
                if (newname.text.length > 0) {
                    spy = _myBodySectionPersonalizing.newBodydim(newname.text, newtypeCombo.textAt(newtypeCombo.currentIndex))
                    if (!spy)
                        _warningDialog.open()
                }
            }
            onVisibleChanged: {
                if (visible == true) {
                    newname.text=""
                }
            }
            RowLayout {
                width: parent.width
                TextField {
                    id: newname
                    Layout.fillWidth: true
                    focus: true
                    text: ""
                }
                ComboBox {
                    id: newtypeCombo
                    Layout.fillWidth: true
                    model: tab.dimensionType
                    Component.onCompleted: width=120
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
                spy = _myBodySectionPersonalizing.renameBodydim(bodydimTableView.model.getName( bodydimTableView.currentRow), modelrenamedim.text)
                if (!(spy))
                    _warningDialog.open()
            }
            onVisibleChanged: {
                if (visible == true) {
                    if (bodydimTableView.currentRow>-1)
                        modelrenamedim.text=bodydimTableView.model.getName( bodydimTableView.currentRow)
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
                    modelrenamedim.text=bodydimTableView.model.getName( bodydimTableView.currentRow)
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
    }
}
