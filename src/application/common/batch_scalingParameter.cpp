#include "batch.h"

#include "logging.h"

#include "hbmscalingparameter/HbmScalingParameter.h"
#include "hbm/HumanBodyModel.h"

namespace piper {

// TODO error management
// TODO log management
    void definesTargetScalingParameter(piper::hbm::TargetList& target, std::string const&  parameter, double const& value) {
        piper::hbmscalingparameter::defineScalingParameterTarget(target, parameter, value);
    }
    
    void definesTargetScalingParameterVector(piper::hbm::TargetList& target, std::string const&  parameter, std::vector<double> const& value) {
        piper::hbmscalingparameter::defineScalingParameterTarget(target, parameter, value);
    }

    void applyTargetScalingParameter(piper::Project & model, piper::hbm::TargetList const& target) {
        piper::hbmscalingparameter::applyScalingParameterTarget(model.model(), target);
    }

} // namespace piper
