#include "generateRigid.h"

#include <sofa/defaulttype/Vec.h>
#include <sofa/helper/GenerateRigid.h>

#include "MeshPiper.h"

namespace piper {
namespace sofaTools {

std::vector<double> generateRigid(hbm::HumanBodyModel const& model, std::string const& entityName, double density)
{
    sofa::helper::io::MeshPiper mesh(model, entityName);
    sofa::helper::GenerateRigidInfo rigid;
    sofa::helper::generateRigid(rigid, &mesh, entityName,density);

    std::vector<double> result;
    result.push_back(rigid.mass);
    result.push_back(rigid.com[0]);
    result.push_back(rigid.com[1]);
    result.push_back(rigid.com[2]);
    result.push_back(rigid.inertia_diagonal[0]);
    result.push_back(rigid.inertia_diagonal[1]);
    result.push_back(rigid.inertia_diagonal[2]);
    result.push_back(rigid.inertia_rotation[0]);
    result.push_back(rigid.inertia_rotation[1]);
    result.push_back(rigid.inertia_rotation[2]);
    result.push_back(rigid.inertia_rotation[3]);
    return result;
}

}

}
