#include "QTargetLoader.h"

#include <iostream>

#include "common/Context.h"

namespace piper {

void QTargetLoader::process(std::string const& targetListName)
{
    process(Context::instance().project().target());
}

void QTargetLoader::process(hbm::TargetList const& targetList)
{
    for(hbm::FixedBoneTarget const& target : targetList.fixedBone)
        fixedBone(QString::fromStdString(target.bone));
    for(hbm::JointTarget const& target : targetList.joint) {
        newJointTarget(QString::fromStdString(target.name()), QString::fromStdString(target.joint));
        for (auto const& value : target.value())
            jointTargetValue(
                        QString::fromStdString(target.joint),
                        value.first, value.second);
    }
    for(hbm::FrameToFrameTarget const& target : targetList.frameToFrame) {
        QVariantList mask;
        for (bool m : target.mask())
            mask.append(m);
        newFrameToFrameTarget(
                    QString::fromStdString(target.name()),
                    QString::fromStdString(target.frameSource),
                    QString::fromStdString(target.frameTarget),
                    mask);
        for (auto const& value : target.value())
            frameToFrameTargetValue(
                        QString::fromStdString(target.name()),
                        value.first, value.second);
    }
    finished();
}

}
