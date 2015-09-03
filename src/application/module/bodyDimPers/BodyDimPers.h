#include <QObject>
#include <QString>
#include <QUrl>

namespace piper {
namespace BodyDimPers {
/** @brief Body Dimension Personalizing.
 *
 * @author Thomas Dupeux @date 2015
 */
class BodyDimPers : public QObject
{
    Q_OBJECT
    Q_PROPERTY(QString info READ info NOTIFY infoChanged)

public:
    BodyDimPers();

    QString info() const;
    
    Q_INVOKABLE void doBodyDimPers();
    Q_INVOKABLE void loadCtrlPtSrc(QUrl filename);
    Q_INVOKABLE void loadCtrlPtDest(QUrl filename);
    Q_INVOKABLE void loadCtrlPtNugget(QUrl filename);

public slots:
    void bodyDimPers();

signals:
    void infoChanged();
    void modelChanged();


private:
    QString m_info;

};

}
} // namespace piper
