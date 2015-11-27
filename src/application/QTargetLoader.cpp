#include "QTargetLoader.h"

namespace piper {

void QTargetLoader::process(hbm::TargetList const& targetList)
{
    for(hbm::JointTarget const& target : targetList.joint)
        joint(target.name(), target.joint);
}

}
