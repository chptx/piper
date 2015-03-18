import QtQuick 2.0
import QtQuick.Controls 1.2
import QtQuick.Layouts 1.0
import Qt.labs.settings 1.0

import SofaBasics 1.0
import SofaTools 1.0
import SofaWidgets 1.0

Item {

    layer.enabled: true

    Component.onCompleted: {
        sofaScene.source = "file:sceneSmoothing.py";
        visible = true;
    }

    Rectangle {
        clip: true
        color: "lightgrey"
        x: controls.x
        y: controls.y
        width: controls.width
        height: controls.height
    }
    SplitView {
        anchors.fill: parent
        orientation: Qt.Horizontal
        DynamicSplitView {
            id: dynamicSplitView
            Layout.fillHeight: true
            Layout.fillWidth: true
            uiId: 1
            sourceComponent: Component {
                DynamicContent {
                    defaultContentName: "Viewer"
                    sourceDir: "qrc:/SofaWidgets"
                    properties: {"scene": sofaScene}
                }
            }
        }
        ColumnLayout {
            id: controls
            Layout.minimumWidth: 200
            Layout.fillHeight: true
            Layout.alignment: Qt.AlignTop
            RowLayout {
                Label {text: "nb iterations: "}
                SpinBox {
                    // TODO: init value from the scene sofaScene.dataValue("@/smoother/smoother.nb_iterations")
                    id: nbIterationValue
                    minimumValue: 0
                    stepSize: 1
                    value: 1
                    onEditingFinished: {
                        sofaScene.setDataValue("@/smoother/smoother.nb_iterations", value);
                        sofaScene.reinitComponent("@/smoother/smoother");
                    }
                }
            }
            Button {
                id: applyButton
                Layout.alignment: Qt.AlignRight
                text: "Apply"
                onClicked: {
                    sofaScene.sendGUIEvent("","PiperExport","");
                }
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
