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
//        dimensionSegmentTabItem.model = _myBodySectionPersonalizing.BodySegmentSourceTarget
        dimensionSegmentTabItem.currentRow=-1
        dimensionSegmentTabItem.selection.clear()
    }
    function initSection() {
//        dimensionSectionTabItem.model = _myBodySectionPersonalizing.BodySectionSourceTarget
        dimensionSectionTabItem.currentRow=-1
        dimensionSectionTabItem.selection.clear()
    }

    onVisibleChanged: {
        _myBodySectionPersonalizing.currentBodyDim=""
        tabsegment.sourceComponent=dimensionSegmentComp
        tabsection.sourceComponent=dimensionSectionComp
        dimensionSegmentTabItem.currentRow=-1
        dimensionSegmentTabItem.selection.clear()
        dimensionSectionTabItem.selection.clear()
        dimensionSectionTabItem.currentRow=-1
        initSection()
        initSegment()
    }

    //    Connections {
    //        target: _myBodySectionPersonalizing
    //        onAnthropoModelChanged: {
    //            console.log("i am here " + _myBodySectionPersonalizing.currentBodyDim)

    //        }
    //    }

    //    Connections {
    //        target: _myBodySectionPersonalizing
    //        onBodySectionSourceTargetChanged: {
    //            console.log("onBodySectionSourceTargetChanged")
    //            initSection()
    //        }
    //    }

    //    Connections {
    //        target: _myBodySectionPersonalizing
    //        onBodySegmentSourceTargetChanged: {
    //            console.log("onBodySectionSourceTargetChanged")
    //            initSegment()
    //        }
    //    }

    Item {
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
                                dimensionSectionTabItem.model.setData(styleData.row, styleData.column, loaderEditorTargetSection.item.text)
                                _myBodySectionPersonalizing.setNewTargetValue(dimensionSectionTabItem.model.getDimName(styleData.row), loaderEditorTargetSection.item.text)
                                dimensionSectionTabItem.model.currentRow = -1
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
    }

    Item {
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
                                dimensionSegmentTabItem.model.setData(styleData.row, styleData.column, loaderEditor.item.text)
                                _myBodySectionPersonalizing.setNewTargetValue(dimensionSegmentTabItem.model.getDimName(styleData.row), loaderEditor.item.text)
                                dimensionSegmentTabItem.model.currentRow = -1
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
    }
    Component {
        id: dimensionSectionComp
        TableView {
            id: bodysectionTable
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
                if (currentRow>-1) {
                    console.log("onCurrentRowChanged section " +model.getDimName(currentRow) )
                    _myBodySectionPersonalizing.currentBodyDim = model.getDimName(currentRow)
                }
                else
                    _myBodySectionPersonalizing.currentBodyDim = ""
            }
            onModelChanged: {
                console.log("onModelChanged section " + currentRow)
                currentRow = -1
            }
            onVisibleChanged: currentRow = -1
        }
    }
    Component {
        id: dimensionSegmentComp
        TableView {
            id: bodylengthTable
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
                if (currentRow>-1) {
                    console.log("onCurrentRowChanged segment " +model.getDimName(currentRow) )
                    _myBodySectionPersonalizing.currentBodyDim = model.getDimName(currentRow)
                }
                else
                    _myBodySectionPersonalizing.currentBodyDim = ""
            }
            onModelChanged: {
                console.log("onModelChanged secgment " + currentRow)
                currentRow = -1
            }
            onVisibleChanged: currentRow = -1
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
                sourceComponent:dimensionSegmentComp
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
                sourceComponent:dimensionSectionComp
            }
            //            Connections {
            //                target: _myBodySectionPersonalizing
            //                onCurrentBodyDimChanged: {
            //                    if (isSegmentDimensionType(_myBodySectionPersonalizing.currentBodyDim)) {
            //                        dimTabView.getTab(dimTabView.currentIndex).item.bodylengthTable.model = dimTabView.getTab(dimTabView.currentIndex).item.modelDimension.get(_myBodySectionPersonalizing.currentComponent)
            //                    }
            //                }
            //            }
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
        adjustWindowSizeToContent();
        height += 300;
        width += 780;
    }

}

