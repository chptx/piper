#include "batch.h"

#include <sofa/helper/system/FileRepository.h>
#include <sofa/simulation/common/Simulation.h>
#include <sofa/simulation/common/Node.h>
#include <sofa/core/objectmodel/GUIEvent.h>

#include <SofaPython/PythonScriptControllerHelper.h>
#include <SofaPiper/tools.h>

#include "logging.h"

namespace piper {

// TODO error management
// TODO log management
// TODO frameToFrame targets
void physPosiDeform(Project & project, hbm::TargetList const& target)
{
    sofaPiper::setProject(project);

    std::string scenePath;

    scenePath = "scenePrepareDeforming.py";
    sofa::helper::system::DataRepository.findFile(scenePath);
    sofa::simulation::getSimulation()->load(scenePath.c_str());
    sofa::simulation::getSimulation()->init(sofa::simulation::getSimulation()->GetRoot().get());
//    sofa::simulation::getSimulation()->animate(sofa::simulation::getSimulation()->GetRoot().get());
    sofa::simulation::getSimulation()->unload(sofa::simulation::getSimulation()->GetRoot());

    scenePath = "scenePositioning.py";
    sofa::helper::system::DataRepository.findFile(scenePath);
    sofa::simulation::getSimulation()->load(scenePath.c_str());
    sofa::simulation::getSimulation()->init(sofa::simulation::getSimulation()->GetRoot().get());

    bool success;
    unsigned int nbTargets=0;
    // TODO if target cannot be added, ignore it and print a warning instead of a FATAL error
    for (hbm::FixedBoneTarget const& fixedBone : target.fixedBone) {
        pDebug() << "Add target - FixedBone: " << fixedBone.name();
        sofa::helper::PythonScriptController_call(&success, "fixedBonesInteractor", "setBoneFixed", fixedBone.bone, true);
        if (!success)
            pWarning() << "Target ignored: " << fixedBone.name();
        else
            ++nbTargets;
    }

    for (hbm::JointTarget const& joint : target.joint) {
        pDebug() << "Add target - Joint: "<< joint.name();
        sofa::helper::PythonScriptController_call(&success, "jointControllerInteractor", "addJointController", joint.joint);
        if (!success) {
            pWarning() << "Target ignored: " << joint.name();
            continue;
        }
        for (auto const& index_value : joint.value()) {
            sofa::helper::PythonScriptController_call(&success, "jointControllerInteractor", "setTarget", joint.joint, index_value.first, index_value.second);
            if (!success)
                pWarning() << "Target value ignored: " << joint.name() << " - " << index_value.first << ":" << index_value.second;
        }
        ++nbTargets;
    }

//    for (hbm::FrameToFrameTarget const frameToFrame : target.frameToFrame) {
//        pDebug() << "Add target - FrameToFrame: "<< frameToFrame.name();
//        sofa::helper::PythonScriptController_call(&success, "frameControllerInteractor", "addController", frameToFrame.name(), frameToFrame.frameSource, frameToFrame.frameTarget, frameToFrame.mask());
//        if (!success) {
//            pWarning() << "Target ignored: " << frameToFrame.name();
//            continue;
//        }
//        for (auto const& index_value : frameToFrame.value()) {
//            sofa::helper::PythonScriptController_call(&success, "frameControllerInteractor", "setTarget", frameToFrame.name(), index_value.first, index_value.second);
//            if (!success)
//                pWarning() << "Target value ignored: " << frameToFrame.name() << " - " << index_value.first << ":" << index_value.second;
//        }
//        ++nbTargets;
//    }

    pInfo() << INFO << "Number of targets: " << nbTargets << "/" << target.size();

    pInfo() << START << "Deformation...";
    sofa::helper::PythonScriptController_call(nullptr, "simulationControlInteractor", "setAllNodesActivated", false);
sofa::helper::PythonScriptController_call(nullptr, "simulationControlInteractor", "setAutoStop", true);
    sofa::simulation::getSimulation()->GetRoot().get()->animate_.setValue(true);
    while (sofa::simulation::getSimulation()->GetRoot().get()->animate_.getValue()) {
        sofa::simulation::getSimulation()->animate(sofa::simulation::getSimulation()->GetRoot().get());
    }
    unsigned int nbIteration;
    sofa::helper::PythonScriptController_call(&nbIteration, "simulationControlInteractor", "getNbIteration");
    double velocity;
    sofa::helper::PythonScriptController_call(&velocity, "simulationControlInteractor", "getMaxCartesianVelocity");
    pInfo() << DONE << " - iterations: " << nbIteration << " - max dof velocity: " << velocity;

    // update model
    sofa::helper::PythonScriptController_call(nullptr, "simulationControlInteractor", "setAllNodesActivated", true);
    sofa::simulation::getSimulation()->animate(sofa::simulation::getSimulation()->GetRoot().get());
    sofa::core::objectmodel::GUIEvent exportFullModel("","exportFullModel","");
    sofa::simulation::getSimulation()->GetRoot()->propagateEvent(sofa::core::ExecParams::defaultInstance(), &exportFullModel);
    sofa::core::objectmodel::GUIEvent exportEntities("","exportEntities","");
    sofa::simulation::getSimulation()->GetRoot()->propagateEvent(sofa::core::ExecParams::defaultInstance(), &exportEntities);

    pInfo() << INFO << "Model updated";

    sofa::simulation::getSimulation()->unload(sofa::simulation::getSimulation()->GetRoot());
}

} // namespace piper
