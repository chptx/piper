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

    property alias valueComponent: mySpin.value
    property double internalvalue: 0

    anchors.left: parent.left
    anchors.right: parent.right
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
            width: mySpinSlider.width*0.3
            Layout.fillWidth: true
            stepSize: mySpinSlider.incValue
            maximumValue: mySpinSlider.maxValue
            minimumValue: mySpinSlider.minValue
            decimals: mySpinSlider.decimals
            value: mySpinSlider.internalvalue
            onValueChanged: mySpinSlider.internalvalue = value;
        }
        Slider {
            id: mySlider
            anchors.leftMargin: 5
            anchors.left: mySpin.right
            anchors.right: parent.right
            stepSize: mySpinSlider.incValue
            maximumValue: mySpinSlider.maxValue
            minimumValue: mySpinSlider.minValue
            updateValueWhileDragging: false
            value: mySpinSlider.internalvalue
            onValueChanged: mySpinSlider.internalvalue = value;
        }
    }
}
