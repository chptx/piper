import QtQuick 2.5
import QtQuick.Controls 1.4
import QtQuick.Layouts 1.2
import QtQuick.Dialogs 1.2
import QtQml.Models 2.2

import piper.AnthropometryModule 1.0
import Piper 1.0
import VtkQuick 1.0


ModuleLayout
{
    id: root
    anchors.fill: parent
    content: DefaultVtkViewer { }

    Connections
    {
        target: context
        onModelUpdated: contextVtkDisplay.Refresh();
    }


    toolbar:
        ColumnLayout
    {
    anchors.fill: parent
    anchors.margins : itemMargin

    AnthroPersoChild {
        id: anthroPersoChild
    }
    AnthroPerso {
        id: anthroPerso
    }

    AnthroPersoAdultDeformation {
        id: anthroPersoAdultDeformation
    }

    GroupBox
    {
        id: moduletools
        anchors.margins: itemMargin
        Layout.fillWidth: true
        title: qsTr("Module Tools")
        anchors.top: parent.top

        ExclusiveGroup
        {
            id: moduletoolsGroup
        }

        ColumnLayout
        {
            anchors.fill: parent
            Button
            {
                id: anthroPersoTool
                text:"\&Adult Scaling"
                checkable: true
                Layout.fillWidth: true
                exclusiveGroup: moduletoolsGroup
            }

            ModuleToolWindowButton
            {
                id: anthroPersoChildTool
                text:"\&Child Scaling"
                shortcutChar: "C"
                toolWindow: anthroPersoChild
                Layout.fillWidth: true
                checkable: true
                exclusiveGroup: moduletoolsGroup
            }
        }

    }

    GroupBox {
        id: adultTools
        anchors.margins: itemMargin
        Layout.fillWidth: true
        title: qsTr("Adult Tools")
        anchors.top: moduletools.bottom
        visible: anthroPersoTool.checked
        onVisibleChanged: {
            if (!visible) {
                anthroPerso.visible=false;
                anthroPersoAdultDeformation.visible=false;
            }
        }

        ExclusiveGroup
        {
            id: anthroPersoAdultGroup
        }
        ColumnLayout {
            anchors.fill: parent

            ModuleToolWindowButton
            {
                text:"\&Anthropometry"
                shortcutChar: "A"
                toolWindow: anthroPerso
                checkable: true
                exclusiveGroup: anthroPersoAdultGroup
            }
            ModuleToolWindowButton
            {
                text:"\&Deformation"
                shortcutChar: "D"
                toolWindow: anthroPersoAdultDeformation
                checkable: true
                exclusiveGroup: anthroPersoAdultGroup
            }
        }

    }
    Item
    {
        AnthropometryModule
        {
            id:myAnthropometryModule
        }
        Connections
        {
            target: context
            onVisDataLoaded: {
                myAnthropometryModule.init()
                contextVtkDisplay.Refresh();
            }
        }
        Component.onCompleted: {
            console.log("Component.onCompleted")
            myAnthropometryModule.init();
            anthroPerso._myAnthropometryModule = myAnthropometryModule
            anthroPersoAdultDeformation._myAnthropometryModule = myAnthropometryModule
        }
    }
}


}

