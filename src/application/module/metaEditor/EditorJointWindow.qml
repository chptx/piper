import QtQuick 2.0
import QtQuick.Layouts 1.0
import Qt.labs.settings 1.0
import QtQuick.Controls 1.4
import QtQuick.Dialogs 1.1

import Piper 1.0

ModuleToolWindow
{
    title: "Joint Editor"

    id:jointEditor;

    minimumHeight : 200
    minimumWidth : 250
    //Component.onCompleted: setCurrentWindowSizeFixed()
    property int nb: 0;
    property variant entities;
    property variant frames;

    GroupBox{
        title: "Create A New Joint"
        ListModel{
            id: typeList
            ListElement { text: "SOFT";}
            ListElement { text: "HARD";}
        }

        ListModel
        {
            id:entityList
        }
        ListModel
        {
            id:frameList
        }
        ListModel
        {
            id:entity2List
        }
        ListModel
        {
            id:frame2List
        }
        ColumnLayout{
            TextField
            {
                id:jointName;
                placeholderText: qsTr("Joint Name")
            }
            GridLayout{
                Label
                {
                    Layout.alignment : Qt.AlignVCenter
                    horizontalAlignment: Text.AlignHCenter
                    verticalAlignment: Text.AlignVCenter
                    text: "Constrained DOF Type"
                    Layout.row: 0
                    Layout.column: 0
                }
                Label
                {
                    Layout.alignment : Qt.AlignVCenter
                    horizontalAlignment: Text.AlignHCenter
                    verticalAlignment: Text.AlignVCenter
                    text: "Entity 1"
                    Layout.row: 1
                    Layout.column: 0
                }
                Label
                {
                    Layout.alignment : Qt.AlignVCenter
                    horizontalAlignment: Text.AlignHCenter
                    verticalAlignment: Text.AlignVCenter
                    text: "Entity 1 Frame"
                    Layout.row: 2
                    Layout.column: 0
                }
                Label
                {
                    Layout.alignment : Qt.AlignVCenter
                    horizontalAlignment: Text.AlignHCenter
                    verticalAlignment: Text.AlignVCenter
                    text: "Entity 2"
                    Layout.row: 3
                    Layout.column: 0
                }
                Label
                {
                    Layout.alignment : Qt.AlignVCenter
                    horizontalAlignment: Text.AlignHCenter
                    verticalAlignment: Text.AlignVCenter
                    text: "Entity 2 Frame"
                    Layout.row: 4
                    Layout.column: 0
                }
                ComboBox {
                    id: typeCombo
                    currentIndex: 0
                    model: typeList
                    width: 200
                    Layout.row: 0
                    Layout.column: 1
                }
                ComboBox {
                    id: entity1Combo
                    currentIndex: 0
                    model: entityList
                    width: 200
                    Layout.row: 1
                    Layout.column: 1
                    Component.onCompleted:
                    {
                        jointEditor.getEntityList();
                    }
                    onCurrentIndexChanged: {
                        if(entity1Combo.currentIndex != 0 && entity1FrameCombo.currentIndex && entity2Combo.currentIndex && entity2FrameCombo.currentIndex){
                            addJointButton.enabled = true;
                        }
                    }
                }
                ComboBox {
                    id: entity1FrameCombo
                    currentIndex: 0
                    model: frame2List
                    width: 200
                    Layout.row: 2
                    Layout.column: 1
                    Component.onCompleted:
                    {
                        jointEditor.getFrameList();
                    }
                    onCurrentIndexChanged: {
                        if(entity1Combo.currentIndex != 0 && entity1FrameCombo.currentIndex && entity2Combo.currentIndex && entity2FrameCombo.currentIndex){
                            addJointButton.enabled = true;
                        }
                    }
                }
                ComboBox {
                    id: entity2Combo
                    currentIndex: 0
                    model: entity2List
                    width: 200
                    Layout.row: 3
                    Layout.column: 1
                    Component.onCompleted:
                    {
                        jointEditor.getEntity2List();
                    }
                    onCurrentIndexChanged: {
                        if(entity1Combo.currentIndex != 0 && entity1FrameCombo.currentIndex && entity2Combo.currentIndex && entity2FrameCombo.currentIndex){
                            addJointButton.enabled = true;
                        }
                    }
                }
                ComboBox {
                    id: entity2FrameCombo
                    currentIndex: 0
                    model: frame2List
                    width: 200
                    Layout.row: 4
                    Layout.column: 1
                    Component.onCompleted:
                    {
                        jointEditor.getFrame2List();
                    }
                    onCurrentIndexChanged: {
                        if(entity1Combo.currentIndex != 0 && entity1FrameCombo.currentIndex && entity2Combo.currentIndex && entity2FrameCombo.currentIndex){
                            addJointButton.enabled = true;
                        }
                    }
                }
            }

            RowLayout{

                Button
                {
                    id: addJointButton
                    text: "Add"
                    tooltip: "Add"
                    enabled: false
                    onClicked:
                    {
                        if(jointName.text != ""){
                            myMetaEditor.addJoint(jointName.text, entityList.get(typeCombo.currentIndex).text, entityList.get(entity1Combo.currentIndex).text, frameList.get(entity1FrameCombo.currentIndex).text, entity2List.get(entity2Combo.currentIndex).text, frame2List.get(entity2FrameCombo.currentIndex).text)
                            newJointList.append({role: jointName.text})
                        }
                    }
                }

                Button{
                    id: remove
                    visible: false
                    text: "Remove"
                    tooltip: "Remove Joint"
                    onClicked:{

                        for(var i=0; i<newJointList.count; i++){
                            if(newJointList.get(i).role == newJointView.currentRow.role){
                                 newJointList.remove(i)

                                  //myMetaEditor.removeJoint(newJointView.currentRow.role);
                            }
                        }
                    }
                }

            }


            RowLayout
            {
                Layout.row: 6
                Layout.column : 0
                ListModel
                {
                    id: newJointList
                }

                TableView
                {
                    id: newJointView
                    Layout.minimumHeight: 100
                    Layout.fillHeight: true
                    Layout.fillWidth: true
                    clip: true
                    focus: false
                    headerVisible:true
                    selectionMode:SelectionMode.MultiSelection
                    model: newJointList

                    TableViewColumn
                    {
                        role: "role"
                        title: "New Joints"
                    }
                    function processClickedItem(index)
                    {
                        if(newJointView.selection.contains(index))
                        {
                            contextMetaManager.jointDisplay(1, newJointList.get(index).role);
                        }
                        else
                        {
                            contextMetaManager.jointDisplay(0, newJointList.get(index).role);
                        }
                    }
                    onClicked:processClickedItem(row)
                }
            }
        }
    }

    function getEntityList()
    {
        entityList.clear();
        nb = 0;
        entities = contextMetaManager.getEntityList();
        for(var i =0; i<entities.length; i++)
        {
            if(i==0){
                entityList.append({text: ""});
            }
            entityList.append({text: entities[i]});
            nb++;
        }
    }
    function getFrameList()
    {
        frameList.clear();
        nb = 0;
        frames = contextMetaManager.getFrameList();
        for(var i =0; i<frames.length; i++)
        {
            if(i==0){
                frameList.append({text: ""});
            }
            frameList.append({text: String(frames[i])});
            nb++;
        }
    }
    function getEntity2List()
    {
        entity2List.clear();
        nb = 0;
        entities = contextMetaManager.getEntityList();
        for(var i =0; i<entities.length; i++)
        {
            if(i==0){
                entity2List.append({text: ""});
            }
            entity2List.append({text: entities[i]});
            nb++;
        }
    }
    function getFrame2List()
    {
        frame2List.clear();
        nb = 0;
        frames = contextMetaManager.getFrameList();
        for(var i =0; i<frames.length; i++)
        {
            if(i==0){
                frame2List.append({text: ""});
            }
            frame2List.append({text: String(frames[i])});
            nb++;
        }
    }
}
