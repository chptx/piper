#ifndef PIPER_METADATAQMLPROXY_H
#define PIPER_METADATAQMLPROXY_H

#ifdef WIN32
#	ifdef pipercommon_EXPORTS
#		define PIPERCOMMON_EXPORT __declspec( dllexport )
#	else
#		define PIPERCOMMON_EXPORT __declspec( dllimport )
#	endif
#else
#	define PIPERCOMMON_EXPORT
#endif

#include <QObject>
#include <QVector>
#include <QVariantList>

#include <hbm/Metadata.h>

namespace piper {

/** This class makes the glue between the GUI and the libhbm metadata.
 * It enables to retrieve and update some metadata from the gui.
 * @author Thomas Lemaire @date 2017
 */
class PIPERCOMMON_EXPORT MetadataQmlProxy : public QObject
{
    Q_OBJECT
    Q_PROPERTY(QVariantList gravity READ gravity WRITE setGravity NOTIFY metadataChanged)
public:
    MetadataQmlProxy();

    QVariantList gravity() const;
    void setGravity(QVariantList const& g);

signals:
    void metadataChanged();

private:
    hbm::Metadata* m_metadata;

};

}

#endif // PIPER_METADATAQMLPROXY_H
