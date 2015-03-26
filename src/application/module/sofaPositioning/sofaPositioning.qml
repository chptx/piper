import QtQuick 2.0
import QtQuick.Layouts 1.0
import Qt.labs.settings 1.0

import SofaBasics 1.0
import SofaTools 1.0
import SofaWidgets 1.0
import Scene 1.0

Item {

    id:testSofa

    layer.enabled: true

    Component.onCompleted: {
//        var sceneFile = "file:scenePreparePositioning.py"
//        if (Qt.resolvedUrl(sofaScene.source) === sceneFile)
//            sofaScene.reload()
//        else
//            sofaScene.source = sceneFile;
        sofaScene.reload()
        visible = true;
    }

    Connections {
        target: sofaScene
        onStatusChanged: {
            console.log("onStatusChanged")
            if (Qt.resolvedUrl(sofaScene.source) === "file:scenePreparePositioning.py" && sofaScene.status === Scene.Ready)
                sofaScene.sendGUIEvent("","ImageExport","");
        }
    }

    DynamicSplitView {
        id: dynamicSplitView
        anchors.fill: parent
        uiId: 2000
        sourceComponent: Component {
            DynamicContent {
                defaultContentName: "Viewer"
                sourceDir: "qrc:/SofaWidgets"
                properties: {"scene": sofaScene}
            }
        }
    }

//    RowLayout {
//        anchors.fill: parent
//        spacing: 0

//        Viewer {
//            Layout.fillWidth: true
//            Layout.fillHeight: true
//            scene: sofaScene
//        }

//        ToolPanel {
//            Layout.preferredWidth: 300
//            Layout.fillHeight: true
//            scene: sofaScene
//        }

//    }

}
