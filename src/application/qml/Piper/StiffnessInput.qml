import QtQuick 2.5
import QtQuick.Controls 1.4
import QtQuick.Layouts 1.3

RowLayout {
    id: root

    /// stiffness value
    property double value

    property alias setButtonVisible : setButton.visible

    function setValue(value) {
        root.value = value;
        valueField.text = value.toExponential();
        valueField.dirty = false;
    }

    TextField {
        id: valueField

        property bool dirty: false

        implicitWidth: 50
        readOnly: false
        validator: DoubleValidator {bottom: 1; top:1e10; notation:DoubleValidator.ScientificNotation}
        textColor: acceptableInput ? "black" : "red"

        onTextChanged: {
            if (root.setButtonVisible)
                dirty=true;
            else if (acceptableInput)
                root.value = parseFloat(valueField.text);
        }

        Layout.fillWidth: true
    }
    Button {
        id: setButton
        implicitWidth: 35
        text: "Set"
        enabled: valueField.acceptableInput && valueField.dirty
        onClicked: {
            console.log("DEBUG set", text);
            root.value = parseFloat(valueField.text);
            console.log("DEBUG set", root.value);
            valueField.dirty = false;
        }
    }

}
