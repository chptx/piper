#include "Context.h"

#include <QDebug>
#include <QFileInfo>
#include <QFuture>
#include <QtConcurrent/QtConcurrent>

#include "BatchEngine.h"
#include "XMLValidationProcess.h"

namespace piper {

using namespace hbm;

Context& Context::instance() {
    static Context context;
    return context;
}

Context::Context()
    : m_isBusy(false)
    , m_modelFile()
    , m_model()
{
    connect(&m_modelOperationWatcher, SIGNAL(started()),
            SLOT(onModelOperationStarted()));
    connect(&m_modelOperationWatcher, SIGNAL(finished()),
            SLOT(onModelOperationFinished()));
}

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

void Context::newModel(std::string const& sourceModelFile)
{
    m_modelFile="";
    // guess from extension in which format the sourceModel is
    QFileInfo sourceModelInfo(QString::fromStdString(sourceModelFile));
    QStringList LSDyna;
    LSDyna<<"dyn"<<"k";
    hbm::FE_FORMAT format=hbm::FE_FORMAT::UNDEFINED;
    if (LSDyna.contains(sourceModelInfo.suffix()))
        format=hbm::FE_FORMAT::LS_DYNA;
    else
        qDebug() << "Context::newModel: unknown extension: " << sourceModelInfo.suffix();

    if (BatchEngine::instance().isBatchMode())
        model().setSource(format, sourceModelFile);
    else
        m_modelOperationWatcher.setFuture( QtConcurrent::run(&m_model, (void (HumanBodyModel::*)(FE_FORMAT, std::string const&)) &HumanBodyModel::setSource, format, sourceModelFile ) );
}

void Context::openModel(std::string const& m)
{
    std::cout << "Context::openModel: " << m << std::endl;
    m_modelFile=QUrl::fromLocalFile(QString::fromStdString(m));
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
        qDebug() << xmllint.readAllStandardOutput();
        emit modelChanged();
        emit modelFileChanged();
        return;
    }

    if (BatchEngine::instance().isBatchMode())
        model().read(m);
    else
        m_modelOperationWatcher.setFuture( QtConcurrent::run(&m_model, &HumanBodyModel::read, m ) );
}

void Context::saveModel(std::string const& modelFile)
{
    m_modelFile=QString::fromStdString(modelFile);
    // TODO: save the model does not change the model, this we do emit modelChanged
    if (BatchEngine::instance().isBatchMode())
        model().write(modelFile);
    else
        m_modelOperationWatcher.setFuture( QtConcurrent::run(&m_model, &HumanBodyModel::write, modelFile ) );
}

QUrl Context::modelFile() const
{
    return m_modelFile;
}

hbm::HumanBodyModel& Context::model()
{
    return m_model;
}

void Context::onModelOperationStarted()
{
    setBusy(true);
}

void Context::onModelOperationFinished()
{
    setBusy(false);
    emit modelChanged();
    emit modelFileChanged();
}

}
