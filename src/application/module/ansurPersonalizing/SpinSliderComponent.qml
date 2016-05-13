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

    property alias valueComponent: mySpin.value
    property double internal_value

    width: parent.width
    height: parent.height


    Label {
        id: myTitle
        Layout.fillWidth : true
        Layout.fillHeight : true

        Layout.minimumHeight: 12
        Layout.preferredHeight: 17
        Layout.maximumHeight: 25
        text: title
        horizontalAlignment: TextInput.AlignHCenter
        fontSizeMode: Text.Fit
        minimumPixelSize: 5
        font.pixelSize: 13
    }
    RowLayout {
        id: myRow
        SpinBox  {
            id: mySpin
            Layout.fillWidth : true
            Layout.fillHeight : true
            Layout.minimumWidth: mySpinSlider.widt/4
            Layout.preferredWidth: mySpinSlider.widt/4
            Layout.maximumWidth: mySpinSlider.widt/4
            Layout.minimumHeight: 12
            Layout.preferredHeight: 17
            Layout.maximumHeight: 25


            stepSize: mySpinSlider.incValue
            maximumValue: mySpinSlider.maxValue
            minimumValue: mySpinSlider.minValue
            decimals: mySpinSlider.decimals
            value: mySpinSlider.valueComponent
            onValueChanged: mySpinSlider.valueComponent = value;
            Connections {
                target: mySlider
                onValueChanged: mySpin.value = mySpinSlider.valueComponent
            }
        }
        Slider {
            id: mySlider
            Layout.fillWidth : true
            Layout.fillHeight : true
            Layout.minimumWidth: mySpinSlider.widt*3/4
            Layout.preferredWidth: mySpinSlider.widt*3/4
            Layout.maximumWidth: mySpinSlider.widt*3/4
            Layout.minimumHeight: 12
            Layout.preferredHeight: 17
            Layout.maximumHeight: 25

            stepSize: mySpinSlider.incValue
            maximumValue: mySpinSlider.maxValue
            minimumValue: mySpinSlider.minValue
            updateValueWhileDragging: false
            value: mySpinSlider.valueComponent
            onValueChanged: mySpinSlider.valueComponent = value;
            Connections {
                target: mySpin
                onValueChanged: mySlider.value = mySpinSlider.valueComponent
            }
        }
    }
}
