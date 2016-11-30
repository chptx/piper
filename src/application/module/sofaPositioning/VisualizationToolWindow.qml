import QtQuick 2.0
import QtQml 2.2
import QtQuick.Controls 1.2
import QtQuick.Layouts 1.0

import SofaScene 1.0

import Piper 1.0

ModuleToolWindow {
    id: root
    title: "Display"

    function setLandmarkVisible(visible) {
        landmarkItem.checked = visible;
    }

    Component.onCompleted: setCurrentWindowSizeFixed()

    ColumnLayout {
        GroupBox {
            Layout.fillWidth: true
            title: "Entity"
            GridLayout {
                columns: 2
                CheckBox {
                    text: "Bones"
                    partiallyCheckedEnabled: true
                    checkedState: Qt.Checked
                    onClicked: {
                        sofaScene.sofaPythonInteractor.call("displayInteractor", "setShowBones", checkedState)
                    }
                }
                CheckBox {
                    text: "Skin"
                    partiallyCheckedEnabled: true
                    checkedState: Qt.Checked
                    onClicked: {
                        sofaScene.sofaPythonInteractor.call("displayInteractor", "setShowSkin", checkedState);
                    }
                }
                CheckBox {
                    text: "Environment"
                    checked: true
                    onClicked: sofaScene.setDataValue("@/environment.activated", checked);
                }
            }
        }
        GroupBox {
            Layout.fillWidth: true
            title: "Model"
            GridLayout {
                columns: 2
                CheckBox {
                    text: "Anatomical frames"
                    checked: false
                    onClicked: sofaScene.sofaPythonInteractor.call("displayInteractor", "setShowAnatomicalFrames", checked)
                }
                CheckBox {
                    text: "Joint frames"
                    checked: false
                    onClicked: sofaScene.sofaPythonInteractor.call("displayInteractor", "setShowJointsOffset", checked)
                }
                CheckBox {
                    text: "World frames"
                    checked: false
                    onClicked: sofaScene.sofaPythonInteractor.call("displayInteractor", "setShowWorldFrames", checked)
                }
                CheckBox {
                    id: landmarkItem
                    text: "Landmarks"
                    checked: false
                    onCheckedChanged: sofaScene.sofaPythonInteractor.call("displayInteractor", "setShowLandmarks", checked)
                }

            }
        }
        GroupBox {
            Layout.fillWidth: true
            title: "Simulation"
            GridLayout {
                columns: 2
                CheckBox {
                    text: "Bone frames"
                    checked: false
                    onClicked: sofaScene.sofaPythonInteractor.call("displayInteractor", "setShowBonesRigids", checked)
                }
                CheckBox {
                    text: "Soft tissue affines"
                    checked: false
                    onClicked: sofaScene.sofaPythonInteractor.call("displayInteractor", "setShowSofTissueAffines", checked)
                }
                CheckBox {
                    text: "Contact violation"
                    checked: false
                    onClicked: sofaScene.sofaPythonInteractor.call("displayInteractor", "setShowSlidingContact", checked)
                }
                CheckBox {
                    text: "Normals"
                    checked: false
                    onClicked: sofaScene.sofaPythonInteractor.call("displayInteractor", "setShowNormals", checked)
                }

//                CheckBox {
//                    text: "Integration points"
//                    checked: false
//                    onClicked: sofaScene.sofaPythonInteractor.call("displayInteractor", "setShowGaussPoint", checked)
//                }
            }
        }
    }
}
