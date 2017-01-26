import QtQuick 2.0
import QtQml 2.2
import QtQuick.Controls 1.2
import QtQuick.Layouts 1.0
import Qt.labs.settings 1.0

import SofaBasics 1.0
import SofaScene 1.0

import Piper 1.0

ModuleToolWindow {
    id: root
    title: "Display"

    function init() {
        sofaScene.sofaPythonInteractor.call("displayInteractor", "setShowSkinOpacity", skinOpacity.value);
    }

    function setLandmarkVisible(visible) {
        landmarkItem.checked = visible;
    }

    Component.onCompleted: {
        adjustWindowSizeToContent();
        setCurrentWindowSizeFixed()
    }

    Settings {
        id: settings
        category: "sofaViewer"
        property double skinOpacity: 0.7
    }

    Component.onDestruction: {
        settings.skinOpacity = skinOpacity.value;
    }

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
                    text: "Capsule"
                    partiallyCheckedEnabled: true
                    checkedState: Qt.Checked
                    onClicked: {
                        sofaScene.sofaPythonInteractor.call("displayInteractor", "setShow", "capsule", checkedState);
                    }
                }
                CheckBox {
                    text: "Ligament"
                    partiallyCheckedEnabled: true
                    checkedState: Qt.Checked
                    onClicked: {
                        sofaScene.sofaPythonInteractor.call("displayInteractor", "setShow", "ligament", checkedState);
                    }
                }
                CheckBox {
                    text: "Environment"
                    checked: true
                    onClicked: sofaScene.setDataValue("@/environment.activated", checked);
                }
                CheckBox {
                    text: "Skin"
                    partiallyCheckedEnabled: true
                    checkedState: Qt.Checked
                    onClicked: {
                        sofaScene.sofaPythonInteractor.call("displayInteractor", "setShow", "skin", checkedState);
                    }
                }
                RowLayout {
                    Label { text: "opacity:" }
                    SpinBox {
                        id: skinOpacity
                        minimumValue: 0
                        maximumValue: 1
                        decimals: 1
                        stepSize: 0.1
                        value: settings.skinOpacity
                        onValueChanged: {
                            if (sofaScene.ready)
                                sofaScene.sofaPythonInteractor.call("displayInteractor", "setShowSkinOpacity", value);
                        }
                    }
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
        ClipPlane {
            property var unitValue: {"m":1., "dm":0.1, "cm":0.01, "mm": 0.001} // TODO make s.t. reusable and derived from c++
            property var unitValueNbDecimal: {"m":3, "dm":2, "cm":1, "mm": 0} // TODO check available units
            clipPlaneComponentPath: "/clipPlane"
            distanceMinMax: 2./unitValue[context.modelLengthUnit]
            distanceNbDecimals: unitValueNbDecimal[context.modelLengthUnit]
        }
    }
}
