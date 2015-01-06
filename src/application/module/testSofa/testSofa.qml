import QtQuick 2.0
import QtQuick.Layouts 1.0
import Qt.labs.settings 1.0

import SofaBasics 1.0
import SofaTools 1.0
import SofaWidgets 1.0

Item {

    id:window

    property string statusMessage

    // sofa scene
    property alias scene: scene
    Scene {
        id: scene
    }

    //////////////////////////////////////////////////
    // ui settings
    property alias globalUiSettings: globalUiSettings
    Settings {
        id: globalUiSettings
        category: "ui"

        property string uiIds: ";"

        function generateUiId() {
            var uiId = 1;
            var uiIdList = uiIds.split(";");

            var previousId = 0;
            for(var i = 0; i < uiIdList.length; ++i) {
                if(0 === uiIdList[i].length)
                    continue;

                uiId = Number(uiIdList[i]);

                if(previousId + 1 !== uiId) {
                    uiId = previousId + 1;
                    break;
                }

                previousId = uiId;
                ++uiId;
            }

            return uiId;
        }

        function addUiId(uiId) {
            if(0 === uiId)
                return;

            if(-1 === uiIds.search(";" + uiId.toString() + ";")) {
                uiIds += uiId.toString() + ";";
                update();
            }
        }

        function removeUiId(uiId) {
            if(0 === uiId)
                return;

            uiIds = uiIds.replace(";" + uiId.toString() + ";", ";");

            application.clearSettingGroup("ui_" + uiId.toString());
        }

        function replaceUiId(previousUiId, uiId) {
            if(0 === uiId)
                return;

            uiIds = uiIds.replace(";" + uiId.toString() + ";", ";");

            if(-1 === uiIds.search(";" + uiId.toString() + ";")) {
                uiIds += uiId.toString() + ";";
                update();
            }
        }

        function update() {
            var uiIdList = uiIds.split(";");
            uiIdList.sort(function(a, b) {return Number(a) - Number(b);});

            uiIds = ";";
            for(var i = 0; i < uiIdList.length; ++i)
                if(0 !== uiIdList[i].length)
                    uiIds += uiIdList[i] + ";";
        }
    }

    // recent opened scene settings
    property alias recentSettings: recentSettings
    Settings {
        id: recentSettings
        category: "recent"

        Component.onCompleted: {
            scenesChanged();
        }

        property string scenes

        function add(sceneSource) {
            sceneSource += ";";
            scenes = scenes.replace(sceneSource, "");
            scenes = sceneSource + scenes;
        }

        function clear() {
            scenes = "";
        }
    }

    Component.onCompleted: {
        visible = true;
    }

    RowLayout {
        anchors.fill: parent
        spacing: 0

        Viewer {
            Layout.fillWidth: true
            Layout.fillHeight: true
        }

        ToolPanel {
            Layout.preferredWidth: 300
            Layout.fillHeight: true
        }

//        Component {
//            id: dynamicContentComponent

//            DynamicContent {
//                id: dynamicContent
//                defaultContentName: "Viewer"
//                sourceDir: "qrc:/SofaWidgets"
//            }
//        }

//        DynamicSplitView {
//            id: dynamicSplitView
//            uiId: 1
//            sourceComponent: dynamicContentComponent
//            Layout.fillWidth: true
//            Layout.fillHeight: true
//        }
    }

}
