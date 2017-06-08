// Copyright (C) 2017 CEESAR, FITT, INRIA, UCBL-Ifsttar
// This file is part of the PIPER Framework.
// Version: 1.0.0
// 
// The PIPER Framework is free software: you can redistribute it and/or modify
// it under the terms of the GNU General Public License as published by the
// Free Software Foundation, either version 2 of the License, or (at your
// option) any later version.
// 
// The PIPER Framework is distributed in the hope that it will be useful, but
// WITHOUT ANY WARRANTY; without even the implied warranty of MERCHANTABILITY
// or FITNESS FOR A PARTICULAR PURPOSE.  See the GNU General Public License for
// more details. You should have received a copy of the GNU General Public
// License along with the PIPER Framework.
// If not, see <http://www.gnu.org/licenses/>.
// 
// Contributors include Erwan Jolivet (CEESAR); Aditya Chhabra, Sachiv
// Paruchuri, Dhruv Kaushik, Sukhraj Singh, Kshitij Mishra, Anoop Chawla (FITT);
// Thomas Lemaire (INRIA); Tomas Janak, Thomas Dupeux, Matthieu Mear (UCBL-
// Ifsttar)
// 
// This work has received funding from the European Union Seventh Framework
// Program ([FP7/2007-2013]) under grant agreement 605544 [PIPER project]).
// 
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
