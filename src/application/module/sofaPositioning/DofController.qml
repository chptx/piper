import QtQuick 2.0
import QtQuick.Controls 1.2
import QtQuick.Layouts 1.0

GroupBox {
    id : root
    title : controllerName

    property var controllerName
    property var sofaPythonInteractorName
    property var mask
    property var initialValue

    signal removed(string controllerName)

    Layout.fillWidth: true
    RowLayout {
        width: parent.width

        RowLayout {
            id: dofComponentContainer
            spacing: 10
        }
        Button {
            iconSource: "qrc:///icon/list-remove.png"
            tooltip: "Remove this controller"
            anchors.right: parent.right
            onClicked: {
                sofaScene.sofaPythonInteractor.call(sofaPythonInteractorName, "removeController", controllerName);
                root.destroy();
                root.removed(controllerName);
            }
        }
    }

    Component {
        id: dofComponent
        RowLayout {
            property var dofLabel : ["x","y","z","rx","ry","rz"]; // TODO: declare these as "static constant" in qml
            property var dofLabelColor : ["red","green","blue","red","green","blue"];

            property int index
            property var value

            function isAngularDof() {return index>2;}

            Label {
                color: dofLabelColor[parent.index]
                text: dofLabel[parent.index]+":"
            }
            SpinBox {
                suffix: isAngularDof() ? "°" : "mm" // TODO: take care of units
                minimumValue: isAngularDof() ? -180 : -1000
                maximumValue: isAngularDof() ? 180 : 1000
                stepSize: 5.
                decimals: isAngularDof() ? 0 : 1
                value: isAngularDof() ? Math.round(parent.value*180/Math.PI) : parent.value
                onValueChanged: {
                    sofaScene.sofaPythonInteractor.call(sofaPythonInteractorName, "setTarget", controllerName, parent.index, isAngularDof() ? value*Math.PI/180 : value);
                }
                Component.onCompleted: {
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
                dofComponent.createObject(dofComponentContainer, { "index": i, "value": initialValue[it] } );
                it+=1;
            }
        }
    }
}
