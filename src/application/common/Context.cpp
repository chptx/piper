#include "Context.h"

#include <QDebug>

#include "common/XMLValidationProcess.h"

namespace piper {

Context& Context::instance() {
    static Context context;
    return context;
}

Context::Context()
    : m_modelFile()
    , m_model()
{}

void Context::newModel(hbm::FE_FORMAT sourceFormat, const QUrl& sourceModelFile)
{

}

void Context::openModel(const QUrl& m)
{
    qDebug() << "Context::setModelFile: " << m;

    m_modelFile="";
    m_model.reset();

    m_modelFile=m;
    // validity check
    XMLValidationProcess xmllint(m_modelFile.toLocalFile());

    if (!xmllint.canBeStarted()) {
        qDebug() << "[WARNING] model file validity cannot be started";
        emit modelFileChanged();
        return;
    }

    if (!xmllint.isValid()) {
        qDebug() << "[ERROR] model file is not valid";
        emit modelFileChanged();
        return;
    }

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
