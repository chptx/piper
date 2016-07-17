import QtQuick 2.0
import QtQuick.Layouts 1.0
import Qt.labs.settings 1.0
import QtQuick.Controls 1.2
import QtQuick.Dialogs 1.1

import Piper 1.0
import piper.MetaEditor 1.0

ModuleToolWindow
{
    id: displayConfigWindow
    property Item renderWindow : parent.renderWindow
    title: "Display Configurations"
    minimumHeight : 250
    minimumWidth : 250
    //Component.onCompleted: setCurrentWindowSizeFixed()
    property int nb: 0;
    ColumnLayout
    {
            id:grid
            property int recHeightRow1: 250
            property int recWidthRow1: 275
            property int recHeightRow2: 165
            property int recWidthRow2: 275
            anchors.leftMargin: 7
            anchors.topMargin: 7
            width: parent.width
            anchors.top: contourEditorHeading.bottom
            Layout.fillHeight: true
            RowLayout
            {
                width: parent.width

                                // Entity display configurations
                                Rectangle
                                {
                                    height:grid.recHeightRow1; width:grid.recWidthRow1
                                    color:"transparent"
                                    GroupBox
                                        {
                                            height:parent.height; width:parent.width
                                            title:"Entity"
                                            ColumnLayout
                                            {
                                                Label{ text:"Entity select"}
                                                ListModel
                                                {
                                                    id:listModel
                                                }
                                                TableView
                                                {
                                                    id: entityTableView
                                                    Layout.minimumHeight: 100
                                                    Layout.fillHeight: true
                                                    Layout.fillWidth: true
                                                    clip: true
                                                    focus: false
                                                    headerVisible:true
                                                    selectionMode:SelectionMode.MultiSelection
                                                    model: listModel
                                                    property variant vals;
                                                    function getList()
                                                    {
                                                        vals = contextMetaManager.getEntityList();
                                                        for(var i =0; i<vals.length; i++)
                                                        {
                                                            listModel.append({role: vals[i]});
                                                            nb++;
                                                        }
                                                    }
                                                    TableViewColumn
                                                    {
                                                        role: "role"
                                                        title: "Entities"
                                                    }

                                                    Component.onCompleted:
                                                    {
                                                        getList();
                                                    }
                                                    Connections{
                                                        target: context
                                                        onModelChanged : {
                                                            entityTableView.getList();
                                                        }
                                                    }
                                                }
                                                RowLayout{
                                                    ColorPicker{
                                                        id: colorEntity
                                                        titleBarValue: "Select entity color"
                                                        onColorSelectedChanged: {
                                                            for(var i=0;i<nb;i++)
                                                            {
                                                                if(entityTableView.selection.contains(i))
                                                                {
                                                                    contextMetaManager.changeColor(colorEntity.colorSelected, listModel.get(i).role, alphaEntity.value)
                                                                }
                                                            }
                                                        }
                                                    }
                                                    Label
                                                    {
                                                        text:" Alpha: "
                                                    }
                                                    SpinBox
                                                    {
                                                        id: alphaEntity;
                                                        decimals: 2
                                                        minimumValue: 0
                                                        maximumValue: 1
                                                        stepSize: 0.1
                                                        value: 0.80
                                                        enabled: true
                                                        onValueChanged:{
                                                            for(var i=0;i<nb;i++)
                                                            {
                                                                if(entityTableView.selection.contains(i))
                                                                {
                                                                    contextMetaManager.changeColor(colorEntity.colorSelected, listModel.get(i).role, alphaEntity.value)
                                                                }
                                                            }
                                                        }
                                                    }
                                                }
                                            }
                                    }
                                }

                                // Countour display configurations
                                Rectangle
                                {
                                    color:"transparent"
                                    height:grid.recHeightRow1; width:grid.recWidthRow1
                                    GroupBox
                                    {
                                        title:"Contours"
                                        height:parent.height; width:parent.width
                                        ColumnLayout
                                        {
                                           RowLayout{
                                                Label{ text:"Expansion%"}
                                                SpinBox
                                                {
                                                    id: sb6;
                                                    decimals: 2
                                                    minimumValue: 0
                                                    stepSize: 1
                                                    value: 1
                                                    enabled: true
                                                }
                                           }
                                           RowLayout{
                                                Label{ text:"Line thickness"}
                                                SpinBox
                                                {
                                                    id: sb7;
                                                    decimals: 2
                                                    minimumValue: 0
                                                    stepSize: 1
                                                    value: 1
                                                    enabled: true
                                                }

                                           }

                                           ColorPicker{
                                                    titleBarValue: "Select contour color"
                                                    onColorSelectedChanged: {

                                                    }
                                            }

                                        }
                                    }
                                 }



                                //Landmarks display configurations
                                Rectangle
                                {
                                    color:"transparent"
                                    height:grid.recHeightRow1; width:grid.recWidthRow1
                                    GroupBox
                                        {
                                            title:"Landmarks"
                                            height:parent.height; width:parent.width
                                            ColumnLayout
                                            {

                                                Label{ text:"Landmark select"}
                                                ListModel
                                                {
                                                    id:landmarkListModel
                                                }
                                                TableView
                                                {
                                                    id: landmarkTableView
                                                    Layout.minimumHeight: 100
                                                    Layout.fillHeight: true
                                                    Layout.fillWidth: true
                                                    clip: true
                                                    focus: false
                                                    headerVisible:true
                                                    selectionMode:SelectionMode.MultiSelection
                                                    model: landmarkListModel
                                                    property variant vals;
                                                    function getList()
                                                    {
                                                        vals = contextMetaManager.getLandmarkList();
                                                        for(var i =0; i<vals.length; i++)
                                                        {
                                                            landmarkListModel.append({role: vals[i]});
                                                            nb++;
                                                        }
                                                    }
                                                    TableViewColumn
                                                    {
                                                        role: "role"
                                                        title: "Landmarks"
                                                    }

                                                    Component.onCompleted:
                                                    {
                                                        getList();
                                                    }
                                                    Connections{
                                                        target: context
                                                        onModelChanged : {
                                                            landmarkTableView.getList();
                                                        }
                                                    }
                                                }

                                                RowLayout{

                                                    Label{ text:"Point Size : " }
                                                    SpinBox
                                                    {
                                                        id: sb1;
                                                        decimals: 2
                                                        minimumValue: 0
                                                        stepSize: 1
                                                        value: 1
                                                        enabled: true
                                                    }

                                                }

                                                RowLayout{
                                                    ColorPicker{
                                                        id: colorLandmark
                                                        titleBarValue: "Select entity color"
                                                        onColorSelectedChanged: {
                                                            for(var i=0;i<nb;i++)
                                                            {
                                                                if(entityTableView.selection.contains(i))
                                                                {
                                                                    contextMetaManager.changeColor(colorLandmark.colorSelected, listModel.get(i).role, alphaLandmark.value)
                                                                }
                                                            }
                                                        }
                                                    }
                                                    Label
                                                    {
                                                        text:" Alpha: "
                                                    }
                                                    SpinBox
                                                    {
                                                        id: alphaLandmark;
                                                        decimals: 2
                                                        minimumValue: 0
                                                        maximumValue: 1
                                                        stepSize: 0.1
                                                        value: 0.80
                                                        enabled: true
                                                        onValueChanged:{
                                                            for(var i=0;i<nb;i++)
                                                            {
                                                                if(entityTableView.selection.contains(i))
                                                                {
                                                                    contextMetaManager.changeColor(colorLandmark.colorSelected, listModel.get(i).role, alphaLandmark.value)
                                                                }
                                                            }
                                                        }
                                                    }
                                                }
                                            }
                                        }
                                }








        }
        // Second Row

        RowLayout
        {
                                        Rectangle
                                        {
                                            color:"transparent"
                                            height:grid.recHeightRow2; width:grid.recWidthRow2
                                            GroupBox
                                            {
                                                title:"Frames"
                                                 height:parent.height; width:parent.width
                                                ColumnLayout
                                                {

                                                    RowLayout{

                                                        ColumnLayout
                                                        {

                                                            Label{ text:"Frame Select"}
                                                            ComboBox
                                                            {
                                                                currentIndex: 0
                                                                model: ListModel
                                                                {
                                                                   // id: lstems
                                                                    ListElement {text: "Right Foot";bodyRegion: "1";}
                                                                    ListElement {text: "Left Foot";bodyRegion: "2";}
                                                                    ListElement {text: "Right Ankle to Calf";bodyRegion: "3";}
                                                                }
                                                                width: 200
                                                                //onCurrentIndexChanged: contextMetaManager.setBodyRegion(currentIndex+1)
                                                            }
                                                        }

                                                        ColumnLayout
                                                        {
                                                            Label{ text:"Frame line type"}
                                                            ComboBox
                                                            {
                                                                currentIndex: 0
                                                                model: ListModel
                                                                {
                                                                   // id: lstems
                                                                    ListElement {text: "Right Foot";bodyRegion: "1";}
                                                                    ListElement {text: "Left Foot";bodyRegion: "2";}
                                                                    ListElement {text: "Right Ankle to Calf";bodyRegion: "3";}
                                                                }
                                                                width: 200
                                                                //onCurrentIndexChanged: contextMetaManager.setBodyRegion(currentIndex+1)
                                                            }
                                                        }
                                                    }

                                                    ColumnLayout{
                                                            RowLayout{

                                                                Label{ text:"Axis Length"}
                                                                SpinBox
                                                                {
                                                                    id: sb3;
                                                                    decimals: 2
                                                                    minimumValue: 0
                                                                    stepSize: 1
                                                                    value: 1
                                                                    enabled: true
                                                                }

                                                                ColorPicker{
                                                                    text:"Change X axis color"
                                                                    titleBarValue: "Select color for X axis"
                                                                    onColorSelectedChanged: {

                                                                    }
                                                                }

                                                            }


                                                            RowLayout{

                                                               Label{ text:"Axis Width  "}
                                                                SpinBox
                                                                {
                                                                    id: sb4;
                                                                    decimals: 2
                                                                    minimumValue: 0
                                                                    stepSize: 1
                                                                    value: 1
                                                                    enabled: true
                                                                }

                                                                ColorPicker{
                                                                    text:"Change Y axis color"
                                                                    titleBarValue: "Select color for Y axis"
                                                                    onColorSelectedChanged: {

                                                                    }
                                                                }

                                                            }


                                                            RowLayout{

                                                                Label{ text:"Axis size    "}
                                                                SpinBox
                                                                {
                                                                    id: sb5;
                                                                    decimals: 2
                                                                    minimumValue: 0
                                                                    stepSize: 1
                                                                    value: 1
                                                                    enabled: true
                                                                }

                                                                ColorPicker{
                                                                    text:"Change Z axis color"
                                                                    titleBarValue: "Select color for Z axis"
                                                                    onColorSelectedChanged: {

                                                                    }
                                                                }

                                                            }

                                                      }




                                                }
                                            }
                                       }



                                        Rectangle
                                        {
                                             color:"transparent"
                                             height:grid.recHeightRow2; width:grid.recWidthRow2
                                             GroupBox
                                             {
                                                     title:"Generic Metadata"
                                                     height:parent.height; width:parent.width
                                                     ColumnLayout
                                                     {
                                                         ColumnLayout
                                                         {
                                                             Label{ text:"GMD select"}
                                                             ComboBox
                                                             {
                                                                 currentIndex: 0
                                                                 model: ListModel
                                                                 {
                                                                    // id: lstems
                                                                     ListElement {text: "Right Foot";bodyRegion: "1";}
                                                                     ListElement {text: "Left Foot";bodyRegion: "2";}
                                                                     ListElement {text: "Right Ankle to Calf";bodyRegion: "3";}
                                                                 }
                                                                 width: 200
                                                                 //onCurrentIndexChanged: contextMetaManager.setBodyRegion(currentIndex+1)
                                                             }

                                                             ColorPicker{
                                                                 onColorSelectedChanged: {

                                                                 }
                                                             }
                                                         }

                                                         ColumnLayout
                                                         {
                                                             RowLayout{

                                                                 Label{ text:"Point Size : " }
                                                                 SpinBox
                                                                 {
                                                                     id: sb2;
                                                                     decimals: 2
                                                                     minimumValue: 0
                                                                     stepSize: 1
                                                                     value: 1
                                                                     enabled: true
                                                                 }

                                                             }
                                                             ColorPicker{
                                                                 onColorSelectedChanged: {}
                                                             }
                                                         }
                                                     }
                                                }
                                         }

                                         Rectangle
                                         {
                                                color:"transparent"
                                                height:grid.recHeightRow2; width:grid.recWidthRow2

                                            GroupBox
                                                    {
                                                        title:"Save/Load Configurations "
                                                        height:parent.height; width:parent.width

                                                        ColumnLayout{
                                                            Button
                                                            {
                                                                id: save
                                                                text:" Save Configuratons "

                                                                onClicked:
                                                                {


                                                                }
                                                            }
                                                            Button
                                                            {
                                                                id: load
                                                                text:" Load Configuratons "

                                                                onClicked:
                                                                {


                                                                }
                                                            }

                                                        }
//                                                            Button
//                                                            {
//                                                                id:colorChange
//                                                                property Item item
//                                                                text: "Change Color"
//                                                                tooltip: "Change bakcground gradient colors "

//                                                                ColorDialog {

//                                                                    id: colorDialog1
//                                                                    title: "Change color 1"
//                                                                    onAccepted: {
//                                                                        item.gradcolor1 = colorDialog1.color
//                                                                    }
//                                                                    Component.onCompleted: visible = false
//                                                                }

//                                                                ColorDialog {

//                                                                    id: colorDialog2
//                                                                    title: "Change Color 2"
//                                                                    onAccepted: {
//                                                                        item.gradcolor2 = colorDialog2.color
//                                                                    }
//                                                                    Component.onCompleted: visible = false
//                                                                }
//                                                                onClicked:
//                                                                {
//                                                                    colorDialog1.open()
//                                                                    colorDialog2.open()
//                                                                }
//                                                            }
                                                      }
                                         }


              }

    }
}
