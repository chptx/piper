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

/// \name Modules specific functions
/// \{

/** This function applies the physics based positioning deformation to \a model using \a target
 * \ingroup piper_app
 */
PIPERCOMMON_EXPORT void physPosiDeform(piper::Project & model, piper::hbm::TargetList const& target);

/** This function defines scaling parameter value (\a value) for \a parametername in \a target.
* \ingroup piper_app
*/
PIPERCOMMON_EXPORT void definesTargetScalingParameter(piper::hbm::TargetList& target, std::string const&  parameter, double const& value);


/** This function defines scaling parameter vector of values (\a value) for \a parametername in \a target.
 * \ingroup piper_app
 */
PIPERCOMMON_EXPORT void definesTargetScalingParameterVector(piper::hbm::TargetList& target, std::string const&  parameter, std::vector<double> const& value);

/** This function defines scaling parameter value defined in \a target to \a model.
 * \ingroup piper_app
 */
PIPERCOMMON_EXPORT void applyTargetScalingParameter(piper::Project & model, piper::hbm::TargetList const& target);


/** This function defines reads the contourCL.xml file and populates the contourCL datastructs
 * \ingroup piper_app
 */
PIPERCOMMON_EXPORT void readContourCL(piper::hbm::FEModel& c_fem, piper::hbm::Metadata& c_meta);

/** This function import Simplified Scalable Model from \a filepath in the \a project 
* \ingroup piper_app
*/
PIPERCOMMON_EXPORT void importSimplifiedScalableModel(piper::Project & project, std::string const& filepath);

/** This function applies anthropometric dimension target and landmark targets in \a target to model \a project
 * \a useKrigingWIntermediates: set true if intermediates target skin and bones are used for transformation.
* \ingroup piper_app
*/
PIPERCOMMON_EXPORT void applyScalingTarget(piper::Project & project, piper::hbm::TargetList const& target, bool const& useKrigingWIntermediates=true);
/// \}

}

#endif // PIPER_BATCH_SOFAPOSITIONING_H
