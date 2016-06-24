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
    Q_PROPERTY(QString highlightWord WRITE setHighlightWord)

public:
    Check();
    QString info() const;
    void setHighlightWord(QString word);

public slots:
    void check();
    void exportLandmarks(QUrl filename);
    void setDirty() {m_isDirty=true;}

signals:
    void infoChanged();

private:
    void highlight();

    QString m_rawInfo;
    QString m_info;
    QString m_highlightWord;
    bool m_isDirty;

};


} // namespace piper
