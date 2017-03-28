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
    property MessageDialog _warningDialog
    property AnthropoModelDisplay _myAnthropoModelDisplay

    property alias dimensionSegmentTabItem: tabsegment.item
    property alias dimensionSectionTabItem: tabsection.item

    onVisibleChanged: {
        console.log("Body Dimensions onVisibleChanged")
         _myBodySectionPersonalizing.setCurrentBodyDim("");
        dimTabView.getTab(dimTabView.currentIndex).item.currentDimension =  ""
        dimTabView.getTab(dimTabView.currentIndex).item.dimensionComponent =_myBodySectionPersonalizing.modelAnthropoComp("")
        dimTabView.getTab(dimTabView.currentIndex).item.deselectAllBodyDim()
    }

    Connections {
        target: _myBodySectionPersonalizing
        onCurrentBodyDimChanged: {
            if (visible) {
                dimTabView.getTab(dimTabView.currentIndex).item.currentDimension = dimTabView.getTab(dimTabView.currentIndex).item.modelDimension.get(_myBodySectionPersonalizing.currentBodyDim)
                dimTabView.getTab(dimTabView.currentIndex).item.dimensionComponent =_myBodySectionPersonalizing.modelAnthropoComp(_myBodySectionPersonalizing.currentBodyDim)
            }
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
        if (dimensionSectionTabItem !== null)
            dimensionSectionTabItem._myBodySectionPersonalizing.setCurrentBodyDim("")
        dimensionSegmentTabItem._myAnthropoModelDisplay = window._myAnthropoModelDisplay
        dimensionSegmentTabItem._myBodySectionPersonalizing = window._myBodySectionPersonalizing
        dimensionSegmentTabItem.dimensionType = dimensionTypeSegment
        dimensionSegmentTabItem.deselectAllBodyDim()
        dimensionSegmentTabItem.dimensionComponent=_myBodySectionPersonalizing.modelAnthropoComp(_myBodySectionPersonalizing.currentBodyDim)
    }
    function initSection() {
        if (dimensionSegmentTabItem !== null)
            dimensionSegmentTabItem._myBodySectionPersonalizing.setCurrentBodyDim("")
        dimensionSectionTabItem._myAnthropoModelDisplay = window._myAnthropoModelDisplay
        dimensionSectionTabItem._myBodySectionPersonalizing = window._myBodySectionPersonalizing
        dimensionSectionTabItem.dimensionType = dimensionTypeSection
        dimensionSectionTabItem.deselectAllBodyDim()
        dimensionSectionTabItem.dimensionComponent=_myBodySectionPersonalizing.modelAnthropoComp(_myBodySectionPersonalizing.currentBodyDim)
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
                active: false
                onLoaded: {
                    initSegment()
                }
                onFocusChanged: {
                    if (!focus) {
                        _myBodySectionPersonalizing.currentBodyDim=""
                        tabsegment.item.dimensionComponent =_myBodySectionPersonalizing.modelAnthropoComp(_myBodySectionPersonalizing.currentBodyDim)
                        tabsegment.item.deselectAllBodyDim()
                    }
                }
                sourceComponent:dimensionSegmentComp
            }
            Tab {
                id: tabsection
                title: "Sections"
                anchors.fill: parent
                active: false
                onLoaded: {
                    initSection()
                }
                onFocusChanged: {
                    if (!focus) {
                        _myBodySectionPersonalizing.currentBodyDim=""
                        tabsection.item.dimensionComponent =_myBodySectionPersonalizing.modelAnthropoComp(_myBodySectionPersonalizing.currentBodyDim)
                        tabsection.item.deselectAllBodyDim()
                    }
                }
                sourceComponent:dimensionSectionComp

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
    PersoSourceTargetDialog {
        id: persoSourceNoTargetDialog
        showtarget: false
    }
    Action {
        id: showtablesourceDim
        text: qsTr("Dimension value on current HBM")
        onTriggered: {
            _myBodySectionPersonalizing.currentBodyDim=""
            persoSourceNoTargetDialog.title = "Dimensions Source"
            persoSourceNoTargetDialog.show()
            persoSourceNoTargetDialog.width= 700

        }
    }
    Component.onCompleted: {
        persoSourceNoTargetDialog._myBodySectionPersonalizing = _myBodySectionPersonalizing
        persoSourceNoTargetDialog._myAnthropoModelDisplay = _myAnthropoModelDisplay
        dimensionSegmentTabItem._myBodySectionPersonalizing = _myBodySectionPersonalizing
        dimensionSegmentTabItem._myAnthropoModelDisplay = _myAnthropoModelDisplay
//        dimensionSectionTabItem._myBodySectionPersonalizing = _myBodySectionPersonalizing
//        dimensionSectionTabItem._myAnthropoModelDisplay = _myAnthropoModelDisplay
        adjustWindowSizeToContent();
        height += 240;
        width += 350;
        setCurrentWindowSizeFixed();
    }
}


