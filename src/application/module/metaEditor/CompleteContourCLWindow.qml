import QtQuick 2.0
import QtQuick.Layouts 1.0
import Qt.labs.settings 1.0
import QtQuick.Controls 1.2
import QtQuick.Dialogs 1.1

import Piper 1.0

ModuleToolWindow
{
    title: "Target Display Options"

    minimumHeight : 250
    minimumWidth : 750
    //Component.onCompleted: setCurrentWindowSizeFixed()

    MessageDialog{
        id:messageDialog
        visible: false
    }

    ColumnLayout
    {
        Layout.fillWidth: true
        Layout.alignment: Qt.AlignTop
        anchors.centerIn : parent
        anchors.fill : parent

        ListModel
        {
            id:listModel
        }

        FileDialog {
            id: openContourCLXMLDialog
            title: qsTr("Open ContourCL xml File...")
            nameFilters: ["Contour files (*.xml)"]
            onAccepted: {
//                console.log(openContourCLXMLDialog.fileUrl.toString());
//                if(myContourDeformation.ui_validateContourCLXml(openContourCLXMLDialog.fileUrl)){
//                       myContourDeformation.ui_loadContourCLXml(openContourCLXMLDialog.fileUrl)
//                       messageDialog.text = "ContourCL File Loaded."
//                       tableView.getList()
//                }else{
//                       messageDialog.text = "Invalid contourCL xml file!"
//                }
//                messageDialog.visible = true
            }
        }
        TableView
        {
            id: tableView
            Layout.minimumHeight: 100
            Layout.fillHeight: true
            Layout.fillWidth: true
            clip: true
            focus: false
            headerVisible:true
            selectionMode:SelectionMode.SingleSelection
            model: listModel


            function getList()
            {
                listModel.clear();
                var vals = contextMetaManager.ui_getUndefinedContourCLElements()
                for(var elem in vals)
                {
                        listModel.append({element: elem, type:vals[elem][0] , description:vals[elem][2], parent: vals[elem][1]});
                }
            }
            TableViewColumn
            {
                role: "element"
                title: "ContourCL element"
                width:200
            }
            TableViewColumn
            {
                role: "type"
                title: "Type"
                width:100
            }
            TableViewColumn
            {
                role: "description"
                title: "Description"
                width:300
            }
            TableViewColumn
            {
                role: "parent"
                title: "Body region/Joint"
                width:300
            }
            TableViewColumn
            {
                visible: false
                role: "apply"
                title: "CREATE"
                width:50
                delegate: Button
                {
                    text:"Create"
                    //checkable: true
                    onClicked:
                    {
                        console.log("Selected element = "+(tableView.row.element))//+" Selected type = "+(this.tableView.row).type)
                    }
                }
            }
            Connections
            {
                target: tableView.selection
                onSelectionChanged :
                {
//                    var listNames = [];
//                    var listVisible = [];
//                    var listType = [];
//                    for (var i = 0; i < tableView.model.count; i++)
//                    {
//                        listNames.push(tableView.model.get(i).target);
//                        listType.push(tableView.model.get(i).type);
//                        listVisible.push(tableView.selection.contains(i));
//                    }
//                    contextMetaManager.targetDisplayList(listNames, listVisible, listType);
                }
            }

            Component.onCompleted:
            {
                getList();

            }
            Connections
            {
                target: context
                onVisDataLoaded:
                {
                    tableView.getList();
                }
            }
        }
        GroupBox{
            ColumnLayout{
                Button{
                    property ModuleToolWindow toolWindow
                    text:"Create element"
                    onClicked:
                    {
                        var type = listModel.get(tableView.currentRow).type
                        type = type.split(" ")
                        type = type[type.length-1]
                        if(type=="landmark")
                            toolWindow = editorLandmarkWindow
                        else if(type=="Metadata")
                            toolWindow = editorGenericMetadataWindow
                        toolWindow.create = listModel.get(tableView.currentRow).element
                        toolWindow.show()
                        //console.log("Selected element = "+listModel.get(tableView.currentRow).element)//+" Selected type = "+(this.tableView.row).type)
                    }
                }
            }
        }

    }
    EditorEntityWindow
    {
        id: editorEntityWindow
    }
    EditorLandmarkWindow
    {
        id: editorLandmarkWindow
    }
    EditorGenericMetadataWindow
    {
        id: editorGenericMetadataWindow
    }


}
