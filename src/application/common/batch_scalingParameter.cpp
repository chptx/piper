#include "batch.h"

#include "logging.h"

#include "hbmscalingparameter/HbmScalingParameter.h"
#include "hbm/HumanBodyModel.h"

namespace piper {

// TODO error management
// TODO log management
    void applyTargetScalingParameter(piper::Project & model, piper::hbm::TargetList const& target) {
        piper::hbmscalingparameter::applyScalingParameterTarget(model.model(), target);
    }

} // namespace piper
