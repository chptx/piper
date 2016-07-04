import QtQuick 2.0
import QtQml 2.2
import QtQuick.Controls 1.2
import QtQuick.Layouts 1.0

import SofaScene 1.0

import Piper 1.0

ModuleToolWindow {
    id: root
    title: "Display"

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
                        console.log("Bones", checked, checkedState);
                        sofaScene.sofaPythonInteractor.call("displayInteractor", "setShowBones", checkedState)
                        if (!sofaScene.playing)
                            sofaScene.step(); // needed to update bone mesh positions
                    }
                }
                CheckBox {
                    text: "Skin"
                    checked: true
                    onClicked: {
                        sofaScene.sofaPythonInteractor.call("displayInteractor", "setShowSkin", checked);
                        if (!sofaScene.playing)
                            sofaScene.step(); // needed to update skin mesh positions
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
                    text: "Landmarks"
                    checked: false
                    onClicked: sofaScene.sofaPythonInteractor.call("displayInteractor", "setShowLandmarks", checked)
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
                    text: "Sliding contacts"
                    checked: false
                    onClicked: sofaScene.sofaPythonInteractor.call("displayInteractor", "setShowSlidingContact", checked)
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
