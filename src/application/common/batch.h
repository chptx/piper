#ifndef PIPER_BATCH_SOFAPOSITIONING_H
#define PIPER_BATCH_SOFAPOSITIONING_H

#ifdef WIN32
#	ifdef pipercommon_EXPORTS
#		define PIPERCOMMON_EXPORT __declspec( dllexport )
#	else
#		define PIPERCOMMON_EXPORT __declspec( dllimport )
#	endif
#else
#	define PIPERCOMMON_EXPORT
#endif

#include "common/Project.h"

namespace piper {

/// \addtogroup batch Batch Mode API
/// \todo integrate also documentation for piper.hbm and other piper.app functionnalities, same for anatomDB
/// \{

/**
 * This function applies the physics based positioning deformation to \a model using \a target
 */
PIPERCOMMON_EXPORT void physPosiDeform(piper::Project & model, piper::hbm::TargetList const& target);

/**
* This function defines scaling parameter value (\a value) for \a parametername in \a target.
*/
PIPERCOMMON_EXPORT void definesTargetScalingParameter(piper::hbm::TargetList& target, std::string const&  parameter, double const value);

/**
* This function defines scaling parameter value defined in \a target to \a model.
*/
PIPERCOMMON_EXPORT void applyTargetScalingParameter(piper::Project & model, piper::hbm::TargetList const& target);


/**
* This function defines reads the contourCL.xml file and populates the contourCL datastructs
*/
PIPERCOMMON_EXPORT void readContourCL(piper::hbm::FEModel& c_fem, piper::hbm::Metadata& c_meta);


/// \}

}

#endif // PIPER_BATCH_SOFAPOSITIONING_H
