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
            sofaScene.sofaPythonInteractor.call("fixedBonesInteractor", "setBoneFixed", boneName, true);
            ++nbTargets;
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
                ++nbTargets;
            }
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
                ++nbTargets;
            }
        }
        onNewFrameToFrameTarget :
        {
            var controllerCreated = sofaScene.sofaPythonInteractor.call("frameControllerInteractor", "addController", targetName, frameSource, frameTarget, mask);
            if (controllerCreated) {
                var it=0;
                for (var i=0; i< mask.length; ++i)
                    if (mask[i]===1) {
                        sofaScene.sofaPythonInteractor.call("frameControllerInteractor", "setTarget", targetName, i, value[it]);
                        it+=1;
                    }
                ++nbTargets;
            }
        }
        onFinished :
        {
            context.logInfo("Loaded "+nbTargets+" targets");
        }
    }

    TargetLoad {
        Layout.fillWidth: true
        targetLoader: sofaDeformationTargetLoader
    }
    //TODO: remove all current targets



}
