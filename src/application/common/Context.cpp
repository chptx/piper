#include "Context.h"

#include <QDebug>
#include <QFileInfo>
#include <QFuture>
#include <QtConcurrent/QtConcurrent>

#include <sofa/simulation/graph/DAGSimulation.h>

#include "message.h"
#include "BatchEngine.h"
#include "XMLValidationProcess.h"

#include "version.h"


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

void Context::newModel(const QList<QUrl>& rulesAndSourceModelFile)
{
    m_modelFile="";
    if (rulesAndSourceModelFile.size()!=2) {
        qDebug() << "Context::newModel: need rules and model file, given: " << rulesAndSourceModelFile;
    }
    std::string rulesFile, sourceModelFile;
    if (QFileInfo(rulesAndSourceModelFile[0].toString()).suffix() == "xml") {
        rulesFile = rulesAndSourceModelFile[0].toLocalFile().toStdString();
        sourceModelFile = rulesAndSourceModelFile[1].toLocalFile().toStdString();
    }
    else {
        rulesFile = rulesAndSourceModelFile[1].toLocalFile().toStdString();
        sourceModelFile = rulesAndSourceModelFile[0].toLocalFile().toStdString();
    }

    Context::log() << START << "New model | rules: " << QString::fromStdString(rulesFile) << " | source: " << QString::fromStdString(sourceModelFile) << lendl;

	// validity check of the parsing rules file
    XMLValidationProcess xmllint(QString::fromStdString(rulesFile), "ParsingRules.dtd");

	if (!xmllint.canBeStarted()) {
        Context::log() << WARNING << "parser rule file validity cannot be started" << lendl;
    }
    else if (!xmllint.isValid()) {
        Context::log() << ERRORMSG << "parser rule file is not valid" << lendl;
        emit modelChanged();
        emit modelFileChanged();
        return;
    }

    m_modelOperationWatcher.setFuture( QtConcurrent::run(&m_model, (void (HumanBodyModel::*)(std::string const&, std::string const&)) &HumanBodyModel::setSource, rulesFile , sourceModelFile ) );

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

void Context::newModel(std::string const& rulesFile, std::string const& sourceModelFile)
{

	Context::log() << START << "New model | rules: " << QString::fromStdString(rulesFile) << " | source: " << QString::fromStdString(sourceModelFile) << lendl;

	// validity check of the parsing rules file
	XMLValidationProcess xmllint(QString::fromStdString(rulesFile), "ParsingRules.dtd");

	if (!xmllint.canBeStarted()) {
		Context::log() << WARNING << "parser rule file validity cannot be started" << lendl;
	}
	else if (!xmllint.isValid()) {
		Context::log() << ERRORMSG << "parser rule file is not valid" << lendl;
        emit modelChanged();
        emit modelFileChanged();
        return;
    }

    if (BatchEngine::instance().isBatchMode())
        model().setSource(rulesFile, sourceModelFile);
    else {
        m_modelOperationWatcher.setFuture( QtConcurrent::run(&m_model, (void (HumanBodyModel::*)(std::string const&, std::string const&)) &HumanBodyModel::setSource, rulesFile , sourceModelFile ) );
    }
}

void Context::openModel(std::string const& modelFile)
{
    m_modelFile=QUrl::fromLocalFile(QString::fromStdString(modelFile));
    modelFileChanged();
    Context::log() << START << "Open model: " << m_modelFile.path() << lendl;
    // validity check
    XMLValidationProcess xmllint(m_modelFile.toLocalFile());

    if (!xmllint.canBeStarted()) {
        Context::log() << WARNING << "model file validity cannot be started" << lendl;
    }
    else if (!xmllint.isValid()) {
        Context::log() << ERRORMSG << "model file is not valid" << lendl;
        emit modelChanged();
        emit modelFileChanged();
        return;
    }

    if (BatchEngine::instance().isBatchMode())
        model().read(modelFile);
    else
        m_modelOperationWatcher.setFuture( QtConcurrent::run(&m_model, &HumanBodyModel::read, modelFile ) );
}

void Context::saveModel(std::string const& modelFile)
{
    m_modelFile=QUrl::fromLocalFile(QString::fromStdString(modelFile));
    modelFileChanged();
    Context::log() << START << "Save model: " << m_modelFile.path() << lendl;
    // TODO: save the model does not change the model, this we do emit modelChanged
    if (BatchEngine::instance().isBatchMode())
        model().write(modelFile);
    else
        m_modelOperationWatcher.setFuture( QtConcurrent::run(&m_model, &HumanBodyModel::write, modelFile ) );
}

sofa::simulation::Simulation* Context::sofaSimulation()
{
    return sofa::simulation::graph::getSimulation();
}

void Context::exportModel(const QUrl& modelDirectory)
{
	//string message with piper version to add as comment in FE files
	std::vector<std::string> msgversion;
	msgversion.push_back(" This file was generated by:");
	msgversion.push_back("Piper application version "+ std::to_string(PIPER_VERSION_MAJOR) + "." + std::to_string(PIPER_VERSION_MINOR) );

    Context::log() << START << "Export model in: " << modelDirectory.path() << lendl;
	m_modelOperationWatcher.setFuture( QtConcurrent::run(&m_model, &HumanBodyModel::exportModel, modelDirectory.toLocalFile().toStdString(), msgversion ) );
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
    modelChanged();
}

}
