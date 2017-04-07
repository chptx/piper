import QtQuick 2.3
import QtQuick.Controls 1.4
import QtQuick.Layouts 1.2
import QtQuick.Dialogs 1.1

import Piper 1.0
import piper.MetaEditor 1.0
import VtkQuick 1.0

GroupBox {
    title: "Metadata Editor"
	flat: true
    GridLayout {
        anchors.centerIn: parent
        ModuleToolWindowButton {
            Layout.row: 0
            Layout.column: 0
            iconSource: "qrc:///icon/editor-entity.png"
            tooltip: "Entity Editor"
            toolWindow: editorEntityWindow
        }
        ModuleToolWindowButton {
            Layout.row: 0
            Layout.column: 1
            iconSource: "qrc:///icon/editor-landmark.png"
            tooltip: "Landmark Editor"
            toolWindow: editorLandmarkWindow
            onClicked: {
                if (checked) {
                    contextMetaManager.setDisplayModeActive(
                                4, true) // turn on landmark display
                } else {
                    contextMetaManager.setDisplayModeActive(
                                4, false) // turn off landmark display
                }
            }
        }
        ModuleToolWindowButton {
            Layout.row: 0
            Layout.column: 2
            iconSource: "qrc:///icon/editor-namedmetadata.png"
            tooltip: "NamedMetadata Editor"
            toolWindow: editorGenericMetadataWindow
        }
        ModuleToolWindowButton {
            Layout.row: 0
            Layout.column: 3
            iconSource: "qrc:///icon/editor-joint.png"
            tooltip: "Joint Editor"
            toolWindow: editorJointWindow
            onClicked: {
                if (checked) {
                    contextMetaManager.setDisplayModeActive(
                                64, true) // turn on axes display
                } else {
                    contextMetaManager.setDisplayModeActive(
                                64, false) // turn off axes display
                }
            }
        }
        ModuleToolWindowButton {
            Layout.row: 1
            Layout.column: 1
            iconSource: "qrc:///icon/editor-control-point.png"
            tooltip: "Control Point Editor"
            toolWindow: editorControlPointWindow
            onClicked: {
                if(checked)
                {
                    contextMetaManager.setDisplayModeActive(32, true); // turn on point display
                }
                else
                {
                    contextMetaManager.setDisplayModeActive(32, false); // turn off point display
                }
            }
        }
        ModuleToolWindowButton {
            visible: false
            Layout.row: 0
            Layout.column: 4
            iconSource: "qrc:///icon/editor-frame.png"
            tooltip: "Frame Editor"
            toolWindow: editorFrameWindow
        }
    }
    EditorEntityWindow {
        id: editorEntityWindow
    }
    EditorLandmarkWindow {
        id: editorLandmarkWindow
    }
    EditorGenericMetadataWindow {
        id: editorGenericMetadataWindow
    }
    EditorFrameWindow {
        id: editorFrameWindow
    }
    EditorJointWindow {
        id: editorJointWindow
    }
    EditorControlPointWindow {
        id: editorControlPointWindow
    }
}
