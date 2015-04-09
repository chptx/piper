#ifndef PIPER_SOFATOOLS_GENERATERIGID_H
#define PIPER_SOFATOOLS_GENERATERIGID_H

#include <string>
#include <vector>

#include "hbm/HumanBodyModel.h"

namespace piper {
namespace sofaTools {

/**
 *
 */
std::vector<double> generateRigid(hbm::HumanBodyModel const& model, std::string const& entityName, double density);

}

}

#endif
