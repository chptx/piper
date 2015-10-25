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

#include <tinyxml/tinyxml2.h>

//#define BOOST_FILESYSTEM_NO_DEPRECATED
//#include <boost/algorithm/string.hpp>
//#include <boost/filesystem.hpp>

#include "version.h"
#include "hbm/Helper.h"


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
	std::string const& formatrulefile, std::string const& lengthUnit, std::string const& targetunit) {
	try {
		model->addModel(name, filename, formatrulefile, lengthUnit, targetunit);
		Context::log() << DONE << lendl;
    }
    catch (std::exception const& e) {
        Context::log() << ERRORMSG << e.what() << lendl;
    }
}

void wrap_EnvironementModel_del(hbm::EnvironmentModels *model, std::string const& name) {
	try {
		model->deleteEnvironmentModel(name);
		Context::log() << DONE << lendl;
	}
	catch (std::exception const& e) {
		Context::log() << ERRORMSG << e.what() << lendl;
	}
}
void wrap_HumanBodyModel_read(hbm::HumanBodyModel *model, std::string const& filename) {
	try {
		model->read(filename);
		//modelenv->read(filename, model->metadata().modelPath());
		Context::log() << DONE << lendl;
	}
	catch (std::exception const& e) {
		model->clear();
		Context::log() << ERRORMSG << e.what() << lendl;
	}
}

void wrap_HumanBodyModel_write(hbm::HumanBodyModel *model, std::string const& filename, hbm::EnvironmentModels *modelenv) {
	try {
		//std::cout << filename << std::endl;
		model->write(filename);
		//modelenv->writeEnvironmentModelMetadata(filename, model->metadata().modelPath());
		Context::log() << DONE << lendl;
	}
	catch (std::exception const& e) {
		Context::log() << ERRORMSG << e.what() << lendl;
	}
}
#endif

Context& Context::instance() {
    static Context context;
    return context;
}

Context::Context()
	: m_isBusyProject(false)
	, m_isBusyModel(false)
	, m_isBusyTarget(false)
	, m_isBusyEnv(false)
	, m_projectFile()
	, m_model()
    , m_logMessage()
    , m_logStream(&m_logMessage, QIODevice::Append)
{
    connect(&m_modelOperationWatcher, SIGNAL(started()),
		SLOT(onModelOperationStarted()));
    connect(&m_modelOperationWatcher, SIGNAL(finished()),
            SLOT(onModelOperationFinished()));
    connect(&m_targetOperationWatcher, SIGNAL(started()),
		SLOT(onTargetOperationStarted()));
    connect(&m_targetOperationWatcher, SIGNAL(finished()),
            SLOT(onTargetOperationFinished()));
	connect(&m_projectOperationWatcher, SIGNAL(started()),
		SLOT(onProjectOperationStarted()));
	connect(&m_projectOperationWatcher, SIGNAL(finished()),
		SLOT(onProjectOperationFinished()));
	connect(&m_envOperationWatcher, SIGNAL(started()),
		SLOT(onEnvOperationStarted()));
	connect(&m_envOperationWatcher, SIGNAL(finished()),
		SLOT(onEnvOperationFinished()));
}

bool Context::isBusy() const {
	return (m_isBusyProject | m_isBusyModel | m_isBusyTarget | m_isBusyEnv);
}

void Context::setBusyProject(bool busy)
{
	if (m_isBusyProject != busy) {
		m_isBusyProject = busy;
		emit isBusyChanged();
	}
}

void Context::setBusyModel(bool busy)
{
	if (m_isBusyModel != busy) {
		m_isBusyModel = busy;
		emit isBusyChanged();
	}
}

void Context::setBusyTarget(bool busy)
{
	if (m_isBusyTarget != busy) {
		m_isBusyTarget = busy;
		emit isBusyChanged();
	}
}

void Context::setBusyEnv(bool busy)
{
	if (m_isBusyEnv != busy) {
		m_isBusyEnv = busy;
		emit isBusyChanged();
	}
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

void Context::newEmptyProject()
{
	clearLog();
	Context::log() << START << "New Empty Project" << lendl;
	if (BatchEngine::instance().isBatchMode()) {
		clear();
	}
	else {
		m_projectOperationWatcher.setFuture(QtConcurrent::run(this, &Context::clear));
	}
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
	}
    else {
        void (*readWrapperPtr)(HumanBodyModel*, void (HumanBodyModel::*)(std::string const&), std::string const&)
                = &wrapClassMethodCall<HumanBodyModel, void (HumanBodyModel::*)(std::string const&), std::string const&>;
        m_modelOperationWatcher.setFuture( QtConcurrent::run(
                                               readWrapperPtr,
                                               &m_model, &HumanBodyModel::read, modelFile ) );

        // m_modelOperationWatcher.setFuture(QtConcurrent::run(&wrap_HumanBodyModel_read, &m_model, modelFile, &m_env));
// 		m_modelOperationWatcher.setFuture( QtConcurrent::run(&wrap_HumanBodyModel_read, &m_model, modelFile, &m_env  ) );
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
		model().write(modelFile);
		//environment().serializeXml(modelFile, model().metadata().modelPath());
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
		m_envOperationWatcher.setFuture(QtConcurrent::run(std::bind(&wrap_EnvironementModel_add, &m_env, name,
			envmodelFile, formatrulesFile, lengthUnit, model().metadata().lengthUnit())));
	}
}

void Context::deleteEnvModel(const QString& name) {
	Context::log() << START << "Delete enviroment model: " << name << lendl;
	deleteEnvModel(name.toStdString());
}

void Context::deleteEnvModel(std::string const& name) {
	if (BatchEngine::instance().isBatchMode())
		environment().deleteEnvironmentModel(name);
	else {
		m_envOperationWatcher.setFuture(QtConcurrent::run(&wrap_EnvironementModel_del, &m_env, name));
	}
}



//QUrl Context::modelFile() const
//{
//    return m_modelFile;
//}

QUrl Context::projectFile() const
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


void Context::onEnvOperationStarted()
{
    timing.start();
    setBusyEnv(true);
}

void Context::onModelOperationStarted()
{
	timing.start();
	setBusyModel(true);
}

void Context::onProjectOperationStarted()
{
	timing.start();
	setBusyProject(true);
}

void Context::onTargetOperationStarted()
{
	timing.start();
	setBusyTarget(true);
}

void Context::onModelOperationFinished()
{
    setBusyModel(false);
	//Context::log() << DONE << "model " << TIMING(timing.elapsed()) << lendl;
	if (!isBusy())
		checkRequired();
	modelChanged();
}

void Context::onProjectOperationFinished()
{
	setBusyProject(false);
	//Context::log() << DONE << "project " << TIMING(timing.elapsed()) << lendl;
	if (!isBusy())
		checkRequired();
	projectFileChanged();
	modelChanged();
	envChanged();
	targetChanged();
}

void Context::onEnvOperationFinished()
{
	setBusyEnv(false);
	//Context::log() << DONE << "project " << TIMING(timing.elapsed()) << lendl;
	if (!isBusy())
		checkRequired();
	envChanged();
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
	if (!validxml(targetFile, "target.dtd", "Target"))
		return;


    //m_modelOperationWatcher.setFuture( QtConcurrent::run(&wrap_TargetList_read, &m_target, targetFile ) ); // TODO: implement wrap_TargetList_read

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
    //m_modelOperationWatcher.setFuture( QtConcurrent::run(&wrap_TargetList_write, &m_target, targetFile ) ); // TODO: implement wrap_TargetList_write

}

void Context::onTargetOperationFinished()
{
    setBusyTarget(false);
	if (!isBusy())
		checkRequired();
	targetChanged();
}

void Context::clear()
{
	m_projectFile.clear();
	m_model.clear();
	m_env.clear();
	m_target.clear();
//	modelChanged();
//	projectFileChanged();
//	envChanged();
//	targetChanged();
}

void Context::readProject(std::string const& file)
{
	//m_projectFile = QUrl(QString::fromStdString(file));

	boost::filesystem::path filePath(file);
	std::string filepathabs = boost::filesystem::absolute(filePath).parent_path().string();


	tinyxml2::XMLDocument project;
	project.LoadFile(file.c_str());
	if (project.Error()) {
		clear();
		std::stringstream str;
		str << "[FAILED] Load project file: " << file << std::endl;
		if (project.ErrorName())	    str << project.ErrorName() << std::endl;
		if (project.GetErrorStr1())	str << project.GetErrorStr1() << std::endl;
		if (project.GetErrorStr2())	str << project.GetErrorStr2() << std::endl;
		throw std::runtime_error(str.str().c_str());
	}

	tinyxml2::XMLElement* element;

	// piper app version  which was used to write this file
	std::string version = project.FirstChildElement("piper")->Attribute("version");
	std::vector<std::string> tokens;
	boost::split(tokens, version, boost::is_any_of("."));

	// to be used internally, in parseXml() methods, if necessary
	unsigned int fileVersionMajor, fileVersionMinor;
	std::istringstream(tokens[0]) >> fileVersionMajor;
	std::istringstream(tokens[1]) >> fileVersionMinor;

	// hbm
	element = project.FirstChildElement("piper")->FirstChildElement("hbm");
	if (element != nullptr) {
		if (element->GetText() != nullptr)
			openModel(piper::hbm::absolutePath(element->GetText(), filepathabs));
	}
	else
		Context::log() << WARNING << "No Human Body Model in project  " << m_projectFile.path() << lendl;


	std::vector<std::vector<std::string>> v_env = m_env.read(file);
	for (std::vector<std::vector<std::string>>::const_iterator it = v_env.begin(); it != v_env.end(); ++it)
		addenvModel((*it)[0], (*it)[1], (*it)[2], (*it)[3]);

}

void Context::writeProject(std::string const& file)
{
	boost::filesystem::path filePath(file);
	std::string filepathabs = boost::filesystem::absolute(filePath).parent_path().string();

	// build tinyxml document
	tinyxml2::XMLDocument project;
	tinyxml2::XMLElement* element;

	project.InsertEndChild(project.NewDeclaration());
	project.InsertEndChild(project.NewUnknown("DOCTYPE piper SYSTEM \"piper.dtd\""));

	tinyxml2::XMLElement* xmlPiper = project.NewElement("piper");
	std::ostringstream version;
	version << PIPER_VERSION_MAJOR << "." << PIPER_VERSION_MINOR;
	xmlPiper->SetAttribute("version", version.str().c_str());
	project.InsertEndChild(xmlPiper);

	// model file
	std::string modelFile = filePath.stem().string() + ".pmd";
	element = project.NewElement("hbm");
	element->SetText(modelFile.c_str());
	xmlPiper->InsertEndChild(element);

	// environment models
	m_env.serializeXml(xmlPiper, filepathabs);

	// write tinyxml document
	project.SaveFile(file.c_str());
	if (project.Error()) {
		std::cerr << "[FAILED] Save model file: " << file << std::endl;
		if (project.ErrorName())    std::cerr << project.ErrorName() << std::endl;
		if (project.GetErrorStr1()) std::cerr << project.GetErrorStr1() << std::endl;
		if (project.GetErrorStr2()) std::cerr << project.GetErrorStr2() << std::endl;
	}

	// write hbm
	boost::filesystem::path modelFilePath = boost::filesystem::path(filepathabs) / boost::filesystem::path(modelFile);
	saveModel(modelFilePath.string());

}



}
