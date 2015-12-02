#include <QObject>
#include <QString>
#include <QUrl>
#include <bodyDimDB\BodyDimDB.h>
#include <memory>

namespace piper {
namespace BodyDimTargetGen {
/** @brief Body Dimension Personalizing.
 *
 * @author Thomas Dupeux @date 2015
 */
class BodyDimTargetGen : public QObject
{
    Q_OBJECT
    Q_PROPERTY(QString info READ info NOTIFY infoChanged)

public:
    BodyDimTargetGen();

    QString info() const;
    
	Q_INVOKABLE void generateTarget(QString const& subjectType, QVariant const & use_percentile, QVariant const & isTransformAbsolute, QVariant const & isPosSeated, QString const& equationName, QStringList const& valuesNameVect, QVariant const& valuesQList, QVariant const& initialValuesQList );
    Q_INVOKABLE void loadDB(QUrl filename);
  /*  Q_INVOKABLE void loadCtrlPtDest(QUrl filename);
    Q_INVOKABLE void loadCtrlPtNugget(QUrl filename);
	*/
public slots:
    void bodyDimTargetGen();

signals:
    void infoChanged();
    void modelChanged();


private:
    QString m_info;
    std::shared_ptr<BodyDimDB::BodyDimDB > _bodyDb;
    BodyDimDB::DataBaseReader _reader;
    std::map<std::string, double>* _lastTargetDimensionResult;

};

}
} // namespace piper
