#include "batch_sofaPositioning.h"

#include <sofa/helper/system/FileRepository.h>
#include <sofa/simulation/common/Simulation.h>
#include <sofa/simulation/common/Node.h>

#include <SofaPython/PythonScriptControllerHelper.h>
#include <SofaPiper/tools.h>

#include <ostream>

namespace piper {

// TODO error management
// TODO log management
void physPosiDeform(Project & project, hbm::TargetList const& target)
{
    std::string scenePath;

    std::cerr << "Loading prepare..." << std::endl;
    sofaPiper::setProject(project);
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

    // TODO if target cannot be added, ignore it and print a warning instead of a FATAL error
    for (hbm::FixedBoneTarget const& fixedBone : target.fixedBone)
        sofa::helper::PythonScriptController_callNoResult("fixedBonesInteractor", "setBoneFixed", fixedBone.bone, true);

    sofa::simulation::getSimulation()->unload(sofa::simulation::getSimulation()->GetRoot());
}

} // namespace piper
