#ifndef PIPER_BATCH_SOFAPOSITIONING_H
#define PIPER_BATCH_SOFAPOSITIONING_H

#include <Project.h>

namespace piper {

/**
 * This function applies the physics based positioning deformation to \a model using \a target
 * \addtogroup batch Batch Mode API
 */
void physPosiDeform(piper::Project & model, piper::hbm::TargetList const& target);

}

#endif // PIPER_BATCH_SOFAPOSITIONING_H
