#include <QObject>
#include <QString>
#include <qstringlist.h>
#include <QUrl>
#include <bodyDimDB/BodyDimDB.h>
#include <memory>
#include "hbm/target.h"

namespace piper {
namespace BodyDimTargetGen {
/** @brief Body Dimension Personalizing.
 *
 * @author Thomas Dupeux @date 2015
 */
class BodyDimTargetGen : public QObject
{
    Q_OBJECT

public:
    BodyDimTargetGen();

    Q_PROPERTY(QString info READ info NOTIFY infoChanged)
    Q_INVOKABLE QStringList SubjectsName();
    Q_INVOKABLE QStringList variablesName();
    Q_INVOKABLE QVariant subjectHasVariable(QString subject, QString variable);
    Q_INVOKABLE QStringList equationsName(QString subject);
    Q_INVOKABLE size_t equationNBVariables(QString subject, QString equation);
    Q_INVOKABLE QVariant equationHasVariable(QString subject, QString equation, QString variable);
    Q_INVOKABLE QList<double > variableRange(QString subject, QString equation, QString variable);
    Q_INVOKABLE QString variableUnit(QString subject, QString equation, QString variable);


    

    QString info() const;
    
	Q_INVOKABLE void generateTarget(QString const& subjectType, QVariant const & use_percentile, QVariant const & isTransformAbsolute, QVariant const & isPosSeated, QString const& equationName, QStringList const& valuesNameVect, QVariant const& valuesQList, QVariant const& initialValuesQList );
    Q_INVOKABLE void cancelPreviousTargetGeneration();
    Q_INVOKABLE void loadDB(QUrl filename,bool silentSuccess=false);
  /*  Q_INVOKABLE void loadCtrlPtDest(QUrl filename);
    Q_INVOKABLE void loadCtrlPtNugget(QUrl filename);
	*/
public slots:
    void bodyDimTargetGen();

signals:
    void infoChanged();
    void modelChanged();
    void bodyDimDBChanged();


private:
    QString m_info;
    std::shared_ptr<BodyDimDB::BodyDimDB > _bodyDb;
    BodyDimDB::DataBaseReader _reader;
    std::map<std::string, double>* _lastTargetDimensionResult;
    QStringList _subjectsName;
    QStringList _variablesName;
    QStringList _equationsName;
    std::list<piper::hbm::AnthropometricLengthTarget> _oldTargetList;
};

}
} // namespace piper
