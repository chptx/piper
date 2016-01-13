#include <QObject>
#include <QString>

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
