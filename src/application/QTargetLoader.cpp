#include "QTargetLoader.h"

#include <iostream>

#include "common/Context.h"

namespace piper {

void QTargetLoader::process(std::string const& targetListName)
{
    process(Context::instance().target());
}

void QTargetLoader::process(hbm::TargetList const& targetList)
{
    for(hbm::FixedBoneTarget const& target : targetList.fixedBone)
        fixedBone(QString::fromStdString(target.bone));
    for(hbm::JointTarget const& target : targetList.joint) {
        newJointTarget(QString::fromStdString(target.joint));
        for (auto const& value : target.value())
            jointTargetValue(QString::fromStdString(target.joint), value.first, value.second);
    }
    finished();
}

}
