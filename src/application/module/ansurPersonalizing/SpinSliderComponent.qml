import QtQuick 2.3
import QtQuick.Controls 1.2
import QtQuick.Layouts 1.0
import QtQuick.Dialogs 1.2

ColumnLayout {
    id: mySpinSlider
    property real incValue
    property int minValue
    property int maxValue
    property int decimals
    property string title

    property real valueComponent

    signal setValueComponent(double newValue)

    anchors.left: parent.left
    anchors.right: parent.right
    width:parent.width
    Label {
        id: myTitle
        anchors.left: parent.left
        anchors.right: parent.right
        text: title
        horizontalAlignment: TextInput.AlignHCenter
    }
    RowLayout {
        anchors.left: parent.left
        anchors.right: parent.right
        SpinBox  {
            id: mySpin
            width: parent.width*0.3
            Layout.fillWidth: true
            stepSize: parent.incValue
            maximumValue: parent.maxValue
            minimumValue: parent.minValue
            decimals: parent.decimals
            value: parent.valueComponent
            onValueChanged: {
                mySpinSlider.valueComponent = value;
                mySpinSlider.setValueComponent(mySpinSlider.valueComponent)
            }
        }
        Slider {
            id: mySlider
            anchors.leftMargin: 5
            width: parent.width*0.7
            Layout.fillWidth: true
            stepSize: parent.incValue/2
            maximumValue: parent.maxValue
            minimumValue: parent.minValue
            updateValueWhileDragging: false
            value: mySpinSlider.valueComponent
            onValueChanged: mySpinSlider.valueComponent = value;
        }
    }
}
