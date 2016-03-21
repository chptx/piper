#include "HbmScalingParameter.h"

#include "hbm/Metadata.h"
#include "hbm/target.h"

namespace piper
{
namespace hbmscalingparameter
{

    void defineScalingParameterTarget(piper::hbm::TargetList& target, std::string const&  parameter, double value) {
        std::vector<hbm::ScalingParameterTarget> newtargets;
        if (target.scalingparameter.size() > 0) {
            for (hbm::ScalingParameterTarget& ScalingParameter : target.scalingparameter) {
                bool spy = false;
                if (ScalingParameter.name() == parameter) {
                    spy = true;
                    ScalingParameter.setValue(value);
                }
                if (!spy) {// required to add a target
                    // add target
                    hbm::ScalingParameterTarget newtarget;
                    newtarget.setName(parameter);
                    newtarget.setValue(value);
                    newtargets.push_back(newtarget);
                }
            }
        }
        else {
            hbm::ScalingParameterTarget newtarget;
            newtarget.setName(parameter);
            newtarget.setValue(value);
            newtargets.push_back(newtarget);
        }
        if (newtargets.size() > 0) {
            for (hbm::ScalingParameterTarget& newtarget : newtargets)
                target.scalingparameter.push_back(newtarget);
        }
    }

    void applyScalingParameterTarget(piper::hbm::Metadata& metadata, piper::hbm::TargetList const& target) {
        for (hbm::ScalingParameterTarget const& scalingParameter : target.scalingparameter) {
            if (metadata.hasHbmParameter(scalingParameter.name()))
                metadata.hbmParameter(scalingParameter.name()).setScaleFactor(scalingParameter.value());
            else {
                std::stringstream str;
                str << "ScalingParameter: " << scalingParameter.name() << ": not exists in metadata of the project." << std::endl;
                throw std::runtime_error(str.str().c_str());
                return;
            }
        }
    }


}
}
