#include "batch_sofaPositioning.h"

#include <QtDebug>

#include <sofa/helper/system/FileRepository.h>
#include <sofa/simulation/common/Simulation.h>
#include <sofa/simulation/common/Node.h>
#include <sofa/core/objectmodel/GUIEvent.h>

#include <SofaPython/PythonScriptControllerHelper.h>
#include <SofaPiper/tools.h>

#include <ostream>

namespace piper {

// TODO error management
// TODO log management
void physPosiDeform(Project & project, hbm::TargetList const& target)
{
    sofaPiper::setProject(project);

    std::string scenePath;

    std::cerr << "Loading prepare..." << std::endl;
    scenePath = "scenePrepareDeforming.py";
    sofa::helper::system::DataRepository.findFile(scenePath);
    sofa::simulation::getSimulation()->load(scenePath.c_str());
    sofa::simulation::getSimulation()->init(sofa::simulation::getSimulation()->GetRoot().get());
//    sofa::simulation::getSimulation()->animate(sofa::simulation::getSimulation()->GetRoot().get());
    sofa::simulation::getSimulation()->unload(sofa::simulation::getSimulation()->GetRoot());

    std::cerr << "DONE" << std::endl;
    std::cerr << "Loading positioning..." << std::endl;

    scenePath = "scenePositioning.py";
    sofa::helper::system::DataRepository.findFile(scenePath);
    sofa::simulation::getSimulation()->load(scenePath.c_str());
    sofa::simulation::getSimulation()->init(sofa::simulation::getSimulation()->GetRoot().get());

    std::cerr << "DONE" << std::endl;

    std::cerr << "Setting targets..." << std::endl;

    bool success;
    // TODO if target cannot be added, ignore it and print a warning instead of a FATAL error
    for (hbm::FixedBoneTarget const& fixedBone : target.fixedBone) {
        std::cerr << fixedBone.name() << std::endl;
        sofa::helper::PythonScriptController_call(nullptr, "fixedBonesInteractor", "setBoneFixed", fixedBone.bone, true);
    }

    for (hbm::JointTarget const& joint : target.joint) {
        std::cerr << joint.name() << std::endl;
        sofa::helper::PythonScriptController_call(&success, "jointControllerInteractor", "addJointController", joint.joint);
        if (!success) {
            std::cerr << "ignored " << joint.joint << std::endl;
            continue;
        }
        for (auto const& index_value : joint.value()) {
            sofa::helper::PythonScriptController_call(&success, "jointControllerInteractor", "setTarget", joint.joint, index_value.first, index_value.second);
            if (!success)
                qWarning() << "target ignored:" << index_value.first << index_value.second;
        }
    }
    std::cerr << "DONE" << std::endl;

    std::cerr << "Deformation..." << std::endl;
    std::size_t nb=0;
    sofa::helper::PythonScriptController_call(nullptr, "displayInteractor", "setShowAllNodes", false);
    sofa::helper::PythonScriptController_call(nullptr, "displayInteractor", "debug2");
    while (nb < 10) { // TODO better stop criteria
        qDebug() << nb;
        sofa::simulation::getSimulation()->animate(sofa::simulation::getSimulation()->GetRoot().get());
        sofa::helper::PythonScriptController_call(nullptr, "displayInteractor", "debug");
        ++nb;
    }
    std::cerr << "DONE" << std::endl;
    sofa::helper::PythonScriptController_call(nullptr, "displayInteractor", "debug2");

    std::cerr << "Update model..." << std::endl;
    // update model
    sofa::helper::PythonScriptController_call(nullptr, "displayInteractor", "setShowAllNodes", true);
    sofa::helper::PythonScriptController_call(nullptr, "displayInteractor", "debug2");
    sofa::simulation::getSimulation()->animate(sofa::simulation::getSimulation()->GetRoot().get());
    sofa::helper::PythonScriptController_call(nullptr, "displayInteractor", "debug2");
    sofa::core::objectmodel::GUIEvent exportFullModel("","exportFullModel","");
    sofa::simulation::getSimulation()->GetRoot()->propagateEvent(sofa::core::ExecParams::defaultInstance(), &exportFullModel);
    sofa::core::objectmodel::GUIEvent exportEntities("","exportEntities","");
    sofa::simulation::getSimulation()->GetRoot()->propagateEvent(sofa::core::ExecParams::defaultInstance(), &exportEntities);

    std::cerr << "DONE" << std::endl;

    std::cerr << "unloading" << std::endl;
    sofa::simulation::getSimulation()->unload(sofa::simulation::getSimulation()->GetRoot());


}

} // namespace piper
