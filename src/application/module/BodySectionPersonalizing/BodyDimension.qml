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
        if (visible === false)
            deselectAllBodydim()
    }


    function deselectAllBodydim() {
        _myBodySectionPersonalizing.setCurrentAnthropoComp("")
        _myBodySectionPersonalizing.currentBodyDim=""

    }

    property alias dimensionSegmentTabItem: tabsegment.item
    property alias dimensionSectionTabItem: tabsection.item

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
//        dimensionSegmentTabItem.dimensionType= dimensionTypeSegment
//        dimensionSegmentTabItem.modelDimension= _myBodySectionPersonalizing.modelDimensionSegment
//        dimensionSegmentTabItem.componentList= _myBodySectionPersonalizing.listBodySegment
    }
    function initSection() {
        dimensionSectionTabItem._myBodySectionPersonalizing = window._myBodySectionPersonalizing
//        dimensionSectionTabItem.dimensionType= dimensionTypeSection
//        dimensionSectionTabItem.modelDimension= _myBodySectionPersonalizing.modelDimensionSection
//        dimensionSectionTabItem.componentList= _myBodySectionPersonalizing.listAnthropoSection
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
            }
            Tab {
                id: tabsection
                title: "Sections"
                anchors.fill: parent
                active: false
                onLoaded: {
                    initSection()
                }
            }
            onCurrentIndexChanged: deselectAllBodydim()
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
        console.log("window Component.onCompleted")
        tabsegment.sourceComponent=dimensionSegmentComp
        tabsection.sourceComponent=dimensionSectionComp
        adjustWindowSizeToContent(250, 220)
        setCurrentWindowSizeFixed()
    }
}


