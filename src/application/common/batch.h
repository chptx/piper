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

#include <Project.h>

namespace piper {

/**
 * This function applies the physics based positioning deformation to \a model using \a target
 * \addtogroup batch Batch Mode API
 */
PIPERCOMMON_EXPORT void physPosiDeform(piper::Project & model, piper::hbm::TargetList const& target);

}

#endif // PIPER_BATCH_SOFAPOSITIONING_H
