import QtQuick 2.0
import QtQuick.Controls 1.2
import QtQuick.Layouts 1.0

import piper.QTargetLoader 1.0
import Piper 1.0

ModuleToolWindow {
    id: root
    title: "Target"

    QTargetLoader {
        id: targetLoader
        property int nbTarget
        onStarted: { nbTarget=0; }
        onFixedBone: {
            var success = fixedBoneToolWindow.setBoneFixed(boneName);
            if (success) {
                context.logDebug("Fixed bone target added: "+boneName);
                ++nbTarget;
            }
            else
                context.logWarning("Fixed bone target failed: "+boneName);
        }
        onNewLandmarkTarget: {
            var success = landmarkToolWindow.addController(landmarkName, mask, value);
            if (success) {
                context.logDebug("Landmark target added: "+targetName);
                ++nbTarget;
            }
            else
                context.logWarning("Landmark target failed: "+targetName);
        }
        onNewJointTarget : {
            var success = jointToolWindow.addController(jointName, value);
            if (success) {
                context.logDebug("Joint target added: "+targetName);
                ++nbTarget;
            }
            else
                context.logWarning("Joint target failed: "+targetName);
        }
        onNewFrameToFrameTarget: {
            var controllerGui = frameToolWindow.addController(frameSource, frameTarget, isRelative, mask, value);
            if (null !== controllerGui) {
                context.logDebug("Frame target added: "+targetName);
                ++nbTarget;
            }
            else
                context.logWarning("Frame target failed: "+targetName);
        }
        onFinished: { context.logInfo("Loaded "+nbTarget+" targets"); }

    }

    Component.onCompleted: {
        adjustWindowSizeToContent();
        setCurrentWindowSizeFixed();
    }

    ColumnLayout {
        GroupBox {
            Layout.fillWidth: true
            title: "Create"
            GridLayout {
                width: parent.width
                columns: 2
                ExclusiveGroup {
                    id: targetTypeSelection
                }
                RadioButton {
                    id: targetUserDefined
                    text: "User defined targets"
                    checked: true
                    exclusiveGroup: targetTypeSelection
                }
                RadioButton {
                    id: targetAllLandmarks
                    text: "All Landmarks"
                    checked: false
                    exclusiveGroup: targetTypeSelection
                }
                RadioButton {
                    id: targetAllBones
                    text: "All bones position"
                    checked: false
                    exclusiveGroup: targetTypeSelection
                }

                //                                RadioButton {
                //                                    id: targetJointsAll
                //                                    text: "All joints"
                //                                    checked: false
                //                                }
                Button {
                    Layout.alignment: Qt.AlignRight
                    text: "Create"
                    tooltip: "Create target list over the current one"
                    onClicked: {
                        if (targetUserDefined.checked)
                            sofaScene.sofaPythonInteractor.call("targetInteractor", "createUserTargets")
                        else if (targetAllBones.checked)
                            sofaScene.sofaPythonInteractor.call("targetInteractor", "createAllBoneTargets")
                        else if (targetAllLandmarks.checked)
                            sofaScene.sofaPythonInteractor.call("targetInteractor", "createAllLandmarkTargets")
                        context.targetChanged();
                    }
                }
            }

        }
        TargetLoad {
            Layout.fillWidth: true
            targetLoader: targetLoader
        }
    }
}

