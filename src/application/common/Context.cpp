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
#include "hbm/FEModelVTK.h"

#include <vtkColorTransferFunction.h>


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
        reloadVisualization();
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

        // model is changing, reload it after it is changed
        reloadVisualization();
    }

    void Context::openProject(const QUrl& projectFile) {
        setProjectFile(projectFile);

        setOperationSignals(true, true, true);
        void (*readProjectWrapper)(piper::Project*, void (Project::*)(std::string const&), std::string const&)
                = &wrapClassMethodCall<Project, void (Project::*)(std::string const&), std::string const&>;

        operationWatcher().setFuture(QtConcurrent::run(readProjectWrapper, &m_project, &Project::read, projectFile.toLocalFile().toStdString()));

        // model is changing, reload it after it is changed
        reloadVisualization();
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

        // model is changing, reload it after it is changed
        reloadVisualization();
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

	void Context::loadDataIntoDisplay(bool loadFullMesh, bool loadEntities, bool loadLandmarks, bool loadGenericMetadatas, bool forceReload)
    {
        if (!m_project.model().empty())
        {
            if (loadFullMesh)
            {
                std::string fullMeshName = objectName().toStdString();
                if (fullMeshName == "")
                    fullMeshName = "full_model";
                if (forceReload || !fullModelLoadedInDisplay)
                {
                    setOperationSignals(false, false, false);
                    m_operationWatcher.setFuture(QtConcurrent::run(this, &Context::createActorFullHBM));
                }
            }
            if (loadEntities)
            {
                // re-create entities if reload is forced or the amount of entities in the vtk-rep does not match what is in the hbm
                if (forceReload || !entitiesLoadedInDisplay || m_project.model().fem().getFEModelVTK()->getVTKEntityMesh()->size() != m_project.model().metadata().entities().size())
                {
                    m_operationWatcher.waitForFinished();
                    setOperationSignals(false, false, false);
                    m_operationWatcher.setFuture(QtConcurrent::run(this, &Context::createEntityActorsFromHBM));
                }
            }
            if (loadLandmarks)
            {
                if (forceReload || !landmarksLoadedInDisplay)
                {
                    m_operationWatcher.waitForFinished();
                    setOperationSignals(false, false, false);
                    m_operationWatcher.setFuture(QtConcurrent::run(this, &Context::createLandmarkActorsFromHBM));
                }
            }
            if (loadGenericMetadatas)
            {
                // re-create genericMetadatas if reload is forced or the amount of genericMetadatas in the vtk-rep does not match what is in the hbm
                if (forceReload || !genericMetadatasLoadedInDisplay || m_project.model().fem().getFEModelVTK()->getVTKGenericMetadataMesh()->size() != m_project.model().metadata().genericmetadatas().size())
                {
                    m_operationWatcher.waitForFinished();
                    setOperationSignals(false, false, false);
                    m_operationWatcher.setFuture(QtConcurrent::run(this, &Context::createGenericMetadataActorsFromHBM));
                }
            }

            // wait for the data to be loaded, then refresh the display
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

        m_display.AddVtkPointSet(vtkUnstructuredMesh->getVTKMesh(), name, true, DISPLAY_MODE::FULL_MESH);
        fullModelLoadedInDisplay = true;
        pInfo() << DONE;
    }

    void Context::createEntityActorsFromHBM()
    {
        pInfo() << START << QStringLiteral("Loading entities of the FE model to visualize...");

        // Get the fem model and intilize the VTK Unstructured grid
        HumanBodyModel* m_hbm = &m_project.model();
        FEModel& fem = m_hbm->fem();
        FEModelVTK* vtkUnstructuredEntityMesh = fem.getFEModelVTK();
        if (fem.getFEModelVTK()->getVTKEntityMesh()->size() != m_hbm->metadata().entities().size()) // only reload the entities if their numbers do not add up
            vtkUnstructuredEntityMesh->setMeshAsEntities(m_hbm->metadata().entities(), fem, false);
        auto map = vtkUnstructuredEntityMesh->getVTKEntityMesh();
        // for each entity, create its actor
        for (auto it = map->begin(); it != map->end(); it++)
        {
            m_display.AddVtkPointSet(it->second, it->first, true, DISPLAY_MODE::ENTITIES); // if at least one adding fails, stop the process
            m_display.SetObjectColor(it->first, vtkMath::Random(.4, 1.0), vtkMath::Random(.4, 1.0), vtkMath::Random(.4, 1.0), 0.8);
        }
        entitiesLoadedInDisplay = true;
        pInfo() << DONE;
    }

    void Context::createLandmarkActorsFromHBM()
    {
        pInfo() << START << QStringLiteral("Loading landmarks of the FE model to visualize...");
        HumanBodyModel* m_hbm = &m_project.model();
        FEModel& fem = m_hbm->fem();
        fem.getFEModelVTK()->setModelLandmarks(m_hbm->metadata().landmarks(), fem, false);
        // create an actor for the landmarks - all points of the full mesh
        m_display.AddGroupOfPoints(fem.getFEModelVTK()->getVTKMesh(), CONTEXT_MODEL_LANDMARKS_BY_POINTS_NAME, true, ACTIVE_LANDMARK_POINTS, DISPLAY_MODE::LANDMARKS,
            POINTHIGHLIGHT_DEF_RADIUS, true, true, fem.getFEModelVTK());
        m_display.SetObjectColor(CONTEXT_MODEL_LANDMARKS_BY_POINTS_NAME, m_display._p_defaultHighlighterColor);
        m_display.AddGroupOfPoints(fem.getFEModelVTK()->getLandmarkMesh(), CONTEXT_MODEL_LANDMARKS_BY_POS_NAME, true, ACTIVE_LANDMARK_POINTS, DISPLAY_MODE::LANDMARKS);
        m_display.SetObjectColor(CONTEXT_MODEL_LANDMARKS_BY_POS_NAME, m_display._p_defaultHighlighterColor);
        landmarksLoadedInDisplay = true;
        pInfo() << DONE;
    }

	void Context::createGenericMetadataActorsFromHBM()
	{
		pInfo() << START << QStringLiteral("Loading genericMetadatas of the FE model to visualize...");
		// Get the fem model and intilize the VTK Unstructured grid
		HumanBodyModel* m_hbm = &m_project.model();

		FEModel& fem = m_hbm->fem();
		FEModelVTK* vtkUnstructuredGenericMetadataMesh = fem.getFEModelVTK();
		if (fem.getFEModelVTK()->getVTKGenericMetadataMesh()->size() != m_hbm->metadata().genericmetadatas().size()) // only reload the genericMetadatas if their numbers do not add up
			vtkUnstructuredGenericMetadataMesh->setMeshAsGenericMetadatas(m_hbm->metadata().genericmetadatas(), fem, false);
		auto map = vtkUnstructuredGenericMetadataMesh->getVTKGenericMetadataMesh();
		// for each genericMetadata, create its actor
		for (auto it = map->begin(); it != map->end(); it++)
		{
			m_display.AddVtkPointSet(it->second, it->first, true, DISPLAY_MODE::GENERICMETADATA); // if at least one adding fails, stop the process
			m_display.SetObjectColor(it->first, vtkMath::Random(.4, 1.0), vtkMath::Random(.4, 1.0), vtkMath::Random(.4, 1.0), 0.8);
		}
		genericMetadatasLoadedInDisplay = true;
		pInfo() << DONE;
	}

    void Context::reloadVisualization()
    {
		if (fullModelLoadedInDisplay || entitiesLoadedInDisplay || landmarksLoadedInDisplay || genericMetadatasLoadedInDisplay)
        {
            m_display.RemoveAllActors(); // clear the display of the previously loaded data
            bool oldFullModelFlag = fullModelLoadedInDisplay;
            bool oldEntityFlag = entitiesLoadedInDisplay;
            bool oldLandmarkFlag = landmarksLoadedInDisplay;
			bool oldGenericMetadataFlag = genericMetadatasLoadedInDisplay;

            fullModelLoadedInDisplay = false;
			entitiesLoadedInDisplay = false;
            landmarksLoadedInDisplay = false;
            genericMetadatasLoadedInDisplay = false;
            m_operationWatcher.waitForFinished();
			m_operationWatcher.setFuture(QtConcurrent::run(this, &Context::loadDataIntoDisplay, oldFullModelFlag, oldEntityFlag, oldLandmarkFlag, oldGenericMetadataFlag, false));
        }
    }

    void Context::exportQualityFile(const QUrl& file, int indexMetricUsed) {
        //Check if a model has been loaded in the application
        if (m_project.model().empty() == false)
        {
            m_operationWatcher.setFuture(QtConcurrent::run(this, &Context::doExportQualityFile, file.toLocalFile().toStdString(), indexMetricUsed));
        }
        else{
            pInfo() << WARNING << QStringLiteral("No mesh loaded yet");
        }
    }

    //Allow you to lauch the saving in a file of mesh qualitiy
    void Context::doExportQualityFile(std::string const& filePath, int indexMetricUsed)
    {
        pInfo() << START << "Save Quality in file: " << filePath;
        hbm::FEModelVTK* vtkUnstructuredMesh = m_project.model().fem().getFEModelVTK();
        vtkUnstructuredMesh->writeEntitiesQualityIntoFile(filePath, indexMetricUsed);
        pInfo() << DONE;
    }

    //This function is used to call doQualityComputeAndVisualisation and display the "busy task" spinner on screen
    void Context::QualityComputeAndVisualisation(QVariantList  userInputArray, int indexMetricFunctionUsed, double alphaValue)
    {
        m_operationWatcher.setFuture(QtConcurrent::run(this, &Context::doQualityComputeAndVisualisation, userInputArray, indexMetricFunctionUsed, alphaValue));
    }


    // compute mesh quality and displays it whith the color code choosed by the user
    void Context::doQualityComputeAndVisualisation(QVariantList  userInputArray, int indexMetricFunctionUsed, double alphaValue)
    {
        pInfo() << START << QStringLiteral("VTK mesh quality beeing computed");
        //Check if a model has been loaded in the application
        if (m_project.model().empty() == false)
        {
            //Define ranges
            double rangeMin, rangeMax;

            //Define some colors
            QColor firstColorInterpol, lastColorInterpol;

            //This object will compute colors between the two given by the user
            vtkSmartPointer<vtkColorTransferFunction> ctf =
                vtkSmartPointer<vtkColorTransferFunction>::New();

            //set default color for every polygons not in the ranges of the ctf
            double defaultColor[3] = {0.9, 0.9, 0.9};

            ctf->SetAboveRangeColor(defaultColor[0], defaultColor[1], defaultColor[2]);
            ctf->SetBelowRangeColor(defaultColor[0], defaultColor[1], defaultColor[2]);
            ctf->UseAboveRangeColorOn();
            ctf->UseBelowRangeColorOn();

            //If the parameters array is not empty
            if (userInputArray.size())
            {
                //Get the number of ranges seted in GUI by the user
                int nbRanges = userInputArray.size();
                double rangesBias = 0.00000001;

                //Go trough the user input array given by QML
                for (int y = 0; y < nbRanges; y++)
                {
                    //Read the user input array line by line
                    QList <QVariant> currentLine = userInputArray[y].toList();

                    //Get the min and max of this range
                    rangeMin = currentLine[3].toDouble();
                    rangeMax = currentLine[4].toDouble();

                    //If just the first color of the line is defined
                    if (currentLine[1].toString() != " " && currentLine[2].toString() == " ")
                    {
                        //We only need one color, so set the same color as first and last interpollation color
                        firstColorInterpol = QColor(currentLine[1].toString());
                        lastColorInterpol = QColor(currentLine[1].toString());
                    }
                    //If color A and B are defined, then proceed to interpolation
                    else if (currentLine[1].toString() != " " && currentLine[2].toString() != " ")
                    {
                        //Get the two defined colors
                        firstColorInterpol = QColor(currentLine[1].toString());
                        lastColorInterpol = QColor(currentLine[2].toString());
                    }
                    //Set the first and last colors for color transfert function
                    //We use a Bias to respect the includes or excludes some values on the edge of the interval (as displayed in GUI)
                    //[[  range 1
                    if (y == 0)
                    {
                        ctf->AddRGBPoint(rangeMin, firstColorInterpol.redF(), firstColorInterpol.greenF(), firstColorInterpol.blueF());
                        ctf->AddRGBPoint(rangeMax - rangesBias, lastColorInterpol.redF(), lastColorInterpol.greenF(), lastColorInterpol.blueF());
                    }
                    //[]  range 2
                    else if (y == 1)
                    {
                        ctf->AddRGBPoint(rangeMin, firstColorInterpol.redF(), firstColorInterpol.greenF(), firstColorInterpol.blueF());
                        ctf->AddRGBPoint(rangeMax, lastColorInterpol.redF(), lastColorInterpol.greenF(), lastColorInterpol.blueF());
                    }
                    //]]  range 3
                    else if (y == 2)
                    {
                        ctf->AddRGBPoint(rangeMin + rangesBias, firstColorInterpol.redF(), firstColorInterpol.greenF(), firstColorInterpol.blueF());
                        ctf->AddRGBPoint(rangeMax, lastColorInterpol.redF(), lastColorInterpol.greenF(), lastColorInterpol.blueF());
                    }
                }
                ctf->SetAlpha(alphaValue);

                // Get the fem models in the scene and browse through them 
                FEModel& fem = m_project.model().fem();

                std::string name = objectName().toStdString();
                if (name == "")
                    name = "full_model";

                if (fullModelLoadedInDisplay && m_display.IsActorVisible(name)) // if the full mesh is being rendered, color it, otherwise color the entities
                {
                    FEModelVTK::computeMeshQuality(indexMetricFunctionUsed, fem.getFEModelVTK()->getVTKMesh());
                    m_display.UpdateActor(name);
                    m_display.HighlightElementsByScalars(name, QUALITY_SCALAR_ARRAY, ctf);
                }
                else if (entitiesLoadedInDisplay)
                {
                    auto map = fem.getFEModelVTK()->getVTKEntityMesh();
                    for (auto it = map->begin(); it != map->end(); it++)
                    {
                        //Compute quality for current mesh
                        FEModelVTK::computeMeshQuality(indexMetricFunctionUsed, it->second);
                        m_display.UpdateActor(it->first);
                        m_display.HighlightElementsByScalars(it->first, QUALITY_SCALAR_ARRAY, ctf);
                    }
                }
                //Update the scene
                m_display.GetRenderWindow()->Render();
            }
        }
        else
        {
            pInfo() << INFO << QStringLiteral("No mesh loaded yet");
        }
        pInfo() << DONE;
    }

    bool Context::isSomethingSelected()
    {
        bool result = false;
        auto map = m_display.GetDisplayActors();

        //Create a copy of the humanbodymodel displayed in the scene
        piper::hbm::HumanBodyModel tempModelSelection = m_project.model();

        //For every entity composing this copy of the model
        for (auto it = map->begin(); it != map->end(); it++)
        {
            //If current entity have some cells selected, do things + return true.
            if (it->second->GetNoSelectedCells() > 0)    
            {
                std::cout << "actors ID = " << it->second->GetName() << std::endl;
                std::cout << "nbSelectedCells = " << it->second->GetNoSelectedCells() << std::endl;
                result = true;
            }
            //If the current entity is fully selected, do things + return true
            else if (it->second->GetIsSelected())   
            {
                std::cout << "actors ID = " << it->second->GetName() << std::endl;
                result = true;
            }
            //else remove this entity from the copy of the model.
            else
            {
                tempModelSelection.metadata().removeEntity(it->second->GetName());
            }
        }

        /*
        const piper::hbm::Metadata::EntityCont entityList = tempModelSelection.metadata().entities();
        for (auto it2 = entityList.begin(); it2 != entityList.end(); it2++)
        {
            std::cout << "actors IDFINAL = " << it2->second.name() << std::endl;
        }
        */

        //If some scene elements have been selected
        if (result == true)
        {
            std::string dirPath = "D:/mear/Music/exportTest2/";
            const std::vector<std::string>  vs;
            tempModelSelection.exportModel(dirPath, vs);
            //tempModelSelection.exportModelCustom(dirPath, vs, tempModelSelection.fem(),tempModelSelection.metadata());
        }
        else
            pInfo() << WARNING << QStringLiteral("No element displayed");
        return result;
    }

#pragma endregion

}
