#include "Info.h"

#include <QDebug>
#include <QTextStream>
#include <QDir>

#include <common/Context.h>

namespace piper {

Info::Info()
{
    connect(&Context::instance(), &Context::modelDirChanged, this, &Info::updateInfo);
    updateInfo();
}

QString Info::info() const
{
    return m_info;
}

void Info::updateInfo()
{
    m_info.clear();
    QTextStream out(&m_info, QIODevice::WriteOnly);
    if (Context::instance().modelDir().isEmpty()) {
        out << "No Model";
    }
    else {
        QDir modelDir(Context::instance().modelDir().toLocalFile());
        out << "Model: " << modelDir.canonicalPath() << endl;
        modelDir.cd("metadata");
        out << "Metadata: ";
        for(QString item : modelDir.entryList(QStringList("*.xml")))
            out << item << " ";
        out << endl;
    }
    emit infoChanged();
}

}
