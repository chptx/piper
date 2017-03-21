#ifndef PIPER_HBM_SCALINGPARAMETER_H
#define PIPER_HBM_SCALINGPARAMETER_H

#include <string>
#include <vector>

#ifdef WIN32
#	ifdef HbmScalingParameter_EXPORTS
#		define HBMSCALINGPARAMETER_EXPORT __declspec( dllexport )
#	else
#		define HBMSCALINGPARAMETER_EXPORT __declspec( dllimport )
#	endif
#else
#	define HBMSCALINGPARAMETER_EXPORT
#endif

namespace piper
{
namespace hbm
{
    class TargetList;
    class HumanBodyModel;
}
namespace hbmscalingparameter
{
    HBMSCALINGPARAMETER_EXPORT void defineScalingParameterTarget(piper::hbm::TargetList& target, std::string const&  parameter, std::vector<double> const& value);
    HBMSCALINGPARAMETER_EXPORT void defineScalingParameterTarget(piper::hbm::TargetList& target, std::string const&  parameter, double const& value);
    HBMSCALINGPARAMETER_EXPORT void applyScalingParameterTarget(piper::hbm::HumanBodyModel& hbm, piper::hbm::TargetList const& target);
}
}

#endif
