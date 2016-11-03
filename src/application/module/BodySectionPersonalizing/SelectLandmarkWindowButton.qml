import QtQuick 2.0
import QtQuick.Layouts 1.0
import Qt.labs.settings 1.0
import QtQuick.Controls 1.2
import QtQuick.Dialogs 1.1

import Piper 1.0

ModuleToolWindowButton
{
    SelectLandmarkWindow {
        id: mySelectLandmarkWindow
    }


    id: landmarkSelectionTool
    iconSource: "qrc:///icon/display-landmark.png"
    tooltip: "Landmark Selection"
    toolWindow: mySelectLandmarkWindow
    onClicked: {
        if(checked)
        {
            console.log("checked")
            contextMetaManager.setDisplayModeActive(4, true); // turn on landmark display
//            contextVtkDisplay.ActivateDisplayMode(4);
            contextVtkDisplay.SetPickingType(4);
//            contextVtkDisplay.Refresh();
        }
        else
        {
            console.log("unchecked")
            contextMetaManager.setDisplayModeActive(4, false); // turn off landmark display
//            contextVtkDisplay.DeactivateDisplayMode(4);
            contextVtkDisplay.SetPickingType(-1);
//            contextVtkDisplay.Refresh();
        }
    }
}
