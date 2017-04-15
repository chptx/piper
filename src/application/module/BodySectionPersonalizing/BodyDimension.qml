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
         _myBodySectionPersonalizing.currentBodyDim = ""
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
        onAnthropoModelChanged: {
            if (visible) {
                console.log("onAnthropoModelChanged tag " + _myBodySectionPersonalizing.currentBodyDim)
                dimTabView.getTab(dimTabView.currentIndex).item.currentDimension = dimTabView.getTab(dimTabView.currentIndex).item.modelDimension.get(_myBodySectionPersonalizing.currentBodyDim)
                dimTabView.getTab(dimTabView.currentIndex).item.dimensionComponent =_myBodySectionPersonalizing.modelAnthropoComp(_myBodySectionPersonalizing.currentBodyDim)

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
        console.log("initSegment")
        if (dimensionSectionTabItem !== null)
        dimensionSegmentTabItem.dimensionType = dimensionTypeSegment
//        dimensionSegmentTabItem.deselectAllBodyDim()
        dimensionSegmentTabItem.dimensionComponent=_myBodySectionPersonalizing.modelAnthropoComp(_myBodySectionPersonalizing.currentBodyDim)
    }
    function initSection() {
        console.log("initSection")
        if (dimensionSegmentTabItem !== null)
        dimensionSectionTabItem.dimensionType = dimensionTypeSection
//        dimensionSectionTabItem.deselectAllBodyDim()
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
                active: true
                onLoaded: {
                    initSegment()
                }
                onFocusChanged: {
                    if (!focus) {
                        _myBodySectionPersonalizing.currentBodyDim=""
                    }
                }
                sourceComponent:dimensionSegmentComp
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
                        _myBodySectionPersonalizing.currentBodyDim=""
                    }
                }
                sourceComponent:dimensionSectionComp

            }
        }
//        Button {
//            id: sourcebodydimButton
//            Layout.fillWidth : true
//            Layout.row: 1
//            anchors.top:dimTabView.botom
//            action: showtablesourceDim
//        }
    }
    DimensionTypeSegment {
        id: dimensionTypeSegment
    }
    DimensionTypeSection {
        id: dimensionTypeSection
    }
//    PersoSourceTargetDialog {
//        id: persoSourceNoTargetDialog
//        showtarget: false
//    }
//    Action {
//        id: showtablesourceDim
//        text: qsTr("Dimension value on current HBM")
//        onTriggered: {
//            _myBodySectionPersonalizing.currentComponent=""
//            persoSourceNoTargetDialog.title = "Dimensions Source"
//            persoSourceNoTargetDialog.show()
//            persoSourceNoTargetDialog.width= 700

//        }
//    }
    Component.onCompleted: {
//        persoSourceNoTargetDialog._myBodySectionPersonalizing = _myBodySectionPersonalizing
//        persoSourceNoTargetDialog._myAnthropoModelDisplay = _myAnthropoModelDisplay
        adjustWindowSizeToContent();
        height += 240;
        width += 350;
        setCurrentWindowSizeFixed();
    }
}


