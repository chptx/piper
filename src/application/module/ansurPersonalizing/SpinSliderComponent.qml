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

//    property alias valueComponent: mySpin.value
    property double valueComponent

    width: parent.width
    height: parent.height
//    Layout.minimumHeight: parent.Layout.minimumHeight
//    Layout.preferredHeight: parent.Layout.preferredHeight

    property int nbobjet: 2
    property int nbsize: 2
    property int margin: 0
    Label {
        id: myTitle
        property int occupation:1
        Layout.fillWidth : true
        Layout.fillHeight : true
//        Layout.minimumWidth: 100
//        Layout.preferredWidth: 150
        Layout.minimumHeight: 15/*((bodySectionGroup.Layout.minimumHeight-(parent.nbobjet+1)*myRect.margin)/parent.nbsize*occupation)*/
        Layout.preferredHeight: 17/*((bodySectionGroup.Layout.preferredHeight-(parent.nbobjet+1)*myRect.margin)/parent.nbsize*occupation)*/
        Layout.maximumHeight: 25/*((bodySectionGroup.Layout.preferredHeight-(parent.nbobjet+1)*myRect.margin)/parent.nbsize*occupation)*/
        text: title
        horizontalAlignment: TextInput.AlignHCenter
        fontSizeMode: Text.Fit
        minimumPixelSize: 5
        font.pixelSize: 13
    }
    RowLayout {
        id: myRow
        property int nbobjetW: 2
        property int nbsizeW: 10
        SpinBox  {
            id: mySpin
            property int occupation:2
            property int occupationW:2
            Layout.fillWidth : true
            Layout.fillHeight : true
            Layout.minimumWidth: mySpinSlider.widt/4
            Layout.preferredWidth: mySpinSlider.widt/4
            Layout.maximumWidth: mySpinSlider.widt/4
            Layout.minimumHeight: 15/*((bodySectionGroup.Layout.minimumHeight-(parent.nbobjet+1)*myRect.margin)/parent.nbsize*occupation)*/
            Layout.preferredHeight: 17/*((bodySectionGroup.Layout.preferredHeight-(parent.nbobjet+1)*myRect.margin)/parent.nbsize*occupation)*/
            Layout.maximumHeight: 25/*((bodySectionGroup.Layout.preferredHeight-(parent.nbobjet+1)*myRect.margin)/parent.nbsize*occupation)*/


            stepSize: mySpinSlider.incValue
            maximumValue: mySpinSlider.maxValue
            minimumValue: mySpinSlider.minValue
            decimals: mySpinSlider.decimals
            value: mySpinSlider.valueComponent
            onValueChanged: mySpinSlider.valueComponent = value;
        }
        Slider {
            id: mySlider
            property int occupation:2
            property int occupationW:8
            Layout.fillWidth : true
            Layout.fillHeight : true
            Layout.minimumWidth: mySpinSlider.widt*3/4
            Layout.preferredWidth: mySpinSlider.widt*3/4
            Layout.maximumWidth: mySpinSlider.widt*3/4
            Layout.minimumHeight: 15/*((bodySectionGroup.Layout.minimumHeight-(parent.nbobjet+1)*myRect.margin)/parent.nbsize*occupation)*/
            Layout.preferredHeight: 17/*((bodySectionGroup.Layout.preferredHeight-(parent.nbobjet+1)*myRect.margin)/parent.nbsize*occupation)*/
            Layout.maximumHeight: 25/*((bodySectionGroup.Layout.preferredHeight-(parent.nbobjet+1)*myRect.margin)/parent.nbsize*occupation)*/

            stepSize: mySpinSlider.incValue
            maximumValue: mySpinSlider.maxValue
            minimumValue: mySpinSlider.minValue
            updateValueWhileDragging: false
            value: mySpinSlider.valueComponent
            onValueChanged: mySpinSlider.valueComponent = value;
        }
    }
}
