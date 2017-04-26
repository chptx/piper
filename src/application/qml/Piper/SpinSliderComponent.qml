import QtQuick 2.3
import QtQuick.Controls 1.2
import QtQuick.Layouts 1.0
import QtQuick.Dialogs 1.0

ColumnLayout {
    id: mySpinSlider
    property real incValue
    property int minValue
    property int maxValue
    property int decimals
    property string title
    property alias updateValueWhileDragging: mySlider.updateValueWhileDragging

    property double internal_value
    property double valueComponent

    onValueComponentChanged: {
        mySpinSlider.internal_value = valueComponent
    }


    signal valueFinalized(real value);

    Layout.fillWidth : true


    Label {
        id: myTitle
        Layout.fillWidth : true
        Layout.fillHeight : true
        text: title
        horizontalAlignment: TextInput.AlignHCenter
    }
    RowLayout {
        id: myRow
        SpinBox  {
            id: mySpin
            Layout.fillWidth : true
            Layout.fillHeight : true
            width: mySpinSlider.width*0.25
            stepSize: mySpinSlider.incValue
            maximumValue: mySpinSlider.maxValue
            minimumValue: mySpinSlider.minValue
            decimals: mySpinSlider.decimals
            value: mySpinSlider.internal_value
            onValueChanged: {
                if (!mySlider.pressed) // send this signal only if user is not currently dragging the slider
                {
                    mySpinSlider.internal_value = value
                    mySpinSlider.valueFinalized(mySpinSlider.internal_value)
                }
            }

        }
        Slider {
            id: mySlider
            Layout.fillWidth : true
            Layout.fillHeight : true
            width: mySpinSlider.width*0.25
            stepSize: mySpinSlider.incValue
            maximumValue: mySpinSlider.maxValue
            minimumValue: mySpinSlider.minValue
            updateValueWhileDragging: false

            value: mySpinSlider.internal_value
            Binding {
                target: mySpinSlider
                property: "internal_value"
                value: mySlider.value
                when: mySlider.pressed
            }
            onPressedChanged: {
                if (!mySlider.pressed) // send this signal only if user is not currently dragging the slider
                    mySpinSlider.valueFinalized(mySpinSlider.internal_value)
            }
            MouseArea {
                anchors.fill: parent
                onWheel: {
                    // do nothing
                }
                onPressed: {
                    // propogate to slider
                    mouse.accepted = false;
                }
                onReleased: {
                    // propogate to slider
                    mouse.accepted = false;
                }
            }
        }
    }
}
