#include <QObject>
#include <QString>

namespace piper {
namespace kriging {
/** @brief Kriging module.
 *
 * @author Thomas Dupeux @date 2015
 */
class Kriging : public QObject
{
    Q_OBJECT
    Q_PROPERTY(QString info READ info NOTIFY infoChanged)

public:
    Kriging();

    QString info() const;

public slots:
    void kriging();

signals:
    void infoChanged();

private:
    QString m_info;

};

}
} // namespace piper
