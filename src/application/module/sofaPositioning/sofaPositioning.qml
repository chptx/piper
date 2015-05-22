import QtQuick 2.0
import QtQuick.Layouts 1.0
import Qt.labs.settings 1.0
import QtQuick.Controls 1.2

import SofaBasics 1.0
import SofaTools 1.0
import SofaWidgets 1.0
import Scene 1.0

Item {

    Component.onCompleted: {
        var sceneFile = "file:scenePreparePositioning.py"
        if (Qt.resolvedUrl(sofaScene.source) === sceneFile)
            sofaScene.reload()
        else
            sofaScene.source = sceneFile;
        visible = true;
    }

    Connections {
        target: sofaScene
        onStatusChanged: {
            if (Qt.resolvedUrl(sofaScene.source) === "file:scenePreparePositioning.py" && sofaScene.status === Scene.Ready) {
                sofaScene.sendGUIEvent("","ImageExport","");
                sofaScene.source = "file:scenePositioning.py";
            }
            if (Qt.resolvedUrl(sofaScene.source) === "file:scenePositioning.py" && sofaScene.status === Scene.Ready) {
                var boneIds = sofaScene.pythonInteractor.call("QmlInteractor", "getBoneIds");
                fixedBonesListModel.clear();
                for (var i=0; i<boneIds.length; i++) {
                    fixedBonesListModel.append({"id":boneIds[i]});
                }
            }
        }
    }

    SplitView {
        anchors.fill: parent
        orientation: Qt.Horizontal

        DynamicSplitView {
            id: dynamicSplitView
            Layout.minimumWidth: 400
            Layout.fillWidth: true
            Layout.fillHeight: true
            uiId: 2000
            sourceComponent: Component {
                DynamicContent {
                    defaultContentName: "Viewer"
                    sourceDir: "qrc:/SofaWidgets"
                    properties: {"scene": sofaScene}
                }
            }
        }

        Rectangle {
            clip: true
            color: "lightgrey"
            Layout.minimumWidth: 150
            Layout.fillHeight: true
            ColumnLayout {
                GroupBox {
                    title: "Fixed bones"
                    TableView {
                        id: fixedBonesTableView
                        Layout.fillWidth: true
                        Layout.minimumHeight: 100
                        selectionMode: SelectionMode.MultiSelection
                        headerVisible: false
                        model: ListModel {
                            id: fixedBonesListModel
                        }

                        TableViewColumn {
                            title: "Bone"
                            role: "id"
                            width: fixedBonesTableView.viewport.width / 2
                            resizable: false
                        }

                        Connections {
                            target: fixedBonesTableView.selection
                            onSelectionChanged: {
                                for (var i=0; i<fixedBonesListModel.count; i++) {
                                    console.log(i+" "+fixedBonesListModel.get(i)["id"]+" "+fixedBonesTableView.selection.contains(i))
                                    sofaScene.pythonInteractor.call("FixedBoneQmlInteractor", "setBoneFixed", fixedBonesListModel.get(i)["id"], fixedBonesTableView.selection.contains(i));
                                }

                            }

                        }
                    }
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
