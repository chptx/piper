import QtQuick 2.3
import QtQuick.Controls 1.3
import QtQuick.Layouts 1.2

ColumnLayout {
    property string sliderText : "Parameter name"
    property double sliderValue : 0
    property double sliderMaxValue : 1
    property double sliderMinValue : 0
    property double sliderStep : 0.01

    signal sliderValueModified();

    RowLayout
    {
        Layout.fillWidth: true
        Layout.fillHeight : true
        Text
        {
    	    id: sliderName
            text : sliderText
            fontSizeMode : Text.Fit;
    	    font.pointSize : 9
    	    horizontalAlignment : Text.AlignLeft
        }
        TextInput
        {
    	    id: curValue
            text : theslider.value.toPrecision(5)
    	    font.pointSize : 9
    	    horizontalAlignment : Text.AlignRight
        }
    }
    Slider
    {
        id: theslider
        Layout.fillWidth: true
        Layout.fillHeight : true
        stepSize : sliderStep
        maximumValue : sliderMaxValue
        minimumValue : sliderMinValue
        value: sliderValue
        updateValueWhileDragging : true
        onPressedChanged :
        {
            if (pressed == false)
            {
                sliderValue = value;
                parent.sliderValueModified();
            }
        }
        onMaximumValueChanged:
        {
            if (sliderValue > maximumValue)
                sliderValue = maximumValue
            parent.sliderValueModified();
        }
        onMinimumValueChanged:
        {
            if (sliderValue < minimumValue)
                sliderValue = minimumValue
            parent.sliderValueModified();
        }
    }      
}


