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
    title: "Body Dimensions"
    width : childrenRect.width + 20
    height : childrenRect.height + 20
    id: window


    property BodySectionPersonalizing _myBodySectionPersonalizing
    property PersoSourceTargetDialog _persoSourceTargetDialog
    property MessageDialog _warningDialog
    property AnthropoModelDisplay _myAnthropoModelDisplay


//    onVisibleChanged: {
//        if (visible === false) {
//            dimTabView.getTab(dimTabView.currentIndex).item.currentDimension = -1
//        }
//    }

    property alias dimensionSegmentTabItem: tabsegment.item
    property alias dimensionSectionTabItem: tabsection.item


    Connections {
        target: _myBodySectionPersonalizing
        onCurrentBodyDimChanged: {
            dimTabView.getTab(dimTabView.currentIndex).item.currentDimension = dimTabView.getTab(dimTabView.currentIndex).item.modelDimension.get(_myBodySectionPersonalizing.currentBodyDim)
            dimTabView.getTab(dimTabView.currentIndex).item.dimensionComponent =_myBodySectionPersonalizing.modelAnthropoComp(_myBodySectionPersonalizing.currentBodyDim)
        }
    }


    Connections {
        target: _myBodySectionPersonalizing
        onModelDimensionSectionChanged: {
            if (dimTabView.currentIndex==1) {
                dimTabView.getTab(dimTabView.currentIndex).item.currentDimension = _myBodySectionPersonalizing.modelDimensionSection.get(_myBodySectionPersonalizing.currentBodyDim)
            }
        }
    }
    Connections {
        target: _myBodySectionPersonalizing
        onModelDimensionSegmentChanged: {
            if (dimTabView.currentIndex==0) {
                dimTabView.getTab(dimTabView.currentIndex).item.currentDimension = _myBodySectionPersonalizing.modelDimensionSegment.get(_myBodySectionPersonalizing.currentBodyDim)
            }
        }
    }
    Component {
        id: dimensionSegmentComp
        BodyDimensionTab {
            id: dimensionSegmentTab
            dimensionType: dimensionTypeSegment
            modelDimension: _myBodySectionPersonalizing.modelDimensionSegment
            componentList: _myBodySectionPersonalizing.listBodySegment
        }
    }
    Component {
        id: dimensionSectionComp
        BodyDimensionTab {
            id: dimensionSectionTab
            dimensionType: dimensionTypeSection
            modelDimension: _myBodySectionPersonalizing.modelDimensionSection
            componentList: _myBodySectionPersonalizing.listBodysection
        }
    }
    function initSegment() {
        dimensionSegmentTabItem._myBodySectionPersonalizing = window._myBodySectionPersonalizing
        dimensionSegmentTabItem.dimensionComponent=_myBodySectionPersonalizing.modelAnthropoComp(_myBodySectionPersonalizing.currentBodyDim)
        dimensionSegmentTabItem._myAnthropoModelDisplay = window._myAnthropoModelDisplay
    }
    function initSection() {
        dimensionSectionTabItem._myBodySectionPersonalizing = window._myBodySectionPersonalizing
        dimensionSectionTabItem.dimensionComponent=_myBodySectionPersonalizing.modelAnthropoComp(_myBodySectionPersonalizing.currentBodyDim)
        dimensionSectionTabItem._myAnthropoModelDisplay = window._myAnthropoModelDisplay
    }

    ColumnLayout {
        anchors.fill: parent
        anchors.margins : itemMargin
        TabView {
            id: dimTabView
            Layout.fillHeight: true
            Layout.fillWidth: true
            Layout.row: 0
            anchors.margins : itemMargin
            frameVisible: false
            Tab {
                id: tabsegment
                title: "Segment"
                active: true
                onLoaded: {
                    initSegment()
                }
                onFocusChanged: {
                    if (!focus) {
                        console.log("onFocusChanged tabsegment")
                        _myBodySectionPersonalizing.currentBodyDim=""
                        tabsegment.item.currentDimension=-1
                        tabsegment.item.dimensionComponent =_myBodySectionPersonalizing.modelAnthropoComp(_myBodySectionPersonalizing.currentBodyDim)
                    }
                }
            }
            Tab {
                id: tabsection
                title: "Sections"
                anchors.fill: parent
                active: true
                onLoaded: {
                    initSection()
                }
                onFocusChanged: {
                    if (!focus) {
                        console.log("onFocusChanged tabsection")
                        _myBodySectionPersonalizing.currentBodyDim=""
                        tabsection.item.currentDimension=-1
                        tabsection.item.dimensionComponent =_myBodySectionPersonalizing.modelAnthropoComp(_myBodySectionPersonalizing.currentBodyDim)
                    }
                }
            }
            onFocusChanged: {
                console.log("onFocusChanged tabview")
            }
        }
        Button {
            id: sourcebodydimButton
            Layout.fillWidth : true
            Layout.row: 1
            anchors.top:dimTabView.botom
            action: showtablesourceDim
        }
    }
    DimensionTypeSegment {
        id: dimensionTypeSegment
    }
    DimensionTypeSection {
        id: dimensionTypeSection
    }
    Action {
        id: showtablesourceDim
        text: qsTr("Dimension value on current HBM")
        onTriggered: {
            bodydimTableView.selection.clear()
            _persoSourceTargetDialog.showtarget=false
            _persoSourceTargetDialog.title = "Dimensions Source"
            _persoSourceTargetDialog.show()
            _persoSourceTargetDialog.width= 700

        }
    }
    Component.onCompleted: {
        tabsegment.sourceComponent=dimensionSegmentComp
        tabsection.sourceComponent=dimensionSectionComp
        initSegment()
        initSection()
        adjustWindowSizeToContent(250, 240)
        setCurrentWindowSizeFixed()
    }
}


