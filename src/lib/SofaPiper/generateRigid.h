#ifndef PIPER_SOFAPIPER_GENERATERIGID_H
#define PIPER_SOFAPIPER_GENERATERIGID_H

#include <string>
#include <vector>

#include "initPlugin.h"

#include "hbm/HumanBodyModel.h"

namespace sofaPiper {

/** This method wrap the sofa::helper::generateRigid() function
 * It returns [mass, com_x, com_y, com_z, I_xx, I_xy, I_xz, I_yy, I_yz, I_zz]
 */
SOFA_SofaPiper_API std::vector<double> generateRigid(piper::hbm::HumanBodyModel const& model, std::string const& entityName, double density);

}

#endif
