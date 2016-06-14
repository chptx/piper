#include "Context.h"

#include <exception>

#include <QDebug>
#include <QFileInfo>
#include <QFuture>
#include <QtConcurrent/QtConcurrent>

//#include <sofa/simulation/graph/DAGSimulation.h>

#include "message.h"

//#define BOOST_FILESYSTEM_NO_DEPRECATED
//#include <boost/algorithm/string.hpp>
//#include <boost/filesystem.hpp>

#include "version.h"
#include "hbm/Helper.h"


namespace piper {

using namespace hbm;

// explicit wrapping for Project::importModel because QtConcurrent::run does not support more than 5 parameters (6 required with the generic wrapClassMethodCall solution)
void wrap_Project_importModel(Project *project, std::string const& formatrulesFile, std::string const& modelrulesFile, std::string const& sourceModelFile, units::Length lengthUnit) {
    try {
        project->importModel(formatrulesFile, modelrulesFile, sourceModelFile, lengthUnit);
    }
    catch (std::exception const& e) {
        pCritical() << e.what() ;
    }
}

    void wrap_Project_addEnvironment(Project *project, std::string const& name, std::string const& filename,
        std::string const& formatrulefile, units::Length lengthUnit) {
        try {
            project->addEnvironment(name, filename, formatrulefile, lengthUnit);
        }
        catch (std::exception const& e) {
            pCritical() << e.what() ;
        }
    }

    void wrap_HumanBodyModel_read(hbm::HumanBodyModel *model, std::string const& filename) {
        try {
            model->read(filename);
        }
        catch (std::exception const& e) {
            model->clear();
            pCritical() << e.what() ;
        }
    }

    void wrap_HumanBodyModel_write(hbm::HumanBodyModel *model, std::string const& filename) {
        try {
            //std::cout << filename << std::endl;
            model->write(filename);
        }
        catch (std::exception const& e) {
            pCritical() << e.what() ;
        }
    }

    Context& Context::instance() {
        static Context context;
        return context;
    }

    Context::Context()
        : m_isBusy(false)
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
       return QString::fromStdString(project().model().metadata().lengthUnitStr());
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
        pInfo() << message;
    }
    void Context::logSuccess(QString const& message) {
        pInfo() << piper::SUCCESS << message;
    }
    void Context::logInfo(QString const& message) {
        pInfo() << piper::INFO << message;
    }
    void Context::logStart(QString const& message) {
        pInfo() << piper::START << message;
    }
    void Context::logDone(QString const& message) {
        pInfo() << piper::DONE << message;
    }
    void Context::logWarning(QString const& message) {
        pWarning() << message;
    }
    void Context::logError(QString const& message) {
        pCritical() << message;
    }
    void Context::logFailed(QString const& message) {
        pInfo() << piper::FAILEDMSG << message;
    }

    void Context::newEmptyProject()
    {
        clearLog();
        clearProject();
        pInfo() << INFO << "New empty project" ;
    }

    void Context::importModel(const QUrl& formatRulesFile, const QUrl& modelRulesFile, const QUrl& sourceModelFile, QString lengthUnit)
    {
        setOperationSignals(true, false, false);
        operationWatcher().setFuture(QtConcurrent::run(&wrap_Project_importModel, &m_project, formatRulesFile.toLocalFile().toStdString(), modelRulesFile.toLocalFile().toStdString(), sourceModelFile.toLocalFile().toStdString(), units::strToLength.at(lengthUnit.toStdString())));
    }

    void Context::openProject(const QUrl& projectFile) {
        setProjectFile(projectFile);

        setOperationSignals(true, true, true);
        void (*readProjectWrapper)(piper::Project*, void (Project::*)(std::string const&), std::string const&)
                = &wrapClassMethodCall<Project, void (Project::*)(std::string const&), std::string const&>;

        operationWatcher().setFuture(QtConcurrent::run(readProjectWrapper, &m_project, &Project::read, projectFile.toLocalFile().toStdString()));
    }

    void Context::setModelProperties(QString const& lengthUnit)
    {
        try{
            project().model().metadata().setLengthUnit(lengthUnit.toStdString());
        }
        catch (std::exception e){
            pCritical() << "Cannot change length unit to " << lengthUnit <<" :  "<<e.what();
            return;
        }
        emit modelChanged();
        m_project.target().convertToUnit(units::strToLength.at(lengthUnit.toStdString()));
        emit targetChanged();
        m_project.environment().scaleEnvModels(units::strToLength.at(lengthUnit.toStdString()));
        emit envChanged();
        pInfo() << INFO << "Changed lengthunit to " << lengthUnit ;
    }

    QString const Context::currentModel() {
        return QString::fromStdString(m_project.model().fem().getcurrentModelId());
    }

    void Context::setCurrentModel(QString const& historyname) {
	    try{
		    project().setCurrentModel(historyname.toStdString());
	    }
	    catch (std::exception e){
		    pCritical() << e.what();
		    return;
	    }
	    emit modelChanged();
    }

    void Context::reloadFEMesh() {

	    setOperationSignals(true, false, false);
	    void(*reloadFEMeshWrapper)(piper::Project*, void (Project::*)())
		    = &wrapClassMethodCall<Project, void (Project::*)()>;

	    operationWatcher().setFuture(QtConcurrent::run(reloadFEMeshWrapper, &m_project, &Project::reloadFEMesh));
    }


    QStringList const Context::getHistory() {
        QStringList Qhistory;
        std::vector<std::string> const history = m_project.model().fem().getHistoryList();
        for (std::string const& hist : history)
            Qhistory.push_back(QString::fromStdString(hist));
        return Qhistory;

    }

    QString Context::getValidHistoryName(QString const& historyName)
    {
        return QString::fromStdString(m_project.model().fem().getValidHistoryName(historyName.toStdString()));
    }

    void Context::addNewHistory(QString const& historyName)
    {
        m_project.model().fem().addNewHistory(
                    m_project.model().fem().getValidHistoryName(historyName.toStdString())
                );
    }

    void Context::renameCurrentModel(QString const& proposal) {
	    try{
		    project().model().fem().renameCurrentModel(proposal.toStdString());
	    }
	    catch (std::exception e){
		    pCritical() << e.what();
		    return;
	    }
	    emit modelChanged();
    }

    void Context::saveProject(const QUrl& projectFile)
    {
        QString _projectFile(projectFile.toLocalFile());
        if (QFileInfo(_projectFile).suffix() != "ppj")
            _projectFile += ".ppj";

        setProjectFile(QUrl::fromLocalFile(_projectFile));

        void (*writeProjectWrapper)(piper::Project*, void (Project::*)(std::string const&), std::string const& )
                = &wrapClassMethodCall<Project, void (Project::*)(std::string const&), std::string const&>;

        setOperationSignals(false, false, false);
        m_operationWatcher.setFuture(QtConcurrent::run(writeProjectWrapper, &m_project, &Project::write, _projectFile.toStdString()));
    }

    void Context::loadModel(const QUrl& modelFile)
    {
        void (*loadModelWrapper)(piper::Project*, void (Project::*)(std::string const&), std::string const& )
                = &wrapClassMethodCall<Project, void (Project::*)(std::string const&), std::string const&>;

        setOperationSignals(true, false, false);
        m_operationWatcher.setFuture(QtConcurrent::run(loadModelWrapper, &m_project, &Project::loadModel, modelFile.toLocalFile().toStdString()));
    }

    void Context::saveModel(const QUrl& modelFile)
    {
        QString _modelFile(modelFile.toLocalFile());
        if (QFileInfo(_modelFile).suffix() != "pmd")
            _modelFile += ".pmd";

        void (*saveModelWrapper)(piper::Project*, void (Project::*)(std::string const&), std::string const& )
                = &wrapClassMethodCall<Project, void (Project::*)(std::string const&), std::string const&>;

        setOperationSignals(false, false, false);
        m_operationWatcher.setFuture(QtConcurrent::run(saveModelWrapper, &m_project, &Project::saveModel, _modelFile.toStdString()));
    }

    void Context::exportModel(const QUrl& modelDirectory)
    {
        setOperationSignals(false, false, false);
        void(*exportModelWrapper)(Project*, void (Project::*)(std::string const&), std::string const&)
            = &wrapClassMethodCall<Project, void (Project::*)(std::string const&), std::string const&>;
        m_operationWatcher.setFuture(QtConcurrent::run(
            exportModelWrapper,
            &m_project, &Project::exportModel, modelDirectory.toLocalFile().toStdString()));
    }

    void Context::loadTarget(const QUrl& targetFile)
    {
        setOperationSignals(false, true, false);
        void(*loadTargetWrapper)(Project*, void (Project::*)(std::string const&), std::string const&)
            = &wrapClassMethodCall<Project, void (Project::*)(std::string const&), std::string const&>;
        m_operationWatcher.setFuture(
                    QtConcurrent::run(loadTargetWrapper, &m_project, &Project::loadTarget, targetFile.toLocalFile().toStdString()));
    }

    void Context::saveTarget(const QUrl& targetFile)
    {
        QString _targetFile = targetFile.toLocalFile();
        if (QFileInfo(_targetFile).suffix() != "ptt")
            _targetFile += ".ptt";

        setOperationSignals(false, false, false);
        void(*saveTargetWrapper)(Project*, void (Project::*)(std::string const&) const, std::string const&)
            = &wrapClassMethodCall<Project, void (Project::*)(std::string const&) const, std::string const&>;
        m_operationWatcher.setFuture(
                    QtConcurrent::run(saveTargetWrapper, &m_project, &Project::saveTarget, _targetFile.toStdString()));
    }

    void Context::addenvModel(const QString& name, const QUrl& envmodelFile, const QUrl& formatRulesFile, QString lengthUnit)
    {
        setOperationSignals(false, false, true);
        m_operationWatcher.setFuture(QtConcurrent::run(&wrap_Project_addEnvironment, &m_project, name.toStdString(), envmodelFile.toLocalFile().toStdString(), formatRulesFile.toLocalFile().toStdString(), units::strToLength.at(lengthUnit.toStdString())));
    }

    void Context::clearTarget()
    {
        size_t s = m_project.target().size();
        m_project.target().clear();
        pInfo() << INFO << "Cleared " << s << " target(s)" ;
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
    }

#pragma region VtkDisplayManagement

    void Context::loadDataIntoDisplay(bool loadFullMesh, bool loadEntities, bool loadLandmarks, bool forceReload)
    {
        std::cout << "loading data " << std::endl;
        bool somethingWasLoaded = false;
        if (loadFullMesh)
        {
            std::cout << "in load full mesh " << std::endl;
            std::string fullMeshName = objectName().toStdString();
            if (fullMeshName == "")
                fullMeshName = "full_model";
            if (forceReload || !m_display.HasActor(fullMeshName))
            {
                std::cout << "condition passed " << std::endl;
                setOperationSignals(false, false, false);
                somethingWasLoaded = true;
                m_operationWatcher.setFuture(QtConcurrent::run(this, &Context::createActorFullHBM));
            }
        }
        if (loadEntities)
        {
            std::cout << "in load entities " << std::endl;
            // re-create entities if reload is forced or the amount of entities in the vtk-rep does not match what is in the hbm
            if (forceReload || !entitiesLoadedInDisplay || m_project.model().fem().getFEModelVTK()->getVTKEntityMesh()->size() != m_project.model().metadata().entities().size())
            {
                std::cout << "condition passed " << std::endl;
                setOperationSignals(false, false, false);
                somethingWasLoaded = true;
                m_operationWatcher.setFuture(QtConcurrent::run(this, &Context::createEntityActorsFromHBM));
            }
        }
        if (loadLandmarks)
        {
            std::cout << "in load landmarks " << std::endl;
            if (forceReload || !(m_display.HasActor("full_mesh_landmark_points") && m_display.HasActor("full_mesh_landmark_positions")))
            {
                std::cout << "condition passed " << std::endl;
                setOperationSignals(false, false, false);
                somethingWasLoaded = true;
                m_operationWatcher.setFuture(QtConcurrent::run(this, &Context::createLandmarkActorsFromHBM));
            }
        }
        if (somethingWasLoaded) // wait for the data to be loaded, then refresh the display
        {
            m_operationWatcher.waitForFinished();
            m_display.Refresh();
        }
    }

    void Context::createActorFullHBM()
    {
        pInfo() << START << QStringLiteral("Loading FE model to visualize...");
        // Get the fem model and intilize the VTK Unstructured grid
        FEModel& fem = m_project.model().fem();
        FEModelVTK* vtkUnstructuredMesh = fem.getFEModelVTK();

        //Create a mapper and actor
        std::string name = objectName().toStdString();
        if (name == "")
            name = "full_model";

        m_display.AddVtkPointSet(vtkUnstructuredMesh->getVTKMesh(), name, DISPLAY_MODE::FULL_MESH);
        pInfo() << DONE;
    }

    void Context::createEntityActorsFromHBM()
    {
        pInfo() << START << QStringLiteral("Loading entities of the FE model to visualize...");

        // Get the fem model and intilize the VTK Unstructured grid
        HumanBodyModel* m_hbm = &m_project.model();

        FEModel& fem = m_hbm->fem();
        fem.updateVTKRepresentation();
        FEModelVTK* vtkUnstructuredEntityMesh = fem.getFEModelVTK();
        if (m_project.model().fem().getFEModelVTK()->getVTKEntityMesh()->size() != m_project.model().metadata().entities().size()) // only reload the entities if their numbers do not add up
            vtkUnstructuredEntityMesh->setMeshAsEntities(m_hbm->metadata().entities(), fem, false);
        auto map = vtkUnstructuredEntityMesh->getVTKEntityMesh();
        // for each entity, create its actor
        for (auto it = map->begin(); it != map->end(); it++)
        {
            std::cout << "adding entity " << it->first << std::endl;
            m_display.AddVtkPointSet(it->second, it->first, DISPLAY_MODE::ENTITIES); // if at least one adding fails, stop the process
            m_display.SetObjectColor(it->first, vtkMath::Random(.4, 1.0), vtkMath::Random(.4, 1.0), vtkMath::Random(.4, 1.0), 0.8);
        }
        entitiesLoadedInDisplay = true;
        pInfo() << DONE;
    }

    void Context::createLandmarkActorsFromHBM()
    {
        pInfo() << START << QStringLiteral("Loading landmarks of the FE model to visualize...");

        HumanBodyModel m_hbm = m_project.model();
        FEModel& fem = m_hbm.fem();
        fem.updateVTKRepresentation();
        fem.getFEModelVTK()->setModelLandmarks(m_hbm.metadata().landmarks(), fem, false);
        // create an actor for the landmarks - all points of the full mesh
        m_display.AddGroupOfPoints(fem.getFEModelVTK()->getVTKMesh(), "full_mesh_landmark_points", ACTIVE_LANDMARK_POINTS, DISPLAY_MODE::LANDMARKS);
        m_display.SetObjectColor("full_mesh_landmark_points", m_display._p_defaultHighlighterColor);
        m_display.AddGroupOfPoints(fem.getFEModelVTK()->getLandmarkMesh(), "full_mesh_landmark_positions", ACTIVE_LANDMARK_POINTS, DISPLAY_MODE::LANDMARKS);
        m_display.SetObjectColor("full_mesh_landmark_positions", m_display._p_defaultHighlighterColor);
        pInfo() << DONE;
    }

#pragma endregion

}
