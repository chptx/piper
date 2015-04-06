#include "Context.h"

#include <QDebug>
#include <QFileInfo>
#include <QFuture>
#include <QtConcurrent/QtConcurrent>

#include "common/message.h"
#include "common/XMLValidationProcess.h"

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
    , m_logMessage()
    , m_logStream(&m_logMessage, QIODevice::Append)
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

void Context::clearLog()
{
    m_logMessage.clear();
    emit logMessageChanged();
}

void Context::newModel(const QList<QUrl>& rulesAndModelFile)
{
    m_modelFile="";
    if (rulesAndModelFile.size()!=2) {
        qDebug() << "Context::newModel: need rules and model file, given: " << rulesAndModelFile;
    }
    std::string rulesFile, modelFile;
    if (QFileInfo(rulesAndModelFile[0].toString()).suffix() == "xml") {
        rulesFile = rulesAndModelFile[0].toLocalFile().toStdString();
        modelFile = rulesAndModelFile[1].toLocalFile().toStdString();
    }
    else {
        rulesFile = rulesAndModelFile[1].toLocalFile().toStdString();
        modelFile = rulesAndModelFile[0].toLocalFile().toStdString();
    }

    Context::log() << START << "New model | rules: " << QString::fromStdString(rulesFile) << " | source: " << QString::fromStdString(modelFile) << lendl;

    m_modelOperationWatcher.setFuture( QtConcurrent::run(&m_model, (void (HumanBodyModel::*)(std::string const&, std::string const&)) &HumanBodyModel::setSource, rulesFile , modelFile ) );

//    // guess from extension in which format the sourceModel is
//    QFileInfo sourceModelInfo(rulesAndModelFile.toString());
//    QStringList LSDyna;
//    LSDyna<<"dyn"<<"k";
//    hbm::FE_FORMAT format=hbm::FE_FORMAT::UNDEFINED;
//    if (LSDyna.contains(sourceModelInfo.suffix()))
//        format=hbm::FE_FORMAT::LS_DYNA;
//    else
//        qDebug() << "Context::newModel: unknown extension: " << sourceModelInfo.suffix();

//    m_modelOperationWatcher.setFuture( QtConcurrent::run(&m_model, (void (HumanBodyModel::*)(FE_FORMAT, std::string const&)) &HumanBodyModel::setSource, format, rulesAndModelFile.toLocalFile().toStdString() ) );
}

void Context::openModel(const QUrl& m)
{
    Context::log() << START << "Open model: " << m.path() << lendl;

    m_modelFile=m;
    // validity check
    XMLValidationProcess xmllint(m_modelFile.toLocalFile());

    if (!xmllint.canBeStarted()) {
        Context::log() << WARNING << "model file validity cannot be started" << lendl;
    }
    else if (!xmllint.isValid()) {
        Context::log() << ERROR << "model file is not valid";
        emit modelChanged();
        emit modelFileChanged();
        return;
    }

    m_modelOperationWatcher.setFuture( QtConcurrent::run(&m_model, &HumanBodyModel::read, m_modelFile.toLocalFile().toStdString() ) );
}

void Context::saveModel(const QUrl& modelFile)
{
    Context::log() << START << "Save model: " << modelFile.path() << lendl;
    m_modelFile=modelFile;
    // TODO: save the model does not change the model, this we do emit modelChanged
    m_modelOperationWatcher.setFuture( QtConcurrent::run(&m_model, &HumanBodyModel::write, m_modelFile.toLocalFile().toStdString() ) );
}

void Context::exportModel(const QUrl& modelDirectory)
{
    Context::log() << START << "Export model in: " << modelDirectory.path() << lendl;
	m_modelOperationWatcher.setFuture( QtConcurrent::run(&m_model, &HumanBodyModel::exportModel, modelDirectory.toLocalFile().toStdString() ) );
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
    Context::log() << DONE << lendl;
    emit modelChanged();
}

}
