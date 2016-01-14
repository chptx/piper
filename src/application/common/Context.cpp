#include "Context.h"

#include <exception>

#include <QDebug>
#include <QFileInfo>
#include <QFuture>
#include <QtConcurrent/QtConcurrent>

//#include <sofa/simulation/graph/DAGSimulation.h>

#include "message.h"
#include "BatchEngine.h"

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
        : m_isBusy(false)
        , m_projectAction(true)
        , m_logStream(&m_logMessage, QIODevice::Append)
    {
        connect(&m_operationWatcher, &QFutureWatcher<void>::started,  this, &Context::setBusy);
        setOperationSignals(true, true, true);
    }

    bool Context::isBusy() const
    {
        return m_isBusy;
    }

    void Context::setOperationSignals(bool model, bool target, bool environment)
    {
        // disconect all
        disconnect(&m_operationWatcher, &QFutureWatcher<void>::finished, 0, 0);
        // internal method
        connect(&m_operationWatcher, &QFutureWatcher<void>::finished, this, &Context::onOperationWatcherFinished);
        // select correct signals
        if (model)
            connect(&m_operationWatcher, &QFutureWatcher<void>::finished, this, &Context::modelChanged);
        if (target)
            connect(&m_operationWatcher, &QFutureWatcher<void>::finished, this, &Context::targetChanged);
        if (environment)
            connect(&m_operationWatcher, &QFutureWatcher<void>::finished, this, &Context::envChanged);

        // keep this one at the end
        connect(&m_operationWatcher, &QFutureWatcher<void>::finished, this, &Context::operationFinished);

    }

    void Context::setBusy()
    {
        if (m_isBusy)
            return;
        m_isBusy = true;
        emit busyChanged();
    }
    void Context::setNotBusy()
    {
        if (!m_isBusy)
            return;
        m_isBusy = false;
        emit busyChanged();
    }

    QString Context::modelLengthUnit()  {
       return QString::fromStdString(project().model().metadata().lengthUnit());
    }

    void Context::clearProject()
    {
        m_project.clear();
        setProjectFile(QUrl());
        emit modelChanged();
        emit envChanged();
        emit targetChanged();
        emit operationFinished();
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

    void Context::newEmptyProject()
    {
        m_projectAction = true;
        clearLog();
        Context::log() << INFO << "New Empty Project" << lendl;
        clearProject();
    }

//    void Context::newModel(const QUrl& formatRulesFile, const QUrl& modelRulesFile, const QUrl& sourceModelFile, QString lengthUnit)
//    {
//        m_projectAction = false;
//        newModel(formatRulesFile.toLocalFile().toStdString(), modelRulesFile.toLocalFile().toStdString(), sourceModelFile.toLocalFile().toStdString(), lengthUnit.toStdString());
//    }


//    void Context::newModel(std::string const& formatrulesFile, std::string const& modelrulesFile, std::string const& sourceModelFile, std::string const& lengthUnit)
//    {
//        m_projectAction = false;
//        //m_modelFile = "";
//        //emit modelFileChanged();
//        m_projectAction = false;
//        Context::log() << START << "New model | format rules: " << QString::fromStdString(formatrulesFile) <<
//            " | model description: " << QString::fromStdString(modelrulesFile) <<
//            " | source: " << QString::fromStdString(sourceModelFile) << lendl;

//        // validity check of the format rules file
//        if (!validxml(formatrulesFile, "FormatRules.dtd", "Format rule"))
//            return;

//        // validity check of the model rules file
//        if (!validxml(modelrulesFile, "ModelRules.dtd", "Model description"))
//            return;

//        if (BatchEngine::instance().isBatchMode()) {
//            model().setSource(formatrulesFile, modelrulesFile, sourceModelFile, lengthUnit);
//        }
//        else {
//            //        void (*setSourceWrapperPtr)(piper::hbm::HumanBodyModel*, void (HumanBodyModel::*)(std::string const&, std::string const&, std::string const&, std::string const&), std::string const&, std::string const&, std::string const&, std::string const& );
//            //        m_modelOperationWatcher.setFuture( QtConcurrent::run(
//            //                                               setSourceWrapperPtr,
//            //                                               &m_model, (void (HumanBodyModel::*)(std::string const&, std::string const&, std::string const&, std::string const&)) &HumanBodyModel::setSource, formatrulesFile, modelrulesFile, sourceModelFile, lengthUnit ) );

//            m_operationWatcher.setFuture(QtConcurrent::run(&wrap_HumanBodyModel_setSource, &m_model, formatrulesFile, modelrulesFile, sourceModelFile, lengthUnit));
//        }
//    }

    void Context::openProject(const QUrl& projectFile) {
        Context::log() << START << "Open project: " << projectFile.path() << lendl;

        setProjectFile(projectFile);

        setOperationSignals(true, true, true);
        void (*readProjectWrapper)(piper::Project*, void (Project::*)(std::string const&), std::string const& )
                = &wrapClassMethodCall<Project, void (Project::*)(std::string const&), std::string const&>;

        operationWatcher().setFuture(QtConcurrent::run(readProjectWrapper, &m_project, &Project::read, projectFile.toLocalFile().toStdString()));
    }

//void Context::setModelProperties(std::string const& lengthUnit)
//{
//    try{
//        project().model().metadata().setLengthUnit(lengthUnit);
//    }
//    catch (std::exception e){
//        Context::log() << FAILEDMSG << "Cannot change length unit to " << QString::fromStdString(lengthUnit) <<" :  "<<e.what()<< lendl;
//        return;
//    }
//    emit modelChanged();
//    m_target.convertToUnit(units::strToLength.at(m_model.metadata().lengthUnit()));
//    emit targetChanged();
//    m_env.scaleEnvModels(m_model.metadata().lengthUnit());
//    emit envChanged();
//    Context::log() << INFO << "Changed lengthunit to " << QString::fromStdString(lengthUnit) << lendl;
//}

    void Context::saveProject(const QUrl& projectFile)
    {
        QString _projectFile(projectFile.toLocalFile());
        if (QFileInfo(_projectFile).suffix() != "ppj")
            _projectFile += ".ppj";
        Context::log() << START << "Save project: " << _projectFile << lendl;

        setProjectFile(QUrl::fromLocalFile(_projectFile));

        void (*writeProjectWrapper)(piper::Project*, void (Project::*)(std::string const&), std::string const& )
                = &wrapClassMethodCall<Project, void (Project::*)(std::string const&), std::string const&>;

        //            setOperationSignals(true, true, true);
        m_operationWatcher.setFuture(QtConcurrent::run(writeProjectWrapper, &m_project, &Project::write, _projectFile.toStdString()));
    }


//    sofa::simulation::Simulation* Context::sofaSimulation()
//    {
//        return sofa::simulation::graph::getSimulation();
//    }

//    void Context::exportModel(const QUrl& modelDirectory)
//    {
//        m_projectAction = false;
//        //string message with piper version to add as comment in FE files
//        std::vector<std::string> msgversion;
//        msgversion.push_back(" This file was generated by:");
//        msgversion.push_back("Piper application version " + std::to_string(PIPER_VERSION_MAJOR) + "." + std::to_string(PIPER_VERSION_MINOR));
//        Context::log() << START << "Export model in: " << modelDirectory.path() << lendl;
//        void(*exportWrapperPtr)(HumanBodyModel*, void (HumanBodyModel::*)(std::string const&, std::vector<std::string> const&), std::string const&, std::vector<std::string> const&)
//            = &wrapClassMethodCall<HumanBodyModel, void (HumanBodyModel::*)(std::string const&, std::vector<std::string> const&), std::string const&, std::vector<std::string> const&>;
//        m_operationWatcher.setFuture(QtConcurrent::run(
//            exportWrapperPtr,
//            &m_model, &HumanBodyModel::exportModel, modelDirectory.toLocalFile().toStdString(), msgversion));
//    }

//    void Context::loadTarget(std::string const& targetFile)
//    {
//        QUrl _targetFile = QUrl::fromLocalFile(QString::fromStdString(targetFile));
//        Context::log() << START << "Load target: " << _targetFile.path() << lendl;
//        m_target.clear();

//        // validity check
//        if (!validxml(targetFile, "target.dtd", "Target"))
//            return;

//        m_operationWatcher.setFuture(QtConcurrent::run(this, &Context::_loadTarget, targetFile));
//    }

//    void Context::saveTarget(std::string const& targetFile)
//    {
//        QUrl _targetFile = QUrl::fromLocalFile(QString::fromStdString(targetFile));
//        Context::log() << START << "Save target: " << _targetFile.path() << lendl;

//        void(*writeWrapperPtr)(TargetList*, void (TargetList::*)(std::string const&) const, std::string const&)
//            = &wrapClassMethodCall<TargetList, void (TargetList::*)(std::string const&) const, std::string const&>;
//        m_operationWatcher.setFuture(QtConcurrent::run(
//            writeWrapperPtr,
//            &m_target, &TargetList::write, targetFile));
//    }

    void Context::clearTarget()
    {
        size_t s = m_project.target().size();
        m_project.target().clear();
        Context::log() << INFO << "Cleared " << s << " target(s)" << lendl;
        emit targetChanged();
    }

    void Context::setProjectFile(QUrl const& projectFile)
    {
        m_projectFile = projectFile;
        emit projectFileChanged();
    }

    void Context::onOperationWatcherFinished()
    {
        setNotBusy();
        Context::log() << DONE << lendl;
    }

}
