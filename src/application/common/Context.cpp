#include "Context.h"

#include <QDebug>
#include <QFileInfo>
#include <QFuture>
#include <QtConcurrent/QtConcurrent>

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

void Context::sendMessageToLog(QString const& message)
{
    m_logMessage.append(message);
    emit logMessageChanged();
}

void Context::sendMessageToLog(std::string const& message)
{
    sendMessageToLog(QString::fromStdString(message));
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

    std::cout << "Context::newModel: " << rulesFile << " " << modelFile << std::endl;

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
    qDebug() << "Context::openModel: " << m;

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

    m_modelOperationWatcher.setFuture( QtConcurrent::run(&m_model, &HumanBodyModel::read, m_modelFile.toLocalFile().toStdString() ) );
}

void Context::saveModel(const QUrl& modelFile)
{
    m_modelFile=modelFile;
    // TODO: save the model does not change the model, this we do emit modelChanged
    m_modelOperationWatcher.setFuture( QtConcurrent::run(&m_model, &HumanBodyModel::write, m_modelFile.toLocalFile().toStdString() ) );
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
