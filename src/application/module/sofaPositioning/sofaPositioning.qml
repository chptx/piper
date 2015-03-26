import QtQuick 2.0
import QtQuick.Layouts 1.0
import Qt.labs.settings 1.0

import SofaBasics 1.0
import SofaTools 1.0
import SofaWidgets 1.0

Item {

    id:testSofa

    layer.enabled: true

    // sofa scene
    Scene {
        id: sofaScene
    }

    Component.onCompleted: {
        sofaScene.source = "file:///local/piper/model/LBMC_3YO/sofa/joint_controller.py";
        visible = true;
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
