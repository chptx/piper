import QtQuick 2.0
import QtQuick.Layouts 1.0
import Qt.labs.settings 1.0
import QtQuick.Controls 1.4
import QtQuick.Dialogs 1.1

import Piper 1.0

ModuleToolWindow
{
    title: "Frame Editor"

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
        anchors.top: frameEditorHeading.bottom
        width: parent.width
        ColumnLayout
        {
            width: parent.width
            GroupBox
            {
                title:"Create a Frame"
                ColumnLayout
                {
                    width: parent.width
                    Layout.fillHeight: true

                    RowLayout
                    {
                        width: parent.width
                        Button
                        {
                            text: "Select 3 Nodes"
                            tooltip: "Select 3 Nodes"
                            checkable: true
                            exclusiveGroup: group
                            onClicked:
                            {
                                if (checked)
                                {
                                    myMetaEditor.SetPickingType(0);
                                    framesMake.enabled = true
                                }
                                else
                                    myMetaEditor.SetPickingType(-1);
                            }
                        }
                    }
                    RowLayout
                    {
                        width: parent.width
                        Button
                        {
                            id: framesMake
                            enabled: false
                            text: "Create a Frame"
                            tooltip: "Create a Frame"
                            checkable: true
                            exclusiveGroup: group
                            //iconSource: "qrc:///module/iitd/icon/frame_make.png"
                            onClicked:
                            {
                                //myMetaEditor.makeFrames(framesNumb.value);
                                myMetaEditor.makeFrame();
                            }
                        }
                    }
                }
            }
        }
        ColumnLayout
        {
            width:parent.width
            GroupBox
            {
                title: "Instructions"
                ColumnLayout
                {
                    width:parent.width
                    Label
                    {
                        width:parent.width
                        text:"1) Select 3 points to create a Frame"
                    }
                    Label
                    {
                        width:parent.width
                        text:"2) Click on Create frame"
                    }
                }
            }
        }
    }
}
