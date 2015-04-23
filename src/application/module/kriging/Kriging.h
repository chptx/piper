#include <QObject>
#include <QString>
#include <QUrl>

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
    
    Q_INVOKABLE void doKriging();
    Q_INVOKABLE void loadCtrlPtSrc(QUrl filename);
    Q_INVOKABLE void loadCtrlPtDest(QUrl filename);
    Q_INVOKABLE void loadCtrlPtNugget(QUrl filename);

public slots:
    void kriging();

signals:
    void infoChanged();
    void modelChanged();


private:
    QString m_info;

};

}
} // namespace piper
