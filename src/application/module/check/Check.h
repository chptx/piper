#include <QObject>
#include <QString>

#include "common/Context.h"
#include "hbm/Metadata.h"
//#include "hbm/Plane.h"
//#include "hbm/PlanePoint.h"
#include "hbm/Node.h"
//#include "hbm/NodeCoord.h"
#define PI 3.1415926535897932384626433832795

namespace piper {

/** @brief Info module.
 *
 * @author Thomas Lemaire @date 2014
 */
class Check : public QObject
{
    Q_OBJECT
    Q_PROPERTY(QString info READ info NOTIFY infoChanged)

public:
    Check();
		piper::hbm::Plane* m_plane;
    QString info() const;

public slots:
    void check();
    void setDirty() {m_isDirty=true;}

signals:
    void infoChanged();

private:
    QString m_info;
    bool m_isDirty;

};


} // namespace piper
