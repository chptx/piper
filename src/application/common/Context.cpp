#include "Context.h"

#include <exception>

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

// explicit wrapping for HumanBodyModel::setSource because QtConcurrent::run does not support more than 5 parameters (6 required with the generic wrapClassMethodCall solution)
void wrap_HumanBodyModel_setSource(hbm::HumanBodyModel *model, std::string const& formatrulesFile, std::string const& modelrulesFile, std::string const& sourceModelFile, std::string const& lengthUnit) {
    try {
        model->setSource(formatrulesFile, modelrulesFile, sourceModelFile, lengthUnit);
		Context::log() << DONE << lendl;
    }
    catch (std::exception const& e) {
        model->clear();
        Context::log() << ERRORMSG << e.what() << lendl;
    }
}

#ifdef WIN32
void wrap_HumanBodyModel_read(hbm::HumanBodyModel *model, std::string const& filename, hbm::EnvironmentModels *modelenv) {
	try {
        model->read(filename);
		modelenv->read( filename, model->metadata());
        Context::log() << DONE << lendl;
    }
    catch (std::exception const& e) {
        model->clear();
        Context::log() << ERRORMSG << e.what() << lendl;
    }
}

void wrap_HumanBodyModel_write(hbm::HumanBodyModel *model, std::string const& filename, hbm::EnvironmentModels *modelenv) {
	try {
		model->write(filename);
		modelenv->writeEnvironmentModelMetadata( filename, model->metadata());
        Context::log() << DONE << lendl;
    }
    catch (std::exception const& e) {
        Context::log() << ERRORMSG << e.what() << lendl;
    }
}

void wrap_HumanBodyModel_exportModel(hbm::HumanBodyModel *model, std::string const& directory, std::vector<std::string> const& msg) {
	try {
		model->exportModel(directory, msg);
        Context::log() << DONE << lendl;
    }
    catch (std::exception const& e) {
        Context::log() << ERRORMSG << e.what() << lendl;
    }
}

void wrap_EnvironementModel_add(hbm::EnvironmentModels *model, std::string const& name, std::string const& filename,
	std::string const& formatrulefile, std::string const& lengthUnit) {
									
	try {
		model->addModel(name, filename, formatrulefile, lengthUnit);
        Context::log() << DONE << lendl;
    }
    catch (std::exception const& e) {
        Context::log() << ERRORMSG << e.what() << lendl;
    }
}
<<<<<<< HEAD
//void wrap_EnvironementModel_writemetadata(hbm::EnvironmentModels *model, std::string const& filename, Metadata const& metadata) {
//									
//	try {
//		model->writeEnvironmentModelMetadata( filename, metadata);
//        Context::log() << DONE << lendl;
//    }
//    catch (std::exception const& e) {
//        Context::log() << ERRORMSG << e.what() << lendl;
//    }
//}
#endif
=======

void wrap_HumanBodyModel_read(hbm::HumanBodyModel *model, std::string const& filename, hbm::EnvironmentModels *modelenv) {
	try {
		model->read(filename);
		modelenv->read(filename, model->metadata().modelPath());
		Context::log() << DONE << lendl;
	}
	catch (std::exception const& e) {
		model->clear();
		Context::log() << ERRORMSG << e.what() << lendl;
	}
}

void wrap_HumanBodyModel_write(hbm::HumanBodyModel *model, std::string const& filename, hbm::EnvironmentModels *modelenv) {
	try {
		model->write(filename);
		modelenv->writeEnvironmentModelMetadata(filename, model->metadata().modelPath());
		Context::log() << DONE << lendl;
	}
	catch (std::exception const& e) {
		Context::log() << ERRORMSG << e.what() << lendl;
	}
}
>>>>>>> [hbm] fix merge issue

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
            SLOT(onOperationStarted()));
    connect(&m_modelOperationWatcher, SIGNAL(finished()),
            SLOT(onModelOperationFinished()));
    connect(&m_targetOperationWatcher, SIGNAL(started()),
            SLOT(onOperationStarted()));
    connect(&m_targetOperationWatcher, SIGNAL(finished()),
            SLOT(onTargetOperationFinished()));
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
void Context::log(QString const& message) {
    piper::Context::log() << message << piper::lendl;
}
void Context::logSuccess(QString const& message) {
    piper::Context::log() << piper::SUCCESS;
    log(message);
}
void Context::logInfo(QString const& message) {
    piper::Context::log() << piper::INFO;
    log(message);
}
void Context::logStart(QString const& message) {
    piper::Context::log() << piper::START;
    log(message);
}
void Context::logDone(QString const& message) {
    piper::Context::log() << piper::DONE;
    log(message);
}
void Context::logWarning(QString const& message) {
    piper::Context::log() << piper::WARNING;
    log(message);
}
void Context::logError(QString const& message) {
    piper::Context::log() << piper::ERRORMSG;
    log(message);
}
void Context::logFailed(QString const& message) {
    piper::Context::log() << piper::FAILEDMSG;
    log(message);
}

bool Context::validxml(std::string const& file, std::string const& dtd, std::string const& msg) {
	// validity check of the format rules file
	XMLValidationProcess xmllint(QString::fromStdString(file), QString::fromStdString(dtd));
	if (!xmllint.canBeStarted()) {
		Context::log() << WARNING << QString::fromStdString(msg) << " file validity cannot be started" << lendl;
		return false;
	}
	else if (!xmllint.isValid()) {
		Context::log() << ERRORMSG << QString::fromStdString(msg) << " file is not valid" << lendl;
		Context::log() << xmllint.readAllStandardOutput() << lendl;
		emit modelChanged();
		return false;
	}
	return true;
}


void Context::newModel(const QUrl& formatRulesFile, const QUrl& modelRulesFile, const QUrl& sourceModelFile, QString lengthUnit)
{
    newModel(formatRulesFile.toLocalFile().toStdString(), modelRulesFile.toLocalFile().toStdString(), sourceModelFile.toLocalFile().toStdString(), lengthUnit.toStdString());
}


void Context::newModel(std::string const& formatrulesFile, std::string const& modelrulesFile, std::string const& sourceModelFile, std::string const& lengthUnit)
{
    m_modelFile = "";
    emit modelFileChanged();

	Context::log() << START << "New model | format rules: " << QString::fromStdString(formatrulesFile) <<
        " | model description: " << QString::fromStdString(modelrulesFile) <<
		" | source: " << QString::fromStdString(sourceModelFile) << lendl;

	// validity check of the format rules file
	if (!validxml(formatrulesFile, "FormatRules.dtd", "Format rule"))
		return;

	// validity check of the model rules file
	if (!validxml(modelrulesFile, "ModelRules.dtd", "Model description"))
		return;	
	
    if (BatchEngine::instance().isBatchMode()) {
        model().setSource(formatrulesFile, modelrulesFile, sourceModelFile, lengthUnit);
    }
    else {
//        void (*setSourceWrapperPtr)(piper::hbm::HumanBodyModel*, void (HumanBodyModel::*)(std::string const&, std::string const&, std::string const&, std::string const&), std::string const&, std::string const&, std::string const&, std::string const& );
//        m_modelOperationWatcher.setFuture( QtConcurrent::run(
//                                               setSourceWrapperPtr,
//                                               &m_model, (void (HumanBodyModel::*)(std::string const&, std::string const&, std::string const&, std::string const&)) &HumanBodyModel::setSource, formatrulesFile, modelrulesFile, sourceModelFile, lengthUnit ) );

        m_modelOperationWatcher.setFuture( QtConcurrent::run(&wrap_HumanBodyModel_setSource, &m_model, formatrulesFile, modelrulesFile , sourceModelFile, lengthUnit ) );
    }
}

void Context::openModel(std::string const& modelFile)
{
    m_modelFile=QUrl::fromLocalFile(QString::fromStdString(modelFile));
    emit modelFileChanged();
    Context::log() << START << "Open model: " << m_modelFile.path() << lendl;
    // validity check
	if (!validxml(modelFile, "piper.dtd", "Model"))
		return;


    if (BatchEngine::instance().isBatchMode()) {
        model().read(modelFile);
		environment().read(modelFile, model().metadata().modelPath());
	}
    else {
<<<<<<< HEAD

<<<<<<< HEAD
        void (*readWrapperPtr)(HumanBodyModel*, void (HumanBodyModel::*)(std::string const&), std::string const&)
                = &wrapClassMethodCall<HumanBodyModel, void (HumanBodyModel::*)(std::string const&), std::string const&>;
        m_modelOperationWatcher.setFuture( QtConcurrent::run(
                                               readWrapperPtr,
                                               &m_model, &HumanBodyModel::read, modelFile ) );

// 		m_modelOperationWatcher.setFuture( QtConcurrent::run(&wrap_HumanBodyModel_read, &m_model, modelFile, &m_env  ) );
=======
        //void (*readWrapperPtr)(HumanBodyModel*, void (HumanBodyModel::*)(std::string const&), std::string const&)
        //        = &wrapClassMethodCall<HumanBodyModel, void (HumanBodyModel::*)(std::string const&), std::string const&>;
        //m_modelOperationWatcher.setFuture( QtConcurrent::run(
        //                                       readWrapperPtr,
        //                                       &m_model, &HumanBodyModel::read, modelFile ) );
=======
>>>>>>> [hbm] environment model have its own FE format and length unit
		m_modelOperationWatcher.setFuture(QtConcurrent::run(&wrap_HumanBodyModel_read, &m_model, modelFile, &m_env));
>>>>>>> [hbm] fix merge issue
    }
}

void Context::saveModel(std::string const& modelFile)
{
    std::string _modelFile(modelFile);
    if (QFileInfo(QString::fromStdString(_modelFile)).suffix() != "pmd")
        _modelFile += ".pmd";

    m_modelFile=QUrl::fromLocalFile(QString::fromStdString(_modelFile));
    modelFileChanged();
    Context::log() << START << "Save model: " << m_modelFile.path() << " (+.vtu)" << lendl;
    // TODO: save the model does not change the model, this we do emit modelChanged
    if (BatchEngine::instance().isBatchMode()) {
        model().write(_modelFile);
		environment().writeEnvironmentModelMetadata( _modelFile, model().metadata().modelPath());
	}
    else {
        void (*writeWrapperPtr)(HumanBodyModel*, void (HumanBodyModel::*)(std::string const&), std::string const&)
                = &wrapClassMethodCall<HumanBodyModel, void (HumanBodyModel::*)(std::string const&), std::string const&>;
        m_modelOperationWatcher.setFuture( QtConcurrent::run(
                                               writeWrapperPtr,
                                               &m_model, &HumanBodyModel::write, modelFile ) );

// 		m_modelOperationWatcher.setFuture( QtConcurrent::run(&wrap_HumanBodyModel_write, &m_model, modelFile, &m_env ) );

    }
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
    void (*exportWrapperPtr)(HumanBodyModel*, void (HumanBodyModel::*)(std::string const&, std::vector<std::string> const&), std::string const&, std::vector<std::string> const&)
            = &wrapClassMethodCall<HumanBodyModel, void (HumanBodyModel::*)(std::string const&, std::vector<std::string> const&), std::string const&, std::vector<std::string> const&>;
    m_modelOperationWatcher.setFuture( QtConcurrent::run(
                                           exportWrapperPtr,
                                           &m_model, &HumanBodyModel::exportModel, modelDirectory.toLocalFile().toStdString(), msgversion ) );
}

void Context::addenvModel(const QString& name, const QUrl& envmodelFile, const QUrl& formatRulesFile, QString lengthUnit) {
	Context::log() << START << "Open enviroment model: " << envmodelFile.path() << lendl;
	addenvModel(name.toStdString(), envmodelFile.toLocalFile().toStdString(), formatRulesFile.toLocalFile().toStdString(), lengthUnit.toStdString());
}

void Context::addenvModel(std::string const& name, std::string const& envmodelFile, std::string const& formatrulesFile, std::string const& lengthUnit) {
	if (BatchEngine::instance().isBatchMode())
		environment().addModel(name, envmodelFile, formatrulesFile, lengthUnit, model().metadata().lengthUnit());
	else {
		//        void (*setSourceWrapperPtr)(piper::hbm::HumanBodyModel*, void (HumanBodyModel::*)(std::string const&, std::string const&, std::string const&, std::string const&), std::string const&, std::string const&, std::string const&, std::string const& );
		//        m_modelOperationWatcher.setFuture( QtConcurrent::run(
		//                                               setSourceWrapperPtr,
		//                                               &m_model, (void (HumanBodyModel::*)(std::string const&, std::string const&, std::string const&, std::string const&)) &HumanBodyModel::setSource, formatrulesFile, modelrulesFile, sourceModelFile, lengthUnit ) );
		m_modelOperationWatcher.setFuture(QtConcurrent::run(&wrap_EnvironementModel_add, &m_env, name,
			envmodelFile, formatrulesFile, lengthUnit));
	}
}

QUrl Context::modelFile() const
{
    return m_modelFile;
}

hbm::HumanBodyModel& Context::model()
{
    return m_model;
}

hbm::EnvironmentModels& Context::environment() {
	return m_env;
}


void Context::onModelOperationStarted()
{
    timing.start();
    setBusy(true);
}

void Context::onModelOperationFinished()
{
    setBusy(false);
    Context::log() << DONE << TIMING(timing.elapsed()) << lendl;
    modelChanged();
}

TargetList& Context::target()
{
    return m_target;
}

void Context::loadTarget(std::string const& targetFile)
{
    Context::log() << START << "Load target: " << QString::fromStdString(targetFile) << lendl;
    m_target.clear();

    // validity check
    XMLValidationProcess xmllint(QString::fromStdString(targetFile), "target.dtd");
    if (!xmllint.canBeStarted()) {
        Context::log() << WARNING << "Target file validity cannot be started" << lendl;
    }
    else if (!xmllint.isValid()) {
        Context::log() << ERRORMSG << "Target file is not valid" << lendl;
        Context::log() << xmllint.readAllStandardOutput() << lendl;
        emit modelChanged();
        return;
    }

    void (*readWrapperPtr)(TargetList*, void (TargetList::*)(std::string const&), std::string const&)
            = &wrapClassMethodCall<TargetList, void (TargetList::*)(std::string const&), std::string const&>;
    m_modelOperationWatcher.setFuture( QtConcurrent::run(
                                           readWrapperPtr,
                                           &m_target, &TargetList::read, targetFile ) );
}

void Context::saveTarget(std::string const& targetFile)
{
    Context::log() << START << "Save target: " << QString::fromStdString(targetFile) << lendl;

    void (*writeWrapperPtr)(TargetList*, void (TargetList::*)(std::string const&) const, std::string const&)
            = &wrapClassMethodCall<TargetList, void (TargetList::*)(std::string const&) const, std::string const&>;
    m_modelOperationWatcher.setFuture( QtConcurrent::run(
                                           writeWrapperPtr,
                                           &m_target, &TargetList::write, targetFile ) );
}

void Context::onTargetOperationFinished()
{
    setBusy(false);
    targetChanged();
}

}
