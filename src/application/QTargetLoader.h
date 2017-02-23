#ifndef PIPER_QTARGETLOADER_H
#define PIPER_QTARGETLOADER_H

#include <string>
#include <hbm/target.h>

#include <QObject>
#include <QString>
#include <QVariantList>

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

    Q_INVOKABLE void process(QString targetListName) { process(targetListName.toStdString()); }

    void process(hbm::TargetList const& targetList);

signals:
    void started();
    void fixedBone(QString boneName);
    void newLandmarkTarget(QString targetName, QString landmarkName, QVariantList mask, QVariantList value);
    void newJointTarget(QString targetName, QString jointName, QVariantList value);
    void newFrameToFrameTarget(QString targetName, QString frameSource, QString frameTarget, bool isRelative, QVariantList mask, QVariantList value);
    void finished();

private:
    void _process(hbm::TargetList const& targetList);

};

}

#endif // PIPER_QTARGETLOADER_H
