import QtQuick 2.0
import QtQuick.Controls 1.4
import QtQuick.Layouts 1.0

import SofaBasics 1.0

CollapsibleGroupBox
{
    title: "Pickers"
    GridLayout
    {
        anchors.centerIn: parent
        id: pickerButtons
        Button
        {
            Layout.row: 0
            Layout.column: 0
            iconSource: "qrc:///module/metaEditor/icon/picker-entity.png"
            tooltip: "Entity Picker"
            checkable: true
            onClicked:
            {
                if (checked)
                {
                    uncheckPickerButtons();
                    checked = true;
                    contextVtkDisplay.SetPickingType(3)
                }
                else contextVtkDisplay.SetPickingType(-1)
            }
        }
        Button
        {
            Layout.row: 1
            Layout.column : 0
            tooltip: "Node Picker"
            checkable: true
            iconSource: "qrc:///module/metaEditor/icon/picker-node.png"
            onClicked:
            {
                if (checked)
                {
                    uncheckPickerButtons();
                    checked = true;
                    contextVtkDisplay.SetPickingType(0);
                }
                else contextVtkDisplay.SetPickingType(-1);
            }
        }      
        Button
        {
            Layout.row: 1
            Layout.column : 1
            tooltip: "Box Node Picker"
            checkable: true
            iconSource: "qrc:///module/metaEditor/icon/rubberband-element.png"
            onClicked:
            {
                if (checked)
                {
                    uncheckPickerButtons();
                    checked = true;
                    contextVtkDisplay.SetPickingType(7);
                }
                else contextVtkDisplay.SetPickingType(-1);
            }
        }      
        Button
        {
            Layout.row: 2
            Layout.column : 0
            tooltip: "Element Picker"
            checkable: true
            iconSource: "qrc:///module/metaEditor/icon/picker-element.png"
            onClicked:
            {
                if (checked)
                {
                    uncheckPickerButtons();
                    checked = true;
                    contextVtkDisplay.SetPickingType(2);
                }
                else contextVtkDisplay.SetPickingType(-1);
            }
        }
        Button
        {
            Layout.row: 2
            Layout.column : 1
            tooltip: "Rubberband Element Picker"
            checkable: true
            iconSource: "qrc:///module/metaEditor/icon/rubberband-element.png"
            onClicked:
            {
                if (checked)
                {
                    uncheckPickerButtons();
                    checked = true;
                    contextVtkDisplay.SetPickingType(5);
                }
                else contextVtkDisplay.SetPickingType(-1);
            }
        }
        Button
        {
            Layout.row: 2
            Layout.column : 2
            tooltip: "Box Element Picker"
            checkable: true
            iconSource: "qrc:///module/metaEditor/icon/rubberband-element.png"
            onClicked:
            {
                if (checked)
                {
                    uncheckPickerButtons();
                    checked = true;
                    contextVtkDisplay.SetPickingType(8);
                }
                else contextVtkDisplay.SetPickingType(-1);
            }
        }
        Button
        {
            Layout.row: 3
            Layout.column : 0
            iconSource: "qrc:///module/metaEditor/icon/picker-landmark.png"
            tooltip : "Landmark picker"
            checkable : true
            onClicked :
            {
                if (checked)
                {
                    uncheckPickerButtons();
                    checked = true;
                    contextVtkDisplay.SetPickingType(4)
                }
                else contextVtkDisplay.SetPickingType(-1)
            }
        }
    }
    // uncheck all the buttons in the pickerButtons panel
    function uncheckPickerButtons()
    {
        for (var i = 0; i < pickerButtons.children.length; i++)
        {
            pickerButtons.children[i].checked = false;
        }
    }
}

