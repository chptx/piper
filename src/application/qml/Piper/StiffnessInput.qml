import QtQuick 2.5
import QtQuick.Controls 1.4
import QtQuick.Layouts 1.3

TextField {
    id: root

    /// stiffness value
    property double value

    function setValue(value) {
        root.value = value;
        root.text = value.toExponential();
    }

    implicitWidth: 50
    readOnly: false
    validator: DoubleValidator {bottom: 1; top:1e10; notation:DoubleValidator.ScientificNotation}
    textColor: acceptableInput ? "black" : "red"

    onTextChanged: {
        if (acceptableInput)
            root.value = parseFloat(root.text);
    }
}
