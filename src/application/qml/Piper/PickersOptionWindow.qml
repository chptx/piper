import QtQuick 2.0
import QtQuick.Controls 1.4
import QtQuick.Layouts 1.0

ModuleToolWindow
{
    title: "Pickers"
    id: root
    GridLayout
    {
        ColumnLayout
        {
            Layout.row: 0
            Layout.column : 0
            Layout.alignment : Qt.AlignTop | Qt.AlignHCenter
            id: mainLayout
            Label
            {
                id: pickersTitle
                text: "Pickers"
                font.bold: true
                anchors.horizontalCenter : pickerButtons.horizontalCenter
                horizontalAlignment: Text.AlignHCenter
                verticalAlignment: Text.AlignVCenter
            }
            GridLayout
            {
                id: pickerButtons
                Rectangle
                {
                    anchors.fill : parent
                    color:"white"
                }
                Label 
                {
                    Layout.preferredWidth: longestLabel.width
                    Layout.alignment : Qt.AlignVCenter | Qt.AlignHCenter
                    horizontalAlignment: Text.AlignHCenter
                    verticalAlignment: Text.AlignVCenter
                    text: "Entity"
                    Layout.row: 0
                    Layout.column: 1
                }
                Label 
                {
                    Layout.preferredWidth : longestLabel.width
                    Layout.alignment : Qt.AlignVCenter | Qt.AlignHCenter
                    horizontalAlignment: Text.AlignHCenter
                    verticalAlignment: Text.AlignVCenter
                    text: "Node"
                    Layout.row: 0
                    Layout.column: 2
                }
                Label 
                {
                    Layout.preferredWidth: longestLabel.width
                    Layout.alignment : Qt.AlignVCenter | Qt.AlignHCenter
                    horizontalAlignment: Text.AlignHCenter
                    verticalAlignment: Text.AlignVCenter
                    text: "Element"
                    Layout.row: 0
                    Layout.column: 3
                }
                Label 
                {
                    Layout.alignment: Qt.AlignVCenter | Qt.AlignHCenter
                    horizontalAlignment: Text.AlignHCenter
                    verticalAlignment: Text.AlignVCenter
                    id: longestLabel
                    text: "Landmark"
                    Layout.row: 0
                    Layout.column: 4
                }
                Label 
                {
                    Layout.alignment: Qt.AlignVCenter | Qt.AlignHCenter
                    Layout.preferredWidth: longestLabel.width
                    horizontalAlignment: Text.AlignHCenter
                    verticalAlignment: Text.AlignVCenter
                    text: "Frame"
                    Layout.row: 0
                    Layout.column: 5

                }
                Label 
                {
                    Layout.alignment: Qt.AlignVCenter | Qt.AlignHCenter
                    text: "Single pick"
                    Layout.row: 1
                    Layout.column: 0

                }
                Label 
                {
                    Layout.alignment: Qt.AlignVCenter | Qt.AlignHCenter
                    text: "Rubber band"
                    Layout.row: 2
                    Layout.column: 0

                }
                Label 
                {
                    Layout.alignment: Qt.AlignVCenter | Qt.AlignHCenter
                    text: "Box"
                    Layout.row: 3
                    Layout.column: 0
                }
                Button
                {
                    Layout.alignment: Qt.AlignVCenter | Qt.AlignHCenter
                    Layout.row: 1
                    Layout.column: 1
                    iconSource: "qrc:///module/metaEditor/icon/picker-entity.png"
                    tooltip: "Entity Picker"
                    checkable: true
                    onClicked:
                    {
                        if (checked)
                        {
                            pickerButtons.uncheckPickerButtons();
                            checked = true;
                            hintLabel.text = contextVtkDisplay.SetPickingType(3)
                        }
                        else hintLabel.text = contextVtkDisplay.SetPickingType(-1);
                    }
                }
                Button
                {
                    Layout.alignment: Qt.AlignVCenter | Qt.AlignHCenter
                    Layout.row: 1
                    Layout.column : 2
                    tooltip: "Node Picker"
                    checkable: true
                    iconSource: "qrc:///module/metaEditor/icon/picker-node.png"
                    onClicked:
                    {
                        if (checked)
                        {
                            pickerButtons.uncheckPickerButtons();
                            checked = true;
                            hintLabel.text = contextVtkDisplay.SetPickingType(0);
                        }
                        else hintLabel.text = contextVtkDisplay.SetPickingType(-1);
                    }
                }      
                Button
                {
                    Layout.alignment: Qt.AlignVCenter | Qt.AlignHCenter
                    Layout.row: 1
                    Layout.column : 3
                    tooltip: "Element Picker"
                    checkable: true
                    iconSource: "qrc:///module/metaEditor/icon/picker-element.png"
                    onClicked:
                    {
                        if (checked)
                        {
                            pickerButtons.uncheckPickerButtons();
                            checked = true;
                            hintLabel.text = contextVtkDisplay.SetPickingType(2);
                        }
                        else hintLabel.text = contextVtkDisplay.SetPickingType(-1);
                    }
                }
                Button
                {
                    Layout.alignment: Qt.AlignVCenter | Qt.AlignHCenter
                    Layout.row: 1
                    Layout.column : 4
                    iconSource: "qrc:///module/metaEditor/icon/picker-landmark.png"
                    tooltip : "Landmark picker"
                    checkable : true
                    onClicked :
                    {
                        if (checked)
                        {
                            pickerButtons.uncheckPickerButtons();
                            checked = true;
                            hintLabel.text = contextVtkDisplay.SetPickingType(4)
                        }
                        else hintLabel.text = contextVtkDisplay.SetPickingType(-1);
                    }
                }
                Button
                {
                    Layout.alignment: Qt.AlignVCenter | Qt.AlignHCenter
                    Layout.row: 1
                    Layout.column: 5
                    iconSource: "qrc:///module/metaEditor/icon/picker-entity.png"
                    tooltip: "Frame Picker"
                    checkable: true
                    onClicked:
                    {
                        if (checked)
                        {
                            pickerButtons.uncheckPickerButtons();
                            checked = true;
                            hintLabel.text = contextVtkDisplay.SetPickingType(3) // right now, frame picking is the same as entity picking
                        }
                        else hintLabel.text = contextVtkDisplay.SetPickingType(-1);
                    }
                }
                Button
                {
                    Layout.alignment: Qt.AlignVCenter | Qt.AlignHCenter
                    Layout.row: 2
                    Layout.column : 3
                    tooltip: "Rubberband Element Picker"
                    checkable: true
                    iconSource: "qrc:///module/metaEditor/icon/rubberband-element.png"
                    onClicked:
                    {
                        if (checked)
                        {
                            pickerButtons.uncheckPickerButtons();
                            checked = true;
                            hintLabel.text = contextVtkDisplay.SetPickingType(5);
                        }
                        else hintLabel.text = contextVtkDisplay.SetPickingType(-1);
                    }
                }
                Button
                {
                    Layout.alignment: Qt.AlignVCenter | Qt.AlignHCenter
                    Layout.row: 3
                    Layout.column : 2
                    tooltip: "Box Node Picker"
                    checkable: true
                    iconSource: "qrc:///module/metaEditor/icon/rubberband-element.png"
                    onClicked:
                    {
                        if (checked)
                        {
                            pickerButtons.uncheckPickerButtons();
                            checked = true;
                            hintLabel.text = contextVtkDisplay.SetPickingType(7);
                            boxesManagement.enabled = true
                        }
                        else hintLabel.text = contextVtkDisplay.SetPickingType(-1);
                    }
                }      
                Button
                {
                    Layout.alignment: Qt.AlignVCenter | Qt.AlignHCenter
                    Layout.row: 3
                    Layout.column : 3
                    tooltip: "Box Element Picker"
                    checkable: true
                    iconSource: "qrc:///module/metaEditor/icon/rubberband-element.png"
                    onClicked:
                    {
                        if (checked)
                        {
                            pickerButtons.uncheckPickerButtons();
                            checked = true;
                            hintLabel.text = contextVtkDisplay.SetPickingType(8);
                            boxesManagement.enabled = true
                        }
                        else hintLabel.text = contextVtkDisplay.SetPickingType(-1);
                    }
                }
                // uncheck all the buttons in the pickerButtons panel
                function uncheckPickerButtons()
                {
                    boxesManagement.enabled = false
                    for (var i = 0; i < pickerButtons.children.length; i++)
                    {
                        if (pickerButtons.children[i].checkable)
                            pickerButtons.children[i].checked = false;
                    }
                }
            }
        }
        ColumnLayout
        {
            Layout.row: 1
            Layout.columnSpan: 2
            CheckBox
            {
                id: checkboxSeeHint
                checked: false
                text: "See hints"
                onCheckedChanged:
                {
                    hintLabel.visible = checked
                    if (checked)
                    {
                        hintLabel.text = hintLabel.text // to refresh the label if it was invisible...don't ask me why, but this way it works
                        root.adjustWindowSizeToContent()
                    }
                }
            }
            Label
            {
                id: hintLabel
                text : "No picker is active."
                visible: checkboxSeeHint.checked
                Layout.fillWidth: true
                onContentWidthChanged :
                {
                    root.adjustWindowSizeToContent()
                }
            }
        }
        ColumnLayout
        {
            Layout.row: 0
            Layout.column : 1
            Layout.alignment : Qt.AlignTop | Qt.AlignHCenter
            Label
            {
                id: boxesManageTitle
                text: "Selection boxes options"
                font.bold: true
                anchors.horizontalCenter : boxesManagement.horizontalCenter
                horizontalAlignment: Text.AlignHCenter
                verticalAlignment: Text.AlignVCenter
            }
            ColumnLayout
            {
                id: boxesManagement
                enabled: false
                Rectangle
                {
                    anchors.fill : parent
                    color : "white"
                }
                CheckBox
                {
                    id: checkboxVisBoxes
                    checked: true
                    text: "See selection boxes"
                    onCheckedChanged:
                    {
                        if (checked)
                            contextVtkDisplay.SetBoxesVisible(true)
                        else contextVtkDisplay.SetBoxesVisible(false)
                        contextVtkDisplay.Render()
                    }
                }
                RowLayout
                {
                    Button
                    {
                        text: "  Select next box  "
                        onClicked:
                        {
                            var selID = contextVtkDisplay.SelectNextSelectionBox()
                            if (selID != -1)
                            {
                                selectedBoxLabel.text = "Selected box #" + selID
                                contextVtkDisplay.Render()
                                operationOnSelectedBox.enabled = true
                            }
                            else operationOnSelectedBox.enabled = false
                        }
                    }
                    Button
                    {
                        text: "Select previous box"
                        onClicked:
                        {
                            var selID = contextVtkDisplay.SelectPrevSelectionBox()
                            if (selID != -1)
                            {
                                selectedBoxLabel.text = "Selected box #" + selID
                                contextVtkDisplay.Render()
                                operationOnSelectedBox.enabled = true
                            }
                            else operationOnSelectedBox.enabled = false
                        }
                    }
                    Label
                    {

                        id: selectedBoxLabel
                        text: "No box selected"
                    }
                }
                RowLayout
                {
                    id: operationOnSelectedBox
                    enabled: false
                    Button
                    {
                        width: widestButton.width
                        text: "Remove selected box"
                        onClicked:
                        {
                            contextVtkDisplay.RemoveSelectedBox()
                            contextVtkDisplay.Refresh()
                            selectedBoxLabel.text = "No box selected"
                            operationOnSelectedBox.enabled = false
                        }
                    }
                    Button
                    {
                        text: "Select inside of selected box"
                        width: widestButton.width
                        onClicked:
                        {
                            contextVtkDisplay.SelectBySelectedBox(false)
                            contextVtkDisplay.Render()
                        }
                    }
                    Button
                    {
                        id: widestButton
                        text: "Deselect inside of selected box"
                        onClicked:
                        {
                            contextVtkDisplay.SelectBySelectedBox(true)
                            contextVtkDisplay.Render()
                        }
                    }
                }
            }
        }
    }
}

