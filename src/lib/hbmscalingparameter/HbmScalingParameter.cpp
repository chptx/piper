#include "HbmScalingParameter.h"

#include "hbm/target.h"
#include "hbm/HumanBodyModel.h"

namespace piper
{
namespace hbmscalingparameter
{

    void defineScalingParameterTarget(piper::hbm::TargetList& target, std::string const&  parameter, double const& value) {
        std::vector<double> vvalue;
        vvalue.push_back(value);
        defineScalingParameterTarget(target, parameter, vvalue);
    }
    
    void defineScalingParameterTarget(piper::hbm::TargetList& target, std::string const&  parameter, std::vector<double> const& value) {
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

    void applyScalingParameterTarget(piper::hbm::HumanBodyModel& hbm, piper::hbm::TargetList const& target) {
        for (hbm::ScalingParameterTarget const& scalingParametertarget : target.scalingparameter) {
            if (hbm.metadata().hasHbmParameter(scalingParametertarget.name())) {
                piper::hbm::HbmParameter hbmmeta = hbm.metadata().hbmParameter(scalingParametertarget.name());
                std::string cursource = hbmmeta.source();
                piper::hbm::VId curFEparam = hbmmeta.FEparameters;
                for (piper::hbm::VId::const_iterator itt = curFEparam.begin(); itt != curFEparam.end(); ++itt) {
                    std::vector<double> values = hbm.fem().getFEModelParameter(*itt).get(cursource);
                    if (scalingParametertarget.value().size() == 1) {
                        for (std::vector<double>::iterator itv = values.begin(); itv != values.end(); ++itv) {
                            *itv *= scalingParametertarget.value()[0];
                        }
                    }
                    else if (scalingParametertarget.value().size() == values.size()) {
                        for (int n = 0; n < values.size(); n++)
                            values[n] *= scalingParametertarget.value()[n];
                    }
                    else {
                        std::stringstream str;
                        str << "ScalingParameter: " << scalingParametertarget.name() << ": number of scliang factors is not consistent with number of parameter values." << std::endl;
                        throw std::runtime_error(str.str().c_str());
                        return;
                    }
                    hbm.fem().setParametersValue(*itt, cursource, values);
                }
            }
            else {
                std::stringstream str;
                str << "ScalingParameter: " << scalingParametertarget.name() << ": not exists in metadata of the project." << std::endl;
                throw std::runtime_error(str.str().c_str());
                return;
            }
        }
    }


}
}
