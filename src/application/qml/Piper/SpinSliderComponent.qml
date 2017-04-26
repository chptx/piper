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

    property double valueComponent
    property bool mutex: true

    onValueComponentChanged: {
        if (mutex)
        {
            mutex = false
            mySpin.value = valueComponent
            mySlider.value = valueComponent
            valueFinalized(valueComponent)
            mutex = true
        }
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
            onValueChanged: {
                if (mutex) // send this signal only if user is not currently dragging the slider
                {
                    mutex = false
                    mySpinSlider.valueComponent = value
                    mySlider.value = value
                    mySpinSlider.valueFinalized(mySpinSlider.valueComponent)
                    mutex = true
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
            onPressedChanged: {
                if (!mySlider.pressed && mutex) // send this signal only if user is not currently dragging the slider
                {
                    mutex = false
                    mySpinSlider.valueComponent = value
                    mySpin.value = value
                    mySpinSlider.valueFinalized(mySpinSlider.valueComponent)
                    mutex = true
                }
            }
            onValueChanged: {
                if (!mySlider.pressed && mutex) // send this signal only if user is not currently dragging the slider
                {
                    mutex = false
                    mySpinSlider.valueComponent = value
                    mySpin.value = value
                    mySpinSlider.valueFinalized(mySpinSlider.valueComponent)
                    mutex = true
                }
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
