import QtQuick 2.0
import QtQuick.Layouts 1.0
import Qt.labs.settings 1.0
import QtQuick.Controls 1.4
import QtQuick.Dialogs 1.1

import Piper 1.0

ModuleToolWindow
{
    title: "Landmark Editor"

    minimumHeight : 200
    minimumWidth : 250
    //Component.onCompleted: setCurrentWindowSizeFixed()
    property int nb: 0;

    ExclusiveGroup
    {
        id: group
    }

    ColumnLayout
    {
        width: parent.width
        anchors.top: landmarkEditorHeading.bottom
        Layout.fillHeight: true
        RowLayout
        {
            width: parent.width
            Button
            {
                text: "Select Nodes"
                tooltip: "Select Nodes"
                checkable: true
                exclusiveGroup: group
                onClicked:
                {
                    if (checked)
                    {
                        myMetaEditor.SetPickingType(6); // 6 == create points
                        contextMetaManager.setDisplayModeActive(8, true); // turn on points display
                    }
                    else
                    {
                        myMetaEditor.SetPickingType(-1);
                        contextMetaManager.setDisplayModeActive(8, false); // turn off points display
                    }
                }
            }
        }
        RowLayout
        {
            Label
            {
                text: "Name"
            }
            TextField
            {
                id:addPointSetName;
                placeholderText: qsTr("Name")
            }
            Button
            {
                id: addPointSet
                text: "Add"
                tooltip: "Add"
                onClicked:
                {
                    myMetaEditor.addElementSet_LegacyForLandmarkEditor(addPointSetName.text);
                    pointSetView.getList();
                }
            }
        }
        RowLayout
        {
            ListModel
            {
                id:pointSetList
            }

            TableView
            {
                id: pointSetView
                Layout.minimumHeight: 100
                Layout.fillHeight: true
                Layout.fillWidth: true
                clip: true
                focus: false
                headerVisible:true
                selectionMode:SelectionMode.MultiSelection
                model: pointSetList
                property variant vals;

                function getList()
                {
                    pointSetList.clear();
                    vals = myMetaEditor.getElementSetList();
                    for(var i =0; i<vals.length; i++)
                    {
                        pointSetList.append({landmark: vals[i]});
                    }
                }

                function processClickedItem(index)
                {
                    myMetaEditor.elementSetDisplay(index)
                }

                TableViewColumn
                {
                    role: "landmark"
                    title: "Landmarks"
                }
                onClicked:processClickedItem(row)
                Component.onCompleted:
                {
                    getList()
                }
            }
        }
    }
}
