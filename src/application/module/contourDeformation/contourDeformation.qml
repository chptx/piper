import QtQuick 2.3
import QtQuick.Controls 1.4
import QtQuick.Layouts 1.2
import QtQuick.Dialogs 1.1

import Piper 1.0
import piper.ContourDeformation 1.0
import VtkQuick 1.0

ModuleLayout {
    objectName: "ContourDeformationModuleRoot"
    id: root
    anchors.fill: parent
    ContourDeformation {
        id: myContourDeformation
    }
    Component.onCompleted: {
        visible = true
    }
    content: DefaultVtkViewer {
    }
    toolbar: ColumnLayout {
        ModuleToolWindowButton {
            text: "\&Positioning"
            toolWindow: repositioningWindow
            shortcutChar: "Q"
        }
        ModuleToolWindowButton {
            text: "\& Edit ContourCL "
            //enabled : false
            toolWindow: contourCLWindow
            shortcutChar: "C"
        }
        ModuleToolWindowButton {
            text: "\&Personalize"
            toolWindow: personalizationWindow
            shortcutChar: "P"
        }
        Button {
            Layout.fillWidth: true
            action: startContourPersonalization
        }
        ModuleToolWindowButton {
            text: "\&Help"
            toolWindow: contourDeformationHelpWindow
            shortcutChar: "H"
        }
        VtkViewerCommonTools {
            anchors.bottom: parent.bottom
        }
        RepositioningWindow {
            id: repositioningWindow
        }
        PersonalizationWindow {
            id: personalizationWindow
        }
        Action {
            id: startContourPersonalization
            text: "Contour Personalization"
            tooltip: "Contour Based Personalization Module"
            iconSource: "qrc:/icon/arrow-right.png"
            onTriggered: {
                contourPersonalizationAction.trigger()
            }
        }
        ContourCLWindow {
            id: contourCLWindow
        }
        ContourDeformationHelp {
            id: contourDeformationHelpWindow
        }
    }
}
