import QtQuick 2.0
import QtQuick.Layouts 1.0
import QtQuick.Controls 1.2

import Piper 1.0

GroupBox {
    title: "Model"
    ColumnLayout {
        Layout.fillWidth: true
        CheckBox {
            text: "All nodes"
            checked: false
            onClicked: {
                sofaScene.sofaPythonInteractor.call("simulationControlInteractor", "setAllNodesActivated", checked)
                if (!sofaScene.playing)
                    sofaScene.step(); // needed to update nodes positions
                updateModelButton.enabled = checked;
            }
        }
        Button {
            id: updateModelButton
            text: "Update"
            enabled: false
            onClicked: {
                sofaScene.animate = false;
                myModelValidator.open();
            }
        }
    }

    ModelHistoryNameDialog {
        id: myModelValidator
        text: "Physics positioning"
        onAccepted: {
            context.addNewHistory(myModelValidator.text);
            sofaScene.sendGUIEvent("","exportFullModel","");
            sofaScene.sendGUIEvent("","exportEntities","");
            context.updateModelVTKRepresentation();
            context.modelChanged();
            context.logInfo("Model "+context.currentModel+" updated");
        }
    }
}
