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
        sofaScene.asynchronous = true;
        if (Qt.resolvedUrl(sofaScene.source) === "file:sceneSmoothing.py")
            sofaScene.reload()
        else
            sofaScene.source = "file:sceneSmoothing.py";
        visible = true;
    }
    Component.onDestruction: {
        sofaScene.source = "file:empty.scn";
    }

    RowLayout {
        anchors.fill: parent
        spacing: 0
        DynamicSplitView {
            id: dynamicSplitView
            Layout.fillHeight: true
            Layout.fillWidth: true
            uiId: 3000
            sourceComponent: Component {
                DynamicContent {
                    defaultContentName: "Viewer"
                    sourceDir: "qrc:/SofaWidgets"
                    properties: {"scene": sofaScene, "culling": true, "defaultCameraOrthographic": true}
                }
            }
        }
        Rectangle {
            clip: true
            color: "lightgrey"
            Layout.minimumWidth: 200
            Layout.fillHeight: true
            ColumnLayout {
                id: controls
                anchors.left: parent.left
                anchors.right: parent.right
                anchors.top: parent.top
                anchors.margins: 5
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
                    text: "Update Model"
                    onClicked: {
                        sofaScene.sendGUIEvent("","piperExport","");
                        context.logDone("Model updated");
                    }
                }
            }
        }
    }
}
