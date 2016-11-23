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

    property alias valueComponent: mySpin.value
    property double internal_value

    signal valueFinalized();

    width: parent.width
    height: parent.height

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
            Layout.minimumWidth: mySpinSlider.width*0.25
            Layout.preferredWidth: mySpinSlider.width*0.25
            Layout.maximumWidth: mySpinSlider.width*0.25
            stepSize: mySpinSlider.incValue
            maximumValue: mySpinSlider.maxValue
            minimumValue: mySpinSlider.minValue
            decimals: mySpinSlider.decimals
            onValueChanged: {
                mySpinSlider.internal_value = mySpin.value;
                if (!mySlider.pressed) // send this signal only if user is not currently dragging the slider
                    mySpinSlider.valueFinalized()
            }

        }
        Slider {
            id: mySlider
            Layout.fillWidth : true
            Layout.fillHeight : true
            Layout.minimumWidth: mySpinSlider.width*0.65
            Layout.preferredWidth: mySpinSlider.width*0.65
            Layout.maximumWidth: mySpinSlider.width*0.65
            stepSize: mySpinSlider.incValue
            maximumValue: mySpinSlider.maxValue
            minimumValue: mySpinSlider.minValue
            updateValueWhileDragging: false

            value: mySpinSlider.internal_value
            Binding {
                target: mySpin
                property: "value"
                value: mySlider.value
                when: mySlider.pressed
            }
            onPressedChanged: {
                if (!mySlider.pressed) // send this signal only if user is not currently dragging the slider
                    mySpinSlider.valueFinalized()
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
