#include "generateRigid.h"

#pragma warning(push, 0)
#include <sofa/defaulttype/Vec.h>
#include <sofa/helper/GenerateRigid.h>
#pragma warning(pop)

#include "MeshPiper.h"

namespace sofaPiper {

std::vector<double> generateRigid(piper::hbm::HumanBodyModel const& model, std::string const& entityName, double density)
{
    sofa::helper::io::MeshPiper mesh(model, entityName);
    sofa::helper::GenerateRigidInfo rigid;
    sofa::helper::generateRigid(rigid, &mesh, entityName, density);

    std::vector<double> result;

    result.push_back(rigid.mass);
    std::size_t i,j; for (i=0;i<3;++i)
        result.push_back(rigid.com[i]);
    for (i=0;i<3;++i)
        result.push_back(rigid.inertia_diagonal[i]);
    for (i=0;i<4;++i)
        result.push_back(rigid.inertia_rotation[i]);
    for (i=0;i<3;++i)
        for (j=i;j<3;++j)
            result.push_back(rigid.inertia(i,j));

    return result;
}

}
