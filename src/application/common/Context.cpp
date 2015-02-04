#include "Context.h"

#include <QDebug>

namespace piper {

Context& Context::instance() {
    static Context context;
    return context;
}

Context::Context()
    : m_modelFile()
    , m_model()
{
}

void Context::setModelFile(const QUrl& m)
{
    qDebug() << "Context::setModelFile: " << m;

    m_modelFile="";
    m_model.reset();

    // TODO add validity check here
    m_modelFile=m;
    m_model.reset(new hbm::HumanBodyModel(m_modelFile.toLocalFile().toStdString()));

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
