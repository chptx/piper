#include "common/Context.h"
#include "hbm/Metadata.h"

#include <QObject>
#include <QString>

namespace piper {

/** @brief Check module.
 *
 * @author Thomas Lemaire @date 2014
 * \todo check for duplicated landmarks and entities (synonym)
 * \todo check for duplicated entities (part of)
 * \todo make highlight word case agnostic
 */
class Check : public QObject
{
    Q_OBJECT

public:
    Check();
    QString info() const;

public slots:
    void check(bool anatomicalFrameOption, bool verbose);
    void setDirty() {m_isDirty=true;}
    void highlight(QString word);

signals:
    void infoAppend(QString message);
    void infoChanged(QString message);

private:

    void doCheck(bool anatomicalFrameOption, bool verbose);
    /// publish info string in small chuck to work around a display bug
    void publishInfo(QString info);

    QString m_info;
    QString m_searchedWord;
    bool m_isDirty;

};


} // namespace piper
