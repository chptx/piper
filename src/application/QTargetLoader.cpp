#include "QTargetLoader.h"

#include <iostream>

#include "common/Context.h"

namespace piper {

void QTargetLoader::process(std::string const& /*targetListName*/)
{
    process(Context::instance().project().target());
}

void QTargetLoader::process(hbm::TargetList const& targetList)
{
    Context::instance().performAsynchronousOperation(std::bind(&QTargetLoader::_process, this, targetList), false, false, false, false, false);
}

void QTargetLoader::_process(hbm::TargetList const& targetList)
{
    started();
    // fixed bones
    for(hbm::FixedBoneTarget const& target : targetList.fixedBone)
        fixedBone(QString::fromStdString(target.bone));
    // landmarks
    for(hbm::LandmarkTarget const& target : targetList.landmark) {
        QVariantList mask;
        for (bool m : target.mask())
            mask.append((int)m);
        QVariantList value;
        for (std::size_t i = 0; i< target.mask().size(); ++i) {
            auto const& dof_val = target.value().find((unsigned int)i);
            if (dof_val != target.value().end())
                value.append(dof_val->second);
        }
        newLandmarkTarget(
                    QString::fromStdString(target.name()),
                    QString::fromStdString(target.landmark),
                    mask,
                    value);
    }
    // joint
    for(hbm::JointTarget const& target : targetList.joint) {
        QVariantList value;
        for (std::size_t i = 0; i< target.mask().size(); ++i) {
            auto const& dof_val = target.value().find((unsigned int)i);
            if (dof_val != target.value().end())
                value.append(dof_val->second);
        }
        newJointTarget(QString::fromStdString(target.name()), QString::fromStdString(target.joint), value);
    }
    // frame
    for(hbm::FrameToFrameTarget const& target : targetList.frameToFrame) {
        QVariantList mask;
        for (bool m : target.mask())
            mask.append((int)m);
        QVariantList value;
        for (std::size_t i = 0; i< target.mask().size(); ++i) {
            auto const& dof_val = target.value().find((unsigned int)i);
            if (dof_val != target.value().end())
                value.append(dof_val->second);
        }
        newFrameToFrameTarget(
                    QString::fromStdString(target.name()),
                    QString::fromStdString(target.frameSource),
                    QString::fromStdString(target.frameTarget),
                    target.isRelative,
                    mask,
                    value);
    }
    finished();
}

}
