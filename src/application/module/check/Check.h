#include <QObject>
#include <QString>

#include "common/Context.h"
#include "hbm/Metadata.h"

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
    void exportLandmarks(QUrl filename);
    void setDirty() {m_isDirty=true;}
    void highlight(QString word);
    void executeOctaveScript(QUrl inputScriptPath, QUrl outputFilePath);
    void doExecuteOctaveScript(QUrl inputScriptPath, QUrl outputFilePath);

signals:
    void infoChanged();

private:
    QString m_rawInfo;
    QString m_info;
    QString m_searchedWord;
    bool m_isDirty;

};


} // namespace piper
