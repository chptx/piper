#include "Context.h"

#include <QDebug>

namespace piper {

Context& Context::instance() {
    static Context context;
    return context;
}

Context::Context()
    : m_modelFile()
    , m_model(NULL)
{
}

void Context::setModelFile(const QUrl& m)
{
    qDebug() << "Context::setModelFile: " << m;

    m_modelFile=m;


    if (m_model!=NULL)
        delete m_model;
    m_model = new hbm::HumanBodyModel(m_modelFile.toLocalFile().toStdString()); 

    emit modelFileChanged();
}

QUrl Context::modelFile() const
{
    return m_modelFile;
}

hbm::HumanBodyModel& Context::model()
{
    return *m_model;
}

}
