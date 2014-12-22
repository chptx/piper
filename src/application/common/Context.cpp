#include "Context.h"

#include <QDebug>

namespace piper {

Context& Context::instance() {
    static Context context;
    return context;
}

Context::Context()
    : m_modelFile()
{
}

void Context::setModelFile(const QUrl& m)
{
    qDebug() << "Context::setModelFile: " << m;
    if (m!=m_modelFile) {
        m_modelFile=m;
        emit modelFileChanged();
    }
}

QUrl Context::modelFile() const
{
    return m_modelFile;
}

}
