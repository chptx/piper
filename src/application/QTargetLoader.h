#ifndef PIPER_QTARGETLOADER_H
#define PIPER_QTARGETLOADER_H

#include <string>

#include <QObject>
#include <QString>
#include <QVariantList>

#include <hbm/target.h>

namespace piper {

/** Target loader that sends Qt signals to create targets from a target list
 *
 * @sa piper::hbm::TargetList
 * @author Thomas Lemaire @date 2015
 */
class QTargetLoader : public QObject
{
    Q_OBJECT
public:

    /// \todo get the correct targetList by name
    void process(std::string const& targetListName);

    Q_INVOKABLE void process(QString targetListName) {process(targetListName.toStdString());}

    void process(hbm::TargetList const& targetList);

signals:
    void fixedBone(QString boneName);
    void newJointTarget(QString targetName, QString jointName);
    void jointTargetValue(QString jointName, unsigned int dofIndex, double value);
    void newFrameToFrameTarget(QString targetName, QString frameSource, QString frameTarget, QVariantList mask);
    void frameToFrameTargetValue(QString targetName, unsigned int dofIndex, double value);
    void finished();

};

}

#endif // PIPER_QTARGETLOADER_H
