#include <QObject>
#include <QString>
#include <QUrl>
#include <bodyDimPers\BodyDimensionDataBase.h>
#include <memory>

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
    
	Q_INVOKABLE void doBodyDimPers(QString const& subjectType, QVariant const & use_percentile, QVariant const & isTransformAbsolute, QVariant const & isPosSeated, QString const& equationName, QStringList const& valuesNameVect, QVariant const& valuesQList, QVariant const& initialValuesQList );
    Q_INVOKABLE void loadDB(QUrl filename);
  /*  Q_INVOKABLE void loadCtrlPtDest(QUrl filename);
    Q_INVOKABLE void loadCtrlPtNugget(QUrl filename);
	*/
public slots:
    void bodyDimPers();

signals:
    void infoChanged();
    void modelChanged();


private:
    QString m_info;
    std::shared_ptr<BodyDimensionDataBase > _bodyDb;
	DataBaseReader _reader;

};

}
} // namespace piper
