#ifndef PIPER_QTARGETLOADER_H
#define PIPER_QTARGETLOADER_H

#include <string>

#include <QObject>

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

    void process(hbm::TargetList const& targetList);

signals:
    void joint(std::string const& name, std::string const& joint);

};

}

#endif // PIPER_QTARGETLOADER_H
