import QtQuick 2.3
import QtQuick.Controls 1.4
import QtQuick.Layouts 1.2
import QtQuick.Dialogs 1.1

import Piper 1.0
import piper.ContourPersonalization 1.0
import VtkQuick 1.0

ModuleLayout {
    objectName: "ContourPersonalizationModuleRoot"
    id: root
    anchors.fill: parent
    ContourPersonalization {
        id: myContourPersonalization
    }
    Component.onCompleted: {
        visible = true
    }
    content: DefaultVtkViewer {
    }
    toolbar: ColumnLayout {
        ModuleToolWindowButton
        {
            text:"\&Custom Personalization"
            toolWindow: contourCLWindow
            shortcutChar: "C"
        }
        ModuleToolWindowButton
        {
            text:"\&Target Personalization"
            toolWindow: targetsWindow
            shortcutChar: "T"
        }
        VtkViewerCommonTools {
            anchors.bottom: parent.bottom
        }
    }
    ContourCLWindow{
        id:contourCLWindow
    }
    TargetsWindow{
        id:targetsWindow
    }
}
