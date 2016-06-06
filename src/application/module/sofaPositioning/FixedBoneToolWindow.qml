import QtQuick 2.0
import QtQml 2.2
import QtQuick.Controls 1.2
import QtQuick.Layouts 1.0

import Piper 1.0
import AnatomyDB 1.0

ModuleToolWindow {
    id: root
    title: "Fixed bones"

    function init() {
        fixedBonesView.fixedBonesArray = sofaScene.sofaPythonInteractor.call("fixedBonesInteractor", "getBoneIds");
        fixedBonesListModel.clear();
        for (var i=0; i<fixedBonesView.fixedBonesArray.length; i++) {
            fixedBonesListModel.append({"id":fixedBonesView.fixedBonesArray[i]});
        }
        fixedBonesView.resizeColumnsToContents();
    }

    function setBoneFixed(boneName) {
        var index = fixedBonesView.fixedBonesArray.indexOf(boneName)
        if (index===-1) {
            context.logWarning("Fixed bone target ignored: "+boneName);
            return false;
        }
        fixedBonesView.selection.select(index);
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
                    fixedBonesView.selection.selectAll();
                }
            }
            Button {
                text: "None"
                tooltip: "Deselect all bones"
                onClicked: {
                    fixedBonesView.selection.clear();
                }
            }
        }
        SearchComponent {
            id: searchComponent
            Layout.fillWidth: true

            height: 30
            radius: 5
            color: "lightblue"

            refListModel: fixedBonesListModel
            roleToTest: "id"
            defaultText: qsTr("Search for an entity")
        }
        TableView {
            id:fixedBonesView
            Layout.fillWidth: true
            Layout.fillHeight: true
            Layout.minimumHeight: 200
            alternatingRowColors: true
            selectionMode: SelectionMode.MultiSelection
            headerVisible: false

            model: ListModel {
                id: fixedBonesListModel
            }

            property var fixedBonesArray: [] // used to retrieve the index of a bone in the fixedBonesListModel

            TableViewColumn {
                title: "Bone"
                role: "id"
                width: fixedBonesView.viewport.width
                resizable: false
            }

            rowDelegate: Rectangle {
                id: highlightMatch
                width: parent.width
                height: parent.height
                border.width: styleData.selected && searchComponent.matchIndex(styleData.row) ? 2 : 0
                border.color: styleData.selected && searchComponent.matchIndex(styleData.row) ? "yellow" : "transparent"
                color: styleData.selected ? "steelblue" : (searchComponent.matchIndex(styleData.row) ? "yellow" : "transparent")
            }

            Connections {
                target: fixedBonesView.selection
                onSelectionChanged: {
                    for (var i=0; i<fixedBonesListModel.count; i++) {
//                        console.log(i+" "+fixedBonesListModel.get(i)["id"]+" "+fixedBonesView.selection.contains(i))
                        sofaScene.sofaPythonInteractor.call("fixedBonesInteractor", "setBoneFixed", fixedBonesListModel.get(i)["id"], fixedBonesView.selection.contains(i));
                    }
                }
            }
        }
    }
}
