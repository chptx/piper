#include <QObject>
#include <QString>
#include <qlistwidget.h>


namespace piper {

/** @brief Display module.
 *
 * @author Thomas Dupeux @date 2015
 */
class SofaDisplay : public QObject
{
    Q_OBJECT

   

public:
    SofaDisplay();

    Q_INVOKABLE QStringList  SofaEntities(QObject* sofaScene);
    Q_INVOKABLE QStringList const elementTypes();
    Q_INVOKABLE void setSaveQualityPath(QObject* sofaScene,const QUrl& url);
    Q_INVOKABLE void setElementTypeActivated(QObject* sofaScene, const QString& elemType, const QVariant& state);
    Q_INVOKABLE void setItemActivated(QObject* sofaScene,QString const & item,QVariant const & state);
    Q_INVOKABLE void setItemProperty(QObject* sofaScene,QString const & item,QString const & property,QVariant const & value);
    Q_INVOKABLE void setQualityActivated(QObject* sofaScene,QVariant const & state);
    Q_INVOKABLE void setQualityLightActivated(QObject* sofaScene,QVariant const & state);
    Q_INVOKABLE void setQualityAlphaActivated(QObject* sofaScene,QVariant const & state);
    Q_INVOKABLE void setElementDisplayActivated(QObject* sofaScene,QVariant const & state);
    Q_INVOKABLE void setEdgesActivated(QObject* sofaScene,QVariant const & state);
    Q_INVOKABLE void setWriteToFileActivated(QObject* sofaScene,QVariant const & state);
    Q_INVOKABLE void setEntitiesActivated(QObject* sofaScene,QVariant const & state) ;
    Q_INVOKABLE void setFullModelActivated(QObject* sofaScene,QVariant const & state) ;
    Q_INVOKABLE void setModelAndEntityItemProperty(QObject* sofaScene,QString const & item,QString const & property,QVariant const & value);
    Q_INVOKABLE void setCtrlPtItemProperty(QObject* sofaScene,QString const & item,QString const & property,QVariant const & value);
    Q_INVOKABLE void reinitModelAndEntityItem(QObject* sofaScene,QString const & item);
    Q_INVOKABLE void reinitCtrlPtItem(QObject* sofaScene,QString const & item);
    Q_INVOKABLE void reinitItem(QObject* sofaScene,QString const & item);

    Q_INVOKABLE void setStepNeeded(QObject* sofaScene);
    Q_INVOKABLE void stepIfNeeded(QObject* sofaScene, QString const & component);

public slots:
  //  QString test(QObject* sofaScene);

signals:
    void testSig();

private:
    int itEntities;
    QStringList _sofaEntities;
    QStringList qelementTypes;

    bool setSofaComponentProperty(QObject* sofaScene,QString const& componentPath,QString const & property,QVariant const & state);
    bool getSofaComponentProperty(QObject* sofaScene,QString const& componentPath,QString const & property,QVariant & state);

    bool doReinitItem(QObject* sofaScene,QString const & componentPath);
    std::map<std::string, bool> componentsNeedingSofaStep;

    bool isSceneLoaded(QObject* sofaScene);
};


} // namespace piper
