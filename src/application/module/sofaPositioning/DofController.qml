import QtQuick 2.0
import QtQuick.Controls 1.2
import QtQuick.Layouts 1.0
import Piper 1.0

import "dof.js" as DofConstants

GroupBox {
    id : root
    title : controllerName

    property var controllerName
    property var sofaPythonInteractorName
    property var mask
    property var initialValue
    property double defaultStiffness
    property var dofComponents: ({})

    signal valueChangedByUser()
    signal removed(string controllerName)

    Layout.fillWidth: true

    // remove this controller
    function remove() {
        sofaScene.sofaPythonInteractor.call(sofaPythonInteractorName, "removeController", controllerName);
        root.destroy();
        root.removed(controllerName);
    }

    RowLayout {
        width: parent.width

        RowLayout {
            id: dofComponentContainer
            spacing: 10
        }
        Item {
            Layout.fillWidth: true
        }
        StiffnessInput {
            id: stiffness
            onValueChanged: {
                sofaScene.sofaPythonInteractor.call(sofaPythonInteractorName, "setCompliance", controllerName, 1./value);
            }
        }
        Item {
            Layout.fillWidth: true
        }
        Button {
            iconSource: "qrc:///icon/list-remove.png"
            tooltip: "Remove this controller"
            anchors.right: parent.right
            onClicked: remove()
        }
    }

    Component {
        id: dofComponent
        RowLayout {

            property int index
            property var initialValue

            function isAngularDof() {return index>2;}

            function setValue(value) {
                if (undefined === value) return;
                setValue.scriptEdit = true;
                valueSpinBox.value = isAngularDof() ? Math.round(value*180/Math.PI) : value
                setValue.scriptEdit = false;
            }

            Label {
                color: DofConstants.dofLabelColor[parent.index]
                text: DofConstants.dofLabel[parent.index]+":"
            }
            SpinBox {
                id: valueSpinBox
                suffix: isAngularDof() ? "°" : context.modelLengthUnit
                minimumValue: isAngularDof() ? -180 : -1000
                maximumValue: isAngularDof() ? 180 : 1000
                stepSize: 5.
                decimals: isAngularDof() ? 0 : 1
//                value: isAngularDof() ? Math.round(parent.initialValue*180/Math.PI) : parent.initialValue
                onValueChanged: {
                    sofaScene.sofaPythonInteractor.call(sofaPythonInteractorName, "setTarget", controllerName, parent.index, isAngularDof() ? value*Math.PI/180 : value);
                    if (!setValue.scriptEdit) valueChangedByUser();
                }
                Component.onCompleted: {
                    setValue(parent.initialValue);
                    // necessary when the initial value is not the current simulation value (target loading)
                    sofaScene.sofaPythonInteractor.call(sofaPythonInteractorName, "setTarget", controllerName, parent.index, isAngularDof() ? value*Math.PI/180 : value);
                }
            }
        }
    }

    Component.onCompleted: {
        var it=0;
        for (var i=0 ; i < mask.length ; i++) {
            if (mask[i]===1) {
                root.dofComponents[i]=dofComponent.createObject(dofComponentContainer, { "index": i, "initialValue": initialValue[it] } );
                it+=1;
            }
        }
        stiffness.setValue(root.defaultStiffness);
    }

    function setValue(dofIndex, value) {
        if (dofIndex in root.dofComponents)
            root.dofComponents[dofIndex].setValue(value);
        else
            console.log("WARNING: "+controllerName+" does not control dof index "+dofIndex);
    }
}
