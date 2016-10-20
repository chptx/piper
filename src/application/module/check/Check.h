#include <QObject>
#include <QString>

#include "common/Context.h"
#include "hbm/Metadata.h"

namespace piper {

/** @brief Check module.
 *
 * @author Thomas Lemaire @date 2014
 * \todo check for duplicated landmarks and entities (synonym)
 * \todo check for duplicated entities (part of)
 */
class Check : public QObject
{
    Q_OBJECT
    Q_PROPERTY(QString info READ info NOTIFY infoChanged)

public:
    Check();
    QString info() const;

public slots:
    void check(bool anatomicalFrameOption, bool verbose);
    void exportLandmarks(const QUrl &filename);
    void exportEntityNodes(const QUrl &directory);
    void setDirty() {m_isDirty=true;}
    void highlight(QString word);

signals:
    void infoChanged();

private:

    void doCheck(bool anatomicalFrameOption, bool verbose);

    QString m_rawInfo;
    QString m_info;
    QString m_searchedWord;
    bool m_isDirty;

};


} // namespace piper
