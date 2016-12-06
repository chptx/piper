import QtQuick 2.3
import QtQuick.Controls 1.3
import QtQuick.Layouts 1.1
import QtQuick.Dialogs 1.2
import QtQuick.Window 2.2
import Qt.labs.settings 1.0
import QtQuick 2.5

import Piper 1.0
import piper.BodySectionPersonalizing 1.0
import piper.AnthropoModelDisplay 1.0

ModuleToolWindow
{
    width : childrenRect.width + 20
    height : childrenRect.height + 20
    id: window
    visible: false
    color: "white"
    title: "Dimensions Target"

    property AnthropoModelDisplay _myAnthropoModelDisplay
    property BodySectionPersonalizing _myBodySectionPersonalizing
    property bool showtarget

    property alias dimensionSegmentTabItem: tabsegment.item
    property alias dimensionSectionTabItem: tabsection.item


    function initSegment() {
        dimensionSegmentTabItem.currentRow=-1
        dimensionSegmentTabItem.selection.clear()
        //dimensionSegmentTabItem._myBodySectionPersonalizing.currentBodyDim=""
    }
    function initSection() {
        dimensionSectionTabItem.currentRow=-1
        dimensionSectionTabItem.selection.clear()
        //dimensionSectionTabItem._myBodySectionPersonalizing.currentBodyDim=""
    }

    onVisibleChanged: {
        _myBodySectionPersonalizing.currentBodyDim=""
        tabsegment.sourceComponent=dimensionSegmentComp
        tabsection.sourceComponent=dimensionSectionComp
        dimensionSegmentTabItem.currentRow=-1
        dimensionSegmentTabItem.selection.clear()
        dimensionSectionTabItem.selection.clear()
        dimensionSectionTabItem.currentRow=-1
    }


    Component {
        id: editableDelegateSection
        Item {
            Text {
                width: parent.width
                anchors.margins: 4
                anchors.left: parent.left
                anchors.verticalCenter: parent.verticalCenter
                elide: styleData.elideMode
                text: styleData.value !== undefined ? styleData.value : ""
                color: styleData.textColor
                visible: !styleData.selected
            }
            Loader {
                id: loaderEditorTargetSection
                anchors.fill: parent
                anchors.margins: 4
                Connections {
                    target: loaderEditorTargetSection.item
                    onEditingFinished: {
                        if (styleData.role === "ValueTargetRole") {
                            console.log("onEditingFinished " + styleData.row + " - " + styleData.column + " - " + loaderEditorTargetSection.item.text + " - " + window.showtarget )
                            dimensionSectionTabItem.model.setData(styleData.row, styleData.column, loaderEditorTargetSection.item.text)
                            _myBodySectionPersonalizing.setNewTargetValue(dimensionSectionTabItem.model.getDimName(styleData.row), loaderEditorTargetSection.item.text)
                            //dimensionSectionTabItem.selection.clear()
                        }
                    }
                }
                sourceComponent: styleData.selected ? editorTargetSection : null
                Component {
                    id: editorTargetSection
                    TextInput {
                        id: textinput
                        color: styleData.textColor
                        text: styleData.value
                        MouseArea {
                            id: mouseArea
                            anchors.fill: parent
                            hoverEnabled: true
                            onClicked: textinput.forceActiveFocus()
                        }
                    }
                }
            }
        }
    }

    Component {
        id: editableDelegate
        Item {
            Text {
                width: parent.width
                anchors.margins: 4
                anchors.left: parent.left
                anchors.verticalCenter: parent.verticalCenter
                elide: styleData.elideMode
                text: styleData.value !== undefined ? styleData.value : ""
                color: styleData.textColor
                visible: !styleData.selected
            }
            Loader {
                id: loaderEditor
                anchors.fill: parent
                anchors.margins: 4
                Connections {
                    target: loaderEditor.item
                    onEditingFinished: {
                        if (styleData.role === "ValueTargetRole") {
                            console.log("onEditingFinished " + styleData.row + " - " + styleData.column + " - " + loaderEditor.item.text + " - " + window.showtarget )
                            dimensionSegmentTabItem.model.setData(styleData.row, styleData.column, loaderEditor.item.text)
                            _myBodySectionPersonalizing.setNewTargetValue(dimensionSegmentTabItem.model.getDimName(styleData.row), loaderEditor.item.text)
                            //dimensionSegmentTabItem.selection.clear()
                        }
                    }
                }
                sourceComponent: styleData.selected ? editor : null
                Component {
                    id: editor
                    TextInput {
                        id: textinput
                        color: styleData.textColor
                        text: styleData.value
                        MouseArea {
                            id: mouseArea
                            anchors.fill: parent
                            hoverEnabled: true
                            onClicked: textinput.forceActiveFocus()
                        }
                    }
                }
            }
        }
    }

    Component {
        id: dimensionSectionComp
        TableView {
            id: bodysectionTable
            property BodySectionPersonalizing _myBodySectionPersonalizing:window._myBodySectionPersonalizing
            Layout.fillWidth: true
            model: _myBodySectionPersonalizing.bodySectionSourceTarget
            headerVisible: true
            selectionMode: SelectionMode.SingleSelection
            TableViewColumn {
                role: "NameDimRole"
                title: "Body Dimension"
                resizable: true
                movable: false
            }
            TableViewColumn {
                role: "TypeDimRole"
                title: "Type"
                resizable: true
                movable: false
            }
            TableViewColumn {
                role: "NameSectionRole"
                title: "Body Section"
                resizable: true
                movable: false
            }
            TableViewColumn {
                role: "ValueSourceRole"
                title: "Source Value"
                resizable: true
                movable: false
            }
            TableViewColumn {
                role: "ValueTargetRole"
                title: "Target Value"
                resizable: true
                visible: window.showtarget
                delegate: editableDelegateSection
                movable: false
            }
            onCurrentRowChanged: {
                console.log("onCurrentRowChanged bodytarget")
                if (currentRow>-1) {
                    console.log("onCurrentRowChanged bodytarget " + currentRow + " " + model.getDimName(currentRow))
                    _myBodySectionPersonalizing.currentBodyDim = model.getDimName(currentRow)
                }
            }
//            onModelChanged:{
//                console.log("onModelChanged bodytarget")
//                currentRow = model.find(_myBodySectionPersonalizing.currentBodyDim)
//            }
        }
    }
    Component {
        id: dimensionSegmentComp
        TableView {
            id: bodylengthTable
            property BodySectionPersonalizing _myBodySectionPersonalizing:window._myBodySectionPersonalizing
            Layout.fillWidth: true
            model: _myBodySectionPersonalizing.bodySegmentSourceTarget
            headerVisible: true
            selectionMode: SelectionMode.SingleSelection
            TableViewColumn {
                role: "NameDimRole"
                title: "Body Dimension"
                resizable: true
                movable: false
            }
            TableViewColumn {
                role: "TypeDimRole"
                title: "Type"
                resizable: true
                movable: false
            }
            TableViewColumn {
                role: "NameSectionRole"
                title: "Body Segment"
                resizable: true
                movable: false
            }
            TableViewColumn {
                role: "ValueSourceRole"
                title: "Source Value"
                resizable: true
                movable: false
            }
            TableViewColumn {
                role: "ValueTargetRole"
                title: "Target Value"
                resizable: true
                visible: window.showtarget
                delegate: editableDelegate
                movable: false
            }
            onCurrentRowChanged: {
                if (currentRow>-1)
                    _myBodySectionPersonalizing.currentBodyDim = model.getDimName(currentRow)
            }
//            onModelChanged:{
//                currentRow = model.get(_myBodySectionPersonalizing.currentBodyDim)
//            }
        }
    }
    ColumnLayout {
        anchors.fill: parent
        TabView {
            anchors.fill: parent
            anchors.top: parent.top
            anchors.bottom: closeButton.top
            Tab {
                id: tabsection
                title: "Body Sections"
                active: true
                onLoaded: {
                    initSection()
                }
                onFocusChanged: {
                    if (focus) {
                        _myBodySectionPersonalizing.currentBodyDim=""
                        item.currentRow=-1
                        item.selection.clear()
                    }
                }
            }
            Tab {
                id: tabsegment
                title: "Body Segment"
                active: true
                onLoaded: {
                    initSegment()
                }
                onFocusChanged: {
                    if (focus) {
                        _myBodySectionPersonalizing.currentBodyDim=""
                        item.currentRow=-1
                        item.selection.clear()
                    }
                }
            }
        }
        Button {
            id: closeButton
            Layout.fillWidth: true
            text: "Close"
            onClicked: {
                 _myBodySectionPersonalizing.currentBodyDim = ""
                window.close()
            }
        }
    }

    Component.onCompleted: {
        tabsegment.sourceComponent=dimensionSegmentComp
        tabsection.sourceComponent=dimensionSectionComp
        adjustWindowSizeToContent(20, 850)
    }

}

