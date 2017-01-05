import QtQuick 2.5
import QtQuick.Controls 1.4
import QtQuick.Layouts 1.3

RowLayout {
    id: root

    /// stiffness value
    property double value
    /// compliance value as used in Sofa simulation (inverse of stiffness)
    property double compliance: 1./value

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

        onTextChanged: dirty=true

        Layout.fillWidth: true
    }
    Button {
        implicitWidth: 35
        text: "Set"
        enabled: valueField.acceptableInput && valueField.dirty
        onClicked: {
            root.value = parseFloat(valueField.text);
            valueField.dirty = false;
        }
    }

}
