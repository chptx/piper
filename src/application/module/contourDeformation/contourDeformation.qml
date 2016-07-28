import QtQuick 2.0
import QtQuick.Controls 1.2
import QtQuick.Layouts 1.0
import Qt.labs.settings 1.0
import QtQuick.Dialogs 1.1
import QtQuick.Controls.Styles 1.2
import QtGraphicalEffects 1.0

import piper.ContourDeformation 1.0

import SofaBasics 1.0
import SofaWidgets 1.0

import piper.MetaEditor 1.0
import VtkQuick 1.0
import piper.VtkDisplay 1.0
import piper.MetaViewManager 1.0
import Piper 1.0

Item {
    objectName: "ContourDeformationModuleRoot"
    id: root
    anchors.fill: parent

    ContourDeformation {
        id: myContourDeformation
        Component.onCompleted : {
            myContourDeformation.displayModel();
        }
    }

    SplitView {
        anchors.fill: parent
        orientation: Qt.Horizontal
        layer.enabled: true

        SplitView {
            id: splitViewDisplayTools
            Layout.minimumWidth: 400
            Layout.fillWidth: true
            Layout.fillHeight: true
            orientation: Qt.Vertical

            Item {
                RadialGradient {
                    anchors.fill: parent
                    gradient: Gradient {
                        GradientStop { position: 0.0; color: "#2980b9" }
                        GradientStop { position: 0.5; color: "#2c3e50" }
                    }
                    verticalRadius: horizontalRadius
                }

                VtkRenderWindow{
                    id: contourDeformationRenderWindow
                    objectName : "contourRepositioningRenderWindow"
                    anchors.fill : parent
                    Component.onCompleted : {
                        contextVtkDisplay.frameBuffer = Qt.binding(function(){ return contourDeformationRenderWindow })
                        context.loadDataIntoDisplay(true, true, true, true);
                    }
                }
            }
        }
        Rectangle
        {
            clip: true
            color: "lightgray"
            Layout.minimumWidth: 60
            Layout.fillHeight: true
            ColumnLayout
            {
                width: parent.width
                CollapsibleGroupBox
                {
                    Layout.fillWidth: true
                    title: "Display"
                    Loader {
                        source:"../metaEditor/displayButtons.qml";
                    }
                }
                ModuleToolWindowButton
                {
                    text:"\&Repos"
                    toolWindow: repositioningWindow
                    shortcutChar: "Q"
                }
                ModuleToolWindowButton
                {
                    text:"\&Personalize"
                    toolWindow: personalizationWindow
                    shortcutChar: "Q"
                }
                ModuleToolWindowButton
                {
                    text:"\&ContourCL"
                    toolWindow: contourCLWindow
                    shortcutChar: "Q"
                }
            }
            RepositioningWindow
            {
                id: repositioningWindow
            }
            PersonalizationWindow
            {
                id: personalizationWindow
            }
            ContourCLWindow
            {
                id: contourCLWindow
            }
        }
    }
}
