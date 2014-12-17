#include "Info.h"

#include <QDebug>
#include <QTextStream>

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
        out << "Model: " << Context::instance().modelDir().toString() << endl;
    }
    emit infoChanged();
}

}
