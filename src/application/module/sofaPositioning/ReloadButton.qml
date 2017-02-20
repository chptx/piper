import QtQuick 2.5
import QtQuick.Controls 1.4

Button {
    id: root
    text: "Reload"
    tooltip: "Reload the simulation"
    iconSource: "qrc:/icon/view-refresh.png"

    property bool reloadNeeded: false

    Connections {
        target: sofaSceneUpToDate
        onReloadNeeded: {
            if (!root.reloadNeeded) {
                context.logWarning("You need to reload the module for the changes to take effect");
                root.reloadNeeded=true;
            }
        }
        onReloaded: {
            root.reloadNeeded=false;
        }
    }

}
