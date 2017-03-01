import QtQuick 2.0
import QtQuick.Controls 1.2
import QtQuick.Layouts 1.0

import piper.QTargetLoader 1.0
import Piper 1.0

ModuleToolWindow {
    id: root
    title: "Target"

    property QTargetLoader targetLoader: QTargetLoader {
        id: sofaDeformationTargetLoader
        property int nbTargets
        onStarted: { nbTargets=0; }
        onFixedBone:
        {
            var success = sofaScene.sofaPythonInteractor.call("fixedBonesInteractor", "setBoneFixed", boneName, true);
            if (success) {
                context.logDebug("Fixed bone target added: "+boneName);
                ++nbTargets;
            }
            else
                context.logWarning("Fixed bone target failed: "+boneName);
        }
        onNewLandmarkTarget :
        {
            var controllerCreated = sofaScene.sofaPythonInteractor.call("landmarkControllerInteractor", "addController", targetName, landmarkName, mask);
            if (controllerCreated) {
                var it=0;
                for (var i=0; i< mask.length; ++i)
                    if (mask[i]===1) {
                        sofaScene.sofaPythonInteractor.call("landmarkControllerInteractor", "setTarget", targetName, i, value[it]);
                        it+=1;
                    }
                sofaScene.sofaPythonInteractor.call("landmarkControllerInteractor", "setCompliance", targetName, 1./moduleParameter.PhysPosiDefo_targetDefaultStiffness);
                context.logDebug("Landmark target added: "+targetName);
                ++nbTargets;
            }
            else
                context.logWarning("Landmark target failed: "+targetName);
        }
        onNewJointTarget :
        {
            var controllerCreated = sofaScene.sofaPythonInteractor.call("jointControllerInteractor", "addJointController", jointName);
            if (controllerCreated) {
                var it=0;
                var mask = sofaScene.sofaPythonInteractor.call("jointControllerInteractor", "getMask", jointName);
                for (var i=0; i< mask.length; ++i)
                    if (mask[i]===1) {
                        sofaScene.sofaPythonInteractor.call("jointControllerInteractor", "setTarget", jointName, i, value[it]);                        
                        it+=1;
                    }
                sofaScene.sofaPythonInteractor.call("jointControllerInteractor", "setCompliance", jointName, 1./moduleParameter.PhysPosiDefo_targetDefaultStiffness);

                context.logDebug("Joint target added: "+targetName);
                ++nbTargets;
            }
            else
                context.logWarning("Joint target failed: "+targetName);
        }
        onNewFrameToFrameTarget :
        {
            var controllerCreated = sofaScene.sofaPythonInteractor.call("frameControllerInteractor", "addController", targetName, frameSource, frameTarget, isRelative, mask);
            if (controllerCreated) {
                var it=0;
                for (var i=0; i< mask.length; ++i)
                    if (mask[i]===1) {
                        sofaScene.sofaPythonInteractor.call("frameControllerInteractor", "setTarget", targetName, i, value[it]);
                        it+=1;
                    }
                sofaScene.sofaPythonInteractor.call("frameControllerInteractor", "setCompliance", targetName, 1./moduleParameter.PhysPosiDefo_targetDefaultStiffness);
                context.logDebug("Frame target added: "+targetName);
                ++nbTargets;
            }
            else
                context.logWarning("Frame target failed: "+targetName);
        }
        onFinished :
        {
            context.logInfo("Loaded "+nbTargets+" targets");
            errorValue.update();
        }
    }

    ColumnLayout {

        RowLayout {
            width: parent.width
            Button {
                Layout.fillWidth: true
                text:"Remove All"
                tooltip: "Remove all targets"
                onClicked: {
                    sofaScene.sofaPythonInteractor.call("fixedBonesInteractor", "setNoneFixed");
                    sofaScene.sofaPythonInteractor.call("landmarkControllerInteractor", "removeAllControllers");
                    sofaScene.sofaPythonInteractor.call("jointControllerInteractor", "removeAllControllers");
                    sofaScene.sofaPythonInteractor.call("frameControllerInteractor", "removeAllControllers");
                    context.logInfo("Removed all targets");
                    errorValue.text="N/A"
                }
            }
            TargetLoad {
                Layout.fillWidth: true
                targetLoader: sofaDeformationTargetLoader
            }
        }

        GridLayout {
            columns: 2
            Label {
                Layout.alignment: Qt.AlignRight
                text: "Target error:"
            }
            TextField {
                id: errorValue
                readOnly: true
                text: "N/A"
                function update() {
                    text = sofaScene.sofaPythonInteractor.call("targetInteractor", "getAllTargetsCumulatedError");
                }
                ToolTip {
                    visible: "N/A" !== errorValue.text
                    text: "Accumulated targets error in arbitrary unit"
                }
                ToolTip {
                    visible: "N/A" === errorValue.text
                    text: "Value available only with "
                }
                Connections {
                    target: sofaScene
                    onStepEnd : errorValue.update()
                    onReseted : errorValue.update()
                }
            }

            Label {
                Layout.alignment: Qt.AlignRight
                text: "Target stiffness:"
            }
            StiffnessInput {
                id: stiffness
                Layout.fillWidth: true
                onValueChanged: {
                    if (sofaScene.ready)
                        sofaScene.sofaPythonInteractor.call("targetInteractor", "setAllTargetsCompliance", 1./value);
                }
                Component.onCompleted: {
                    setValue(moduleParameter.PhysPosiDefo_targetDefaultStiffness);
                }
            }
        }

    }
    //TODO: remove all current targets

    Component.onCompleted: {
        adjustWindowSizeToContent();
        setCurrentWindowSizeFixed();
    }

}
