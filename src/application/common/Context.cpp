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
        }
        catch (std::exception const& e) {
            model->clear();
            Context::log() << ERRORMSG << e.what() << lendl;
        }
    }



    void wrap_EnvironementModel_addandScale(hbm::EnvironmentModels *model, std::string const& name, std::string const& filename,
        std::string const& formatrulefile, std::string const& lengthUnit, std::string const& targetunit) {
        try {
            model->addModel(name, filename, formatrulefile, lengthUnit, targetunit);
        }
        catch (std::exception const& e) {
            Context::log() << ERRORMSG << e.what() << lendl;
        }
    }

    void wrap_EnvironementModel_add(hbm::EnvironmentModels *model, std::string const& name, std::string const& filename,
        std::string const& formatrulefile, std::string const& lengthUnit) {
        try {
            model->addModel(name, filename, formatrulefile, lengthUnit);
        }
        catch (std::exception const& e) {
            Context::log() << ERRORMSG << e.what() << lendl;
        }
    }

    void wrap_EnvironementModel_del(hbm::EnvironmentModels *model, std::string const& name) {
        try {
            model->deleteEnvironmentModel(name);
        }
        catch (std::exception const& e) {
            Context::log() << ERRORMSG << e.what() << lendl;
        }
    }
    void wrap_HumanBodyModel_read(hbm::HumanBodyModel *model, std::string const& filename) {
        try {
            model->read(filename);
        }
        catch (std::exception const& e) {
            model->clear();
            Context::log() << ERRORMSG << e.what() << lendl;
        }
    }

    void wrap_HumanBodyModel_write(hbm::HumanBodyModel *model, std::string const& filename) {
        try {
            //std::cout << filename << std::endl;
            model->write(filename);
        }
        catch (std::exception const& e) {
            Context::log() << ERRORMSG << e.what() << lendl;
        }
    }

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
        , m_projectAction(true)
        , m_model()
		, m_model_orig()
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
        m_projectAction = true;
        clearLog();
        Context::log() << INFO << "New Empty Project" << lendl;
        clear();
        onProjectOperationFinished(); //ThomasD : replacing previous call to emit projectFileChanged() and emit checkrequired() since they are included in this call. however these are mandatory (at least the first for reloading bodydimdb) and should therefore be put back if onProjectOperationFinished is not the right thing to call here.
    }

    void Context::newModel(const QUrl& formatRulesFile, const QUrl& modelRulesFile, const QUrl& sourceModelFile, QString lengthUnit)
    {
        m_projectAction = false;
        newModel(formatRulesFile.toLocalFile().toStdString(), modelRulesFile.toLocalFile().toStdString(), sourceModelFile.toLocalFile().toStdString(), lengthUnit.toStdString());
    }


    void Context::newModel(std::string const& formatrulesFile, std::string const& modelrulesFile, std::string const& sourceModelFile, std::string const& lengthUnit)
    {
        m_projectAction = false;
        //m_modelFile = "";
        //emit modelFileChanged();
        m_projectAction = false;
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

            m_modelOperationWatcher.setFuture(QtConcurrent::run(&wrap_HumanBodyModel_setSource, &m_model, formatrulesFile, modelrulesFile, sourceModelFile, lengthUnit));
			// load the same as the original model
			m_modelOperationWatcher.setFuture(QtConcurrent::run(&wrap_HumanBodyModel_setSource, &m_model_orig, formatrulesFile, modelrulesFile, sourceModelFile, lengthUnit));
        }
    }

    void Context::openProject(std::string const& projectFile) {
        // TODO: check file existence
        m_projectAction = true;
        clear();
        m_projectFile = QUrl::fromLocalFile(QString::fromStdString(projectFile));
        Context::log() << START << "Open project: " << m_projectFile.path() << lendl;
        // validity check
        if (!validxml(projectFile, "piper.dtd", "Project"))
            return;

        if (BatchEngine::instance().isBatchMode()) {
            readProject(projectFile);
            onProjectOperationFinished();
        }
        else {
            m_projectOperationWatcher.setFuture(QtConcurrent::run(this, &Context::readProject, projectFile));
        }
    }

QString Context::modelLengthUnit()  {
   return QString::fromStdString(model().metadata().lengthUnit());
}

QString Context::bodyDimDBFileName(){
    return QString::fromStdString(_bodyDimDBFileName);
}
void Context::setBodyDimDBFileName(std::string filename){
    _bodyDimDBFileName = filename;
}

void Context::setModelProperties(std::string const& lengthUnit)
{
    try{
        model().metadata().setLengthUnit(lengthUnit);
    }
    catch (std::exception e){
        Context::log() << FAILEDMSG << "Cannot change length unit to " << QString::fromStdString(lengthUnit) <<" :  "<<e.what()<< lendl;
        return;
    }
    emit modelChanged();
    m_target.convertToUnit(units::strToLength.at(m_model.metadata().lengthUnit()));
    emit targetChanged();
    m_env.scaleEnvModels(m_model.metadata().lengthUnit());
    emit envChanged();
    Context::log() << INFO << "Changed lengthunit to " << QString::fromStdString(lengthUnit) << lendl;
}

    void Context::saveProject(std::string const& projectFile)
    {
        m_projectAction = true;
        std::string _projectFile(projectFile);
        if (QFileInfo(QString::fromStdString(_projectFile)).suffix() != "ppj")
            _projectFile += ".ppj";

        m_projectFile = QUrl::fromLocalFile(QString::fromStdString(_projectFile));
        projectFileChanged();
        Context::log() << START << "Save project: " << m_projectFile.path() << lendl;
        //emit projectFileChanged();
        std::cout << _projectFile << std::endl;

        if (BatchEngine::instance().isBatchMode()) {
            writeProject(_projectFile);
        }
        else {
            m_projectOperationWatcher.setFuture(QtConcurrent::run(this, &Context::writeProject, _projectFile));
        }
    }

    void Context::openModel(std::string const& modelFile, const bool projectAction)
    {
        m_projectAction = projectAction;
        QUrl _modelFile = QUrl::fromLocalFile(QString::fromStdString(modelFile));
        //emit modelFileChanged();
        if (m_projectAction)
            Context::log() << INFO << "Open model: " << _modelFile.path() << lendl;
        else
            Context::log() << START << "Open model: " << _modelFile.path() << lendl;

        // validity check
        if (!validxml(modelFile, "hbm.dtd", "Model"))
            return;


        if (BatchEngine::instance().isBatchMode()) {
			m_model.read(modelFile);
			m_model_orig.read(modelFile);
        }
        else {
            m_modelOperationWatcher.setFuture(QtConcurrent::run(&wrap_HumanBodyModel_read, &m_model, modelFile));
			m_modelOperationWatcher.setFuture(QtConcurrent::run(&wrap_HumanBodyModel_read, &m_model_orig, modelFile));
        }
    }

    void Context::saveModel(std::string const& modelFile, const bool projectAction)
    {
        m_projectAction = projectAction;
        std::string _modelFile(modelFile);
        if (QFileInfo(QString::fromStdString(_modelFile)).suffix() != "pmd")
            _modelFile += ".pmd";

        //modelFileChanged();
        if (m_projectAction)
            Context::log() << INFO << "Save model: " << QUrl::fromLocalFile(QString::fromStdString(_modelFile)).path() << " (+.vtu)" << lendl;
        else
            Context::log() << START << "Save model: " << QUrl::fromLocalFile(QString::fromStdString(_modelFile)).path() << " (+.vtu)" << lendl;

        // TODO: save the model does not change the model, this we do emit modelChanged
        if (BatchEngine::instance().isBatchMode()) {
            model().write(_modelFile);
            //environment().serializeXml(modelFile, model().metadata().modelPath());
        }
        else {
            m_modelOperationWatcher.setFuture(QtConcurrent::run(&wrap_HumanBodyModel_write, &m_model, _modelFile));
        }
    }

    sofa::simulation::Simulation* Context::sofaSimulation()
    {
        return sofa::simulation::graph::getSimulation();
    }

    void Context::exportModel(const QUrl& modelDirectory)
    {
        m_projectAction = false;
        //string message with piper version to add as comment in FE files
        std::vector<std::string> msgversion;
        msgversion.push_back(" This file was generated by:");
        msgversion.push_back("Piper application version " + std::to_string(PIPER_VERSION_MAJOR) + "." + std::to_string(PIPER_VERSION_MINOR));
        Context::log() << START << "Export model in: " << modelDirectory.path() << lendl;
        void(*exportWrapperPtr)(HumanBodyModel*, void (HumanBodyModel::*)(std::string const&, std::vector<std::string> const&), std::string const&, std::vector<std::string> const&)
            = &wrapClassMethodCall<HumanBodyModel, void (HumanBodyModel::*)(std::string const&, std::vector<std::string> const&), std::string const&, std::vector<std::string> const&>;
        m_modelOperationWatcher.setFuture(QtConcurrent::run(
            exportWrapperPtr,
            &m_model, &HumanBodyModel::exportModel, modelDirectory.toLocalFile().toStdString(), msgversion));
    }

    void Context::addenvModel(const QString& name, const QUrl& envmodelFile, const QUrl& formatRulesFile, QString lengthUnit, const bool projectAction) {
        m_projectAction = projectAction;
        addenvModel(name.toStdString(), envmodelFile.toLocalFile().toStdString(), formatRulesFile.toLocalFile().toStdString(), lengthUnit.toStdString(), m_projectAction);
    }

    void Context::addenvModel(std::string const& name, std::string const& envmodelFile, std::string const& formatrulesFile, std::string const& lengthUnit, const bool projectAction) {
        m_projectAction = projectAction;
        QUrl _envmodelFile = QUrl::fromLocalFile(QString::fromStdString(envmodelFile));
        if (m_projectAction)
            Context::log() << INFO << "Open environment model: " << _envmodelFile.path() << lendl;
        else
            Context::log() << START << "Open envirnoment model: " << _envmodelFile.path() << lendl;
        if (!m_projectAction) {
            if (BatchEngine::instance().isBatchMode())
                environment().addModel(name, envmodelFile, formatrulesFile, lengthUnit, model().metadata().lengthUnit());
            else {
                m_envOperationWatcher.setFuture(QtConcurrent::run(std::bind(&wrap_EnvironementModel_addandScale, &m_env, name,
                    envmodelFile, formatrulesFile, lengthUnit, model().metadata().lengthUnit())));
            }
        }
        else {
            if (BatchEngine::instance().isBatchMode())
                environment().addModel(name, envmodelFile, formatrulesFile, lengthUnit);
            else {
                m_envOperationWatcher.setFuture(QtConcurrent::run(std::bind(&wrap_EnvironementModel_add, &m_env, name,
                    envmodelFile, formatrulesFile, lengthUnit)));
            }
        }
    }

    void Context::deleteEnvModel(const QString& name) {
        m_projectAction = false; 
        deleteEnvModel(name.toStdString());
    }

    void Context::deleteEnvModel(std::string const& name) {
        m_projectAction = false;
        Context::log() << START << "Delete environment model: " << QString::fromStdString(name) << lendl;
        environment().deleteEnvironmentModel(name);
    }



    //QUrl Context::modelFile() const
    //{
    //    return m_modelFile;
    //}

    QUrl Context::projectFile() const
    {
        return m_projectFile;
    }

    hbm::HumanBodyModel& Context::model()
    {
        return m_model;
    }

	hbm::HumanBodyModel& Context::modelOriginal()
	{
		if (m_model_orig.empty()) return m_model;
		else return m_model_orig;

	}

	void Context::storeModelsState()
	{
		// do we need a custom copy constructor/operator= or will the defaults be sufficient? in theory the default should be ok, 
		// as there are no pointer-based member data in the hbm::HumanBodyModel and all the collections have proper operator= and copy constructors
		// but anyway, this corrupts the heap and does not work, what am I missing? TJ
		m_model_orig = m_model;
		std::cout << "in store model" << endl;
	}

	void Context::restoreModelsState()
	{
		// do we need a custom copy constructor/operator= or will the defaults be sufficient? in theory the default should be ok, 
		// as there are no pointer-based member data in the hbm::HumanBodyModel and all the collections have proper operator= and copy constructors
		// but anyway, this corrupts the heap and does not work, what am I missing? TJ
		m_model = m_model_orig;
		std::cout << "in restore model" << endl;
	}

    hbm::EnvironmentModels& Context::environment() {
        return m_env;
    }


    void Context::onEnvOperationStarted()
    {
        setBusyEnv(true);
    }

    void Context::onModelOperationStarted()
    {
        setBusyModel(true);
    }

    void Context::onProjectOperationStarted()
    {
        setBusyProject(true);
    }

    void Context::onTargetOperationStarted()
    {
        setBusyTarget(true);
    }

    void Context::onModelOperationFinished()
    {
        setBusyModel(false);
        operationAfterOperationsFinished();
        modelChanged();
    }

    void Context::onProjectOperationFinished()
    {
        setBusyProject(false);
        operationAfterOperationsFinished();
        projectFileChanged();
        modelChanged();
        envChanged();
        targetChanged();
    }

    void Context::onEnvOperationFinished()
    {
        setBusyEnv(false);
        operationAfterOperationsFinished();
        envChanged();
    }

    TargetList& Context::target()
    {
        return m_target;
    }

    void Context::loadTarget(std::string const& targetFile)
    {
        QUrl _targetFile = QUrl::fromLocalFile(QString::fromStdString(targetFile));
        Context::log() << START << "Load target: " << _targetFile.path() << lendl;
        m_target.clear();

        // validity check
        if (!validxml(targetFile, "target.dtd", "Target"))
            return;

        void(*readWrapperPtr)(TargetList*, void (TargetList::*)(std::string const&), std::string const&)
            = &wrapClassMethodCall<TargetList, void (TargetList::*)(std::string const&), std::string const&>;
        m_modelOperationWatcher.setFuture(QtConcurrent::run(
            readWrapperPtr,
            &m_target, &TargetList::read, targetFile));
    }

    void Context::saveTarget(std::string const& targetFile)
    {
        QUrl _targetFile = QUrl::fromLocalFile(QString::fromStdString(targetFile));
        Context::log() << START << "Save target: " << _targetFile.path() << lendl;

        void(*writeWrapperPtr)(TargetList*, void (TargetList::*)(std::string const&) const, std::string const&)
            = &wrapClassMethodCall<TargetList, void (TargetList::*)(std::string const&) const, std::string const&>;
        m_modelOperationWatcher.setFuture(QtConcurrent::run(
            writeWrapperPtr,
            &m_target, &TargetList::write, targetFile));
    }

    void Context::clearTarget()
    {
        size_t s = m_target.size();
        m_target.clear();
        Context::log() << INFO << "Clear " << s << " target(s)" << lendl;
        targetChanged();
        checkRequired();
    }

    void Context::onTargetOperationFinished()
    {
        m_target.convertToUnit(units::strToLength.at(m_model.metadata().lengthUnit()));
        setBusyTarget(false);
        operationAfterOperationsFinished();
        targetChanged();
    }

    void Context::clear()
    {
        _bodyDimDBFileName.clear();
        m_projectFile.clear();
        m_model.clear();
		m_model_orig.clear();
        m_env.clear();
        m_target.clear();
        //	modelChanged();
        //	projectFileChanged();
        //	envChanged();
        //	targetChanged();
    }

    void Context::readProject(std::string const& file)
    {
        m_projectAction = true;
        //m_projectFile = QUrl(QString::fromStdString(file));

        boost::filesystem::path filePath(file);
        std::string filepathabs = boost::filesystem::absolute(filePath).parent_path().string();


        tinyxml2::XMLDocument project;
        project.LoadFile(file.c_str());
        if (project.Error()) {
            clear();
            std::stringstream str;
            str << "[FAILED] Load project file: " << file << std::endl;
            if (project.ErrorName())    str << project.ErrorName() << std::endl;
            if (project.GetErrorStr1())	str << project.GetErrorStr1() << std::endl;
            if (project.GetErrorStr2())	str << project.GetErrorStr2() << std::endl;
            throw std::runtime_error(str.str().c_str());
        }

        tinyxml2::XMLElement* element;

        // piper app version  which was used to write this file
        std::string version = project.RootElement()->Attribute("version");
        std::vector<std::string> tokens;
        boost::split(tokens, version, boost::is_any_of("."));

        // to be used internally, in parseXml() methods, if necessary
        unsigned int fileVersionMajor, fileVersionMinor;
        std::istringstream(tokens[0]) >> fileVersionMajor;
        std::istringstream(tokens[1]) >> fileVersionMinor;

        // hbm
        element = project.RootElement()->FirstChildElement("hbm");
        if (element != nullptr) {
            if (element->GetText() != nullptr)
                openModel(piper::hbm::absolutePath(element->GetText(), filepathabs), m_projectAction);
        }
        else
            Context::log() << WARNING << "No Human Body Model in project  " << m_projectFile.path() << lendl;


        // todo: take care of format_rules delivered with piper app
        std::vector<std::vector<std::string>> v_env = m_env.read(file);
        for (std::vector<std::vector<std::string>>::const_iterator it = v_env.begin(); it != v_env.end(); ++it) {
            addenvModel((*it)[0], (*it)[1], (*it)[2], (*it)[3], m_projectAction);
        }

        //BodyDimDB 
        element = project.RootElement()->FirstChildElement("BodyDimDB");
        _bodyDimDBFileName = "";
        if (element != nullptr) {
            if (element->GetText() != nullptr)
                _bodyDimDBFileName = piper::hbm::absolutePath(element->GetText(), filepathabs);
        }
        

        // target
        m_target.parseXml(project.RootElement());
        m_target.convertToUnit(units::strToLength.at(model().metadata().lengthUnit()));

        // modules parameters
        m_moduleParameter.parseXml(project.RootElement());
    }

    void Context::writeProject(std::string const& file)
    {
        m_projectAction = true;
        boost::filesystem::path filePath(file);
        std::string filepathabs = boost::filesystem::absolute(filePath).parent_path().string();

        // build tinyxml document
        tinyxml2::XMLDocument project;
        tinyxml2::XMLElement* element;

        project.InsertEndChild(project.NewDeclaration());
        project.InsertEndChild(project.NewUnknown("DOCTYPE piper SYSTEM \"piper.dtd\""));

        tinyxml2::XMLElement* xmlPiper = project.NewElement("piper-project");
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
        // todo: take care of format_rules delivered with piper app
        m_env.serializeXml(xmlPiper, filepathabs);

        // targetList
        m_target.serializeXml(project.RootElement());

        // body dimension database
        element = project.NewElement("BodyDimDB");
        element->SetText( piper::hbm::relativePath(_bodyDimDBFileName, filepathabs).generic_string().c_str());
        xmlPiper->InsertEndChild(element);

        // modules parameters
        m_moduleParameter.serializeXml(project.RootElement());

        // write tinyxml document
        project.SaveFile(file.c_str());
        if (project.Error()) { // TODO: print error to log
            std::cerr << "[FAILED] Save model file: " << file << std::endl;
            if (project.ErrorName())    std::cerr << project.ErrorName() << std::endl;
            if (project.GetErrorStr1()) std::cerr << project.GetErrorStr1() << std::endl;
            if (project.GetErrorStr2()) std::cerr << project.GetErrorStr2() << std::endl;
        }

        // write hbm
        boost::filesystem::path modelFilePath = boost::filesystem::path(filepathabs) / boost::filesystem::path(modelFile);
        saveModel(modelFilePath.string(), m_projectAction);

    }

    void Context::operationAfterOperationsFinished() {
        if (!isBusy()) {
            Context::log() << DONE << lendl;
            checkRequired();

            // scale envirronment model
            if (m_env.getNumberenvironment() > 0){
                m_env.scaleEnvModels(model().metadata().lengthUnit());
            }

        }

    }

}
