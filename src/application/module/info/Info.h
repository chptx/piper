#include <QObject>
#include <QString>

namespace piper {

/** Context of the application
 *
 * @author Thomas Lemaire @date 2014
 */
class Info : public QObject
{
    Q_OBJECT
    Q_PROPERTY(QString info READ info NOTIFY infoChanged)

public:
    Info();

    QString info() const;

public slots:
    void updateInfo();

signals:
    void infoChanged();

private:
    QString m_info;

};


} // namespace piper
