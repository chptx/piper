import QtQuick 2.0
import QtQuick.Layouts 1.0
import QtQuick.Controls 1.2

import Piper 1.0

GroupBox {
    title: "Update model"
    ColumnLayout {
        width: parent.width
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
            Layout.fillWidth: true
            text: "Update"
            tooltip: "Update model nodes coordinates"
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
            context.modelUpdated();
            context.logInfo("Model nodes updated in \""+context.currentModel+"\"");
        }
    }
}
