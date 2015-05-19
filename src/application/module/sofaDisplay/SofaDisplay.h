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
    Q_INVOKABLE void setSaveQualityPath(QObject* sofaScene,const QUrl& url);
    Q_INVOKABLE QStringList const elementTypes();

  

    
public slots:
  //  QString test(QObject* sofaScene);

signals:
    void testSig();

private:
    int itEntities;
    QStringList _sofaEntities;
    QStringList qelementTypes;
};


} // namespace piper