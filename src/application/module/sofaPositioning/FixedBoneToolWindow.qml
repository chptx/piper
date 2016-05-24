import QtQuick 2.0
import QtQml 2.2
import QtQuick.Controls 1.2
import QtQuick.Layouts 1.0

import SofaBasics 1.0
import SofaScene 1.0

import Piper 1.0

ModuleToolWindow {
    id: root
    title: "Fixed bones"

    function init() {
        fixedBonesTableView.fixedBonesArray = sofaScene.sofaPythonInteractor.call("fixedBonesInteractor", "getBoneIds");
        fixedBonesListModel.clear();
        for (var i=0; i<fixedBonesTableView.fixedBonesArray.length; i++) {
            fixedBonesListModel.append({"id":fixedBonesTableView.fixedBonesArray[i]});
        }
        fixedBonesTableView.resizeColumnsToContents();
    }

    function setBoneFixed(boneName) {
        var index = fixedBonesTableView.fixedBonesArray.indexOf(boneName)
        if (index===-1) {
            context.logWarning("Fixed bone target ignored: "+boneName);
            return false;
        }
        fixedBonesTableView.selection.select(index);
        return true;
    }

    Component.onCompleted: setCurrentWindowSizeMinimum()

    ColumnLayout {
        width: parent.width
        height: parent.height
        RowLayout {
            Layout.fillWidth: true
            Button {
                text: "All"
                tooltip: "Select all bones"
                onClicked: {
                    fixedBonesTableView.selection.selectAll();
                }
            }
            Button {
                text: "None"
                tooltip: "Deselect all bones"
                onClicked: {
                    fixedBonesTableView.selection.clear();
                }
            }
        }
        TableView {
            id: fixedBonesTableView
            Layout.fillWidth: true
            Layout.fillHeight: true
            Layout.minimumHeight: 200
            selectionMode: SelectionMode.MultiSelection
            headerVisible: false
            model: ListModel {
                id: fixedBonesListModel
            }
            property var fixedBonesArray: [] // used to retrieve the index of a bone in the fixedBonesListModel
            TableViewColumn {
                title: "Bone"
                role: "id"
                width: fixedBonesTableView.viewport.width
                resizable: false
            }
            Connections {
                target: fixedBonesTableView.selection
                onSelectionChanged: {
                    for (var i=0; i<fixedBonesListModel.count; i++) {
//                                        console.log(i+" "+fixedBonesListModel.get(i)["id"]+" "+fixedBonesTableView.selection.contains(i))
                        sofaScene.sofaPythonInteractor.call("fixedBonesInteractor", "setBoneFixed", fixedBonesListModel.get(i)["id"], fixedBonesTableView.selection.contains(i));
                    }
                }
            }
        }
    }
}
