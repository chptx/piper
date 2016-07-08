#include "QTargetLoader.h"

#include <iostream>

#include "common/Context.h"

namespace piper {

void QTargetLoader::process(std::string const& targetListName)
{
    process(Context::instance().project().getTarget(targetListName));
}

void QTargetLoader::process(hbm::TargetList const& targetList)
{
    started();
    for(hbm::FixedBoneTarget const& target : targetList.fixedBone)
        fixedBone(QString::fromStdString(target.bone));
    for(hbm::JointTarget const& target : targetList.joint) {
        QVariantList value;
        for (std::size_t i = 0; i< target.mask().size(); ++i) {
            auto const& dof_val = target.value().find(i);
            if (dof_val != target.value().end())
                value.append(dof_val->second);
            else
                value.append((double)0.); // value not used
        }
        newJointTarget(QString::fromStdString(target.name()), QString::fromStdString(target.joint), value);
    }
    for(hbm::FrameToFrameTarget const& target : targetList.frameToFrame) {
        QVariantList mask;
        for (bool m : target.mask())
            mask.append((int)m);
        QVariantList value;
        for (std::size_t i = 0; i< target.mask().size(); ++i) {
            auto const& dof_val = target.value().find(i);
            if (dof_val != target.value().end())
                value.append(dof_val->second);
            else
                value.append((double)0.); // value not used
        }
        newFrameToFrameTarget(
                    QString::fromStdString(target.name()),
                    QString::fromStdString(target.frameSource),
                    QString::fromStdString(target.frameTarget),
                    mask,
                    value);
    }
    finished();
}

}
