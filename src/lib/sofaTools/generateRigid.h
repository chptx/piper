#ifndef PIPER_SOFATOOLS_GENERATERIGID_H
#define PIPER_SOFATOOLS_GENERATERIGID_H

#include <string>
#include <vector>

#ifdef WIN32
#	ifdef sofaTools_EXPORTS
#		define SOFATOOLS_EXPORT __declspec( dllexport )
#	else
#		define SOFATOOLS_EXPORT __declspec( dllimport )
#	endif
#else
#	define SOFATOOLS_EXPORT
#endif

#include "hbm/HumanBodyModel.h"

namespace piper {
namespace sofaTools {

/** This method wrap the sofa::helper::generateRigid() function
 * It returns [mass, com_x, com_y, com_z, I_xx, I_xy, I_xz, I_yy, I_yz, I_zz]
 */
SOFATOOLS_EXPORT std::vector<double> generateRigid(hbm::HumanBodyModel const& model, std::string const& entityName, double density);

}

}

#endif
