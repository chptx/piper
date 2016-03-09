#ifndef PIPER_HBM_SCALINGPARAMETER_H
#define PIPER_HBM_SCALINGPARAMETER_H

#include <string>
#include <vector>

namespace piper
{
namespace hbm
{
    class TargetList;
    class Metadata;
}
namespace hbmscalingparameter
{
    void defineScalingParameterTarget(piper::hbm::TargetList& target, std::string const&  parameter, double value);
    void applyScalingParameterTarget(piper::hbm::Metadata& metadata, piper::hbm::TargetList const& target);
}
}

#endif
