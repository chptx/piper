import QtQuick 2.0
import QtQuick.Layouts 1.0
import Qt.labs.settings 1.0
import QtQuick.Controls 1.2
import QtQuick.Dialogs 1.1

import piper.iitd 1.0


Item {

    layer.enabled: true

    SplitView {
        id: splitViewDisplayTools
        anchors.fill: parent
        orientation: Qt.Vertical

        Rectangle {

            Layout.fillWidth: true
            height:250

            TabView {
                id: tabView
                anchors.fill: parent
           //     anchors.margins: UI.margin
            //    tabPosition: UI.tabPosition
                Layout.fillWidth: true
                Layout.minimumHeight: 250
                Layout.preferredHeight: 250
                Tab {
                    title: "Display Options"
                    Layout.fillWidth: true
                    //  anchors.fill: parent
                     id: tab1
                    DisplayTab {
                        id: myDisplayTab
                    }
                }
                Tab {
                    title: "Tool Box"
                    Layout.fillWidth: true
                    ToolsTab {
                        id: myToolsTab
                    }
                }
                Tab {
                    title: "Contours"
                    Layout.fillWidth: true
                    ContoursTab {
                        id: myContoursTab
                    }
                }
                Tab {
                    title: "Repositioning"
                    Layout.fillWidth: true
                    ReposTab {
                        id: myReposTab
                    }
                }
//                Tab {
//                    title: "Personalization"
//                    Layout.fillWidth: true
//                    PersonalizeTab {
//                        id: myPersonalizeTab
//                    }
//                }
            }
        }
        Rectangle {
            Iitd {
                id: myIitd
            }
        }
    }
}
