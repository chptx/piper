import QtQuick 2.0
import QtQuick.Layouts 1.0
import Qt.labs.settings 1.0
import QtQuick.Controls 1.4
import QtQuick.Dialogs 1.1
import QtQml.Models 2.2

import Piper 1.0

ModuleToolWindow 
{
    title: "Entity Display Options"
    property bool isInited: false

    ColumnLayout
    {
        anchors.fill: parent
        EntityTreeBrowser
        {
            anchors.fill: parent
            id: entityBrowser
            visualizeSelected : true
        } 
        RowLayout {
            CheckBox 
            {
                id: checkVisEnt
                text: qsTr("Visualize entities -    ")
                checked: contextVtkDisplay.IsDisplayModeActive(2)
                onClicked: 
                {
                    if (checked == true)
                    {
                        contextMetaManager.setEntitiesOpacity(entityOpacity.value);
                        entityOpacity.enabled = true
                        contextMetaManager.setDisplayModeActive(2, true); // turn on entities
                    }
                    else
                    {
                        entityOpacity.enabled = false
                        contextMetaManager.setDisplayModeActive(2, false); // turn off entities
                    }
                }
            }
            Label{text:"opacity:"}
            SpinBox {
                id: entityOpacity
                enabled : contextVtkDisplay.IsDisplayModeActive(2)
                decimals: 2
                minimumValue: 0.00
                maximumValue: 1.00
                stepSize: 0.10
                value: 1.00
                onValueChanged: {
                    contextMetaManager.setEntitiesOpacity(entityOpacity.value);
                }
            }
        }
        RowLayout {
            CheckBox 
            {
                id: checkVisFullModel
                text: qsTr("Visualize full Model - ")
                checked: contextVtkDisplay.IsDisplayModeActive(1)
                onClicked: 
                {
                    if (checked == true)
                    {
                        contextMetaManager.setFullModelOpacity(fullModelOpacity.value);
                        fullModelOpacity.enabled = true
                        contextMetaManager.setDisplayModeActive(1, true); // turn on full mesh
                    }
                    else
                    {
                        fullModelOpacity.enabled = false
                        contextMetaManager.setDisplayModeActive(1, false); // turn off full mesh
                    }
                }
            }
            Label{text:"opacity:"}
            SpinBox {
                id: fullModelOpacity
                enabled : contextVtkDisplay.IsDisplayModeActive(1)
                decimals: 2
                minimumValue: 0.00
                maximumValue: 1.00
                stepSize: 0.10
                value: 1.00
                onValueChanged: {
                    contextMetaManager.setFullModelOpacity(fullModelOpacity.value);
                }
            }
        }   
        Connections
        {
            target: contextVtkDisplay
            onDisplayModeChanged:
            {
                fullModelOpacity.enabled = contextVtkDisplay.IsDisplayModeActive(1);
                checkVisFullModel.checked = contextVtkDisplay.IsDisplayModeActive(1);
                entityOpacity.enabled = contextVtkDisplay.IsDisplayModeActive(2);
                checkVisEnt.checked = contextVtkDisplay.IsDisplayModeActive(2);
            }
        }
    }

    Component.onCompleted: {
        adjustWindowSizeToContent();
        height=500;
        setCurrentWindowSizeMinimum();
    }

    function initialize() {
        if (!isInited)
        {
            entityBrowser.treeModel.updateEntityList();
            entityBrowser.treeView.selection.selectAll();
            isInited = true
        }
    }
    Connections {
        target: context
        onVisDataLoaded: {
            entityBrowser.treeModel.updateEntityList();
            entityBrowser.treeView.selection.selectAll();
            isInited = true
        }
        onMetadataChanged:  {
            entityBrowser.treeModel.updateEntityList();
            entityBrowser.treeView.selection.selectAll();
            isInited = true
        }
    }

}
