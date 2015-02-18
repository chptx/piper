#include "Context.h"

#include <QDebug>
#include <QFileInfo>

#include "common/XMLValidationProcess.h"

namespace piper {

Context& Context::instance() {
    static Context context;
    return context;
}

Context::Context()
    : m_isBusy(false)
    , m_modelFile()
    , m_model()
{}

void Context::setBusy(bool busy)
{
    if (m_isBusy!=busy) {
        m_isBusy=busy;
        emit isBusyChanged();
    }
}

QStringList Context::availableSourceFormat() const
{
    QStringList formats;
    for (size_t i=1; i<(size_t)hbm::FE_FORMAT::SIZE; ++i) // remove UNDEFINED
        formats << QString::fromStdString(hbm::FE_FORMAT_str[i]);
    return formats;
}

void Context::newModel(const QUrl& sourceModelFile)
{
    m_modelFile="";
    m_model.reset();
    // guess from extension in which format the sourceModel is
    QFileInfo sourceModelInfo(sourceModelFile.toString());
    QStringList LSDyna;
    LSDyna<<"dyn"<<"k";
    hbm::FE_FORMAT format=hbm::FE_FORMAT::UNDEFINED;
    if (LSDyna.contains(sourceModelInfo.suffix()))
        format=hbm::FE_FORMAT::LS_DYNA;
    else
        qDebug() << "Context::newModel: unknown extension: " << sourceModelInfo.suffix();

    m_model.reset(new hbm::HumanBodyModel(format, sourceModelFile.toLocalFile().toStdString()));
    emit modelChanged();
    emit modelFileChanged();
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
        emit modelChanged();
        emit modelFileChanged();
        return;
    }

    if (!xmllint.isValid()) {
        qDebug() << "[ERROR] model file is not valid";
        emit modelChanged();
        emit modelFileChanged();
        return;
    }

    m_model.reset(new hbm::HumanBodyModel(m_modelFile.toLocalFile().toStdString()));
    emit modelChanged();
    emit modelFileChanged();
}

void Context::saveModel(const QUrl& modelFile)
{
    model().write(modelFile.toLocalFile().toStdString());
    if (modelFile!=m_modelFile) {
        m_modelFile=modelFile;
        emit modelFileChanged();
    }
}

QUrl Context::modelFile() const
{
    return m_modelFile;
}

bool Context::hasModel()
{
    return (bool)m_model;
}

hbm::HumanBodyModel& Context::model()
{
    return *m_model;
}

}
