#include "Context.h"

#include <QDebug>

namespace piper {

Context& Context::instance() {
    static Context context;
    return context;
}

Context::Context()
    : m_modelDir()
{
}

void Context::setModelDir(const QUrl& m)
{
    qDebug() << "Context::setModelDir: " << m;
    if (m!=m_modelDir) {
        m_modelDir=m;
        emit modelDirChanged();
    }
}

QUrl Context::modelDir() const
{
    return m_modelDir;
}

}
