import QtQuick 2.0
import QtQuick.Controls 1.2
import QtQuick.Layouts 1.0
import Qt.labs.settings 1.0
import QtQuick.Dialogs 1.1
import QtQuick.Controls.Styles 1.2
import QtGraphicalEffects 1.0

import SofaBasics 1.0
import SofaWidgets 1.0

import piper.ContourDeformation 1.0
import VtkQuick 1.0
import piper.VtkDisplay 1.0
import piper.MetaViewManager 1.0

Item {
    objectName: "ContourDeformationModuleRoot"
    id: root
    anchors.fill: parent

    ContourDeformation {
        id: myContourDeformation
        Component.onCompleted : {
            myContourDeformation.displayModel();
        }
    }

    SplitView {
        anchors.fill: parent
        orientation: Qt.Horizontal
        layer.enabled: true

        SplitView {
            id: splitViewDisplayTools
            Layout.minimumWidth: 400
            Layout.fillWidth: true
            Layout.fillHeight: true
            orientation: Qt.Vertical

            Rectangle {
                color: "lightgrey"
                Layout.fillWidth: true
                height:250

                TabView {
                    id: tabView
                    anchors.fill: parent
                    Layout.fillWidth: true
                    Layout.minimumHeight: 250
                    Layout.preferredHeight: 250
                    Tab {
                        title: "Positioning"
                        Layout.fillWidth: true
                         id: tab1
                        ReposTab {
                            id: myReposTab
                        }
                    }
                    Tab {
                        title: "Personalization"
                        Layout.fillWidth: true
                        PersonalizeTab {
                            id: myPersonalizeTab
                        }
                    }
                    Tab {
                        title: "Display Options"
                        Layout.fillWidth: true
                        source: "qrc:///module/metaEditor/DisplayTab.qml";
                    }
                }
            }

            Item {
                RadialGradient {
                    anchors.fill: parent
                    gradient: Gradient {
                        GradientStop { position: 0.0; color: "#2980b9" }
                        GradientStop { position: 0.5; color: "#2c3e50" }
                    }
                    verticalRadius: horizontalRadius
                }

                VtkRenderWindow{
                    id: contourDeformationRenderWindow
                    objectName : "contourRepositioningRenderWindow"
                    anchors.fill : parent
                    Component.onCompleted : {
                        contextVtkDisplay.frameBuffer = Qt.binding(function(){ return contourDeformationRenderWindow })
                        context.loadDataIntoDisplay(true, true, true, true);
                    }
                }
            }
        }
    }
}
