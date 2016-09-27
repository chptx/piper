#ifndef PIPER_CONTEXT_H
#define PIPER_CONTEXT_H

#ifdef WIN32
#	ifdef pipercommon_EXPORTS
#		define PIPERCOMMON_EXPORT __declspec( dllexport )
#	else
#		define PIPERCOMMON_EXPORT __declspec( dllimport )
#	endif
#else
#	define PIPERCOMMON_EXPORT
#endif

#include <QObject>
#include <QList>
#include <QUrl>
#include <QStringList>
#include <QTextStream>
#include <QCoreApplication>
#include <QFileInfo>

#include <QFutureWatcher>

#include <sofa/simulation/common/Simulation.h>

#include "logging.h"
#include "Project.h"
#include "VtkDisplay.h"
#include "MetaViewManager.h"
#include "OctaveProcess.h"

#define CONTEXT_MODEL_LANDMARKS_BY_POINTS_NAME "full_mesh_landmark_points"
#define CONTEXT_MODEL_LANDMARKS_BY_POS_NAME "full_mesh_landmark_positions"

namespace piper {

/** Context of the application. It makes the glue between the GUI and the application core.
 *
 * \todo move the Context class away from the pipercommon lib when the logging system will not depend on it anymore
 * @author Thomas Lemaire @date 2014
 */
class PIPERCOMMON_EXPORT Context : public QObject
{
    Q_OBJECT
    Q_PROPERTY(bool isBusy READ isBusy NOTIFY busyChanged)
    Q_PROPERTY(QUrl projectFile READ projectFile NOTIFY projectFileChanged)
    Q_PROPERTY(bool hasModel READ hasModel NOTIFY modelChanged)
    Q_PROPERTY(QString modelLengthUnit READ modelLengthUnit NOTIFY modelChanged)
	Q_PROPERTY(QString logMessage READ logMessage NOTIFY logMessageChanged)
    Q_PROPERTY(QString applicationDirPath READ applicationDirPath)
    Q_PROPERTY(QStringList historylist READ getHistory NOTIFY historyListChanged)
    Q_PROPERTY(QString currentModel READ currentModel NOTIFY modelChanged)
	Q_PROPERTY(bool htmlDocFound READ htmlDocFound)
    Q_PROPERTY(unsigned int memoryUsage READ memoryUsage NOTIFY memoryUsageChanged)
//    Q_PROPERTY(QString bodyDimDBFileName READ bodyDimDBFileName WRITE setBodyDimDBFileName) Where is it used ?

public:

    /// @return the unique context
    static Context& instance();

    /// <summary>
    /// Performs the specified operation using the Context's operations watcher, i.e. runs it in worker thread that is asynchronous
    /// with the main thread. Also makes sure that rendering the Context's VtkDisplay is disabled for the duration of the operation to avoid
    /// the worker and the render thread accessing the data at the same time (which would cause crashes)
    /// </summary>
    /// <param name="operation">The operation to process. 
    /// To wrap your method call in the required std::function<void()>, use std::bind(pointer to your method, pointer to the owner of the method, arg1, arg2,...)</param>
    /// <param name="modelChanged">If set to <c>true</c>, modelChanged signal will be emitted after the operation finishes.</param>
    /// <param name="modelUpdated">If set to <c>true</c>, modelUpdated signal will be emitted after the operation finishes.</param>
    /// <param name="target">If set to <c>true</c>, targetChanged signal will be emitted after the operation finishes.</param>
    /// <param name="environment">If set to <c>true</c>, envChanged signal will be emitted after the operation finishes.</param>
    void performAsynchronousOperation(std::function<void()> operation, bool modelChanged, bool modelUpdated, bool target, bool environment);

	bool isBusy() const;
    QUrl const& projectFile() const { return m_projectFile; }
    Project& project() { return m_project; }
    Project const& project() const { return m_project; }
    // Use this display to show data based on the loaded HBM
    VtkDisplay& display() { return m_display; }
    // Use this to manage which metadata of the loaded HBM are displayed in the display
    MetaViewManager& metaManager() { return m_metaManager; }

    void clearProject();

    bool hasModel() { return !project().model().empty(); }
    QString modelLengthUnit();

    unsigned int memoryUsage() const { return m_memoryUsage;}
	
    /** The Context operationWatcher can be used in other modules to start lengthy operations.
     * \code{.cpp}
     * Context::instance().setOperationSignals(false, false, false);
     * Context::instance().operationWatcher().setFuture(QtConcurrent::run(this, &MeshOptimizing::exportQualityfile, file.toLocalFile().toStdString()));
     * \endcode
     * \sa Context::setOperationSignals
     * \sa Context::wrapClassMethodCall
     * \sa Context::wrapFunctionCall
     */
    QFutureWatcher<void>& operationWatcher() { return m_operationWatcher; }

    QString const& logMessage() const {return m_logMessage;}

    /// @todo remove this when it is avaible in a standard qml module
    QString applicationDirPath() const {return QCoreApplication::applicationDirPath();}

	// Tells us if the html doc files are found on user's computer
	bool htmlDocFound() const{
		QFileInfo userDocHtmlFile(Context::applicationDirPath() + "/../share/doc/piper/html/index.html");
		return userDocHtmlFile.exists();
	}

    OctaveProcess & octaveProcess() {return m_octaveProcess;}
	
//    QString bodyDimDBFileName();

    ///Call function with args, catch any exception and display an error message to the log.
    template<typename FunctionPtrT, typename... Args>
    static void wrapFunctionCall(FunctionPtrT function, Args... args) {
        try {
            (*function)(args...);
        }
        catch (std::exception const& e) {
            pCritical() << e.what();
        }
    }
    ///Call method of instance with args, catch any exception and display an error message to the log.
    template<class ClassT, typename MethodPtrT, typename... Args>
    static void wrapClassMethodCall(ClassT *instance, MethodPtrT method, Args... args) {
        try {
            (instance->*method)(args...);
        }
        catch (std::exception const& e) {
            pCritical() << e.what();
        }
    }

    Q_INVOKABLE unsigned int verboseLevel() const {return static_cast<unsigned int>(LoggingParameter::instance().verboseLevel());}
    Q_INVOKABLE void setVerboseLevel(unsigned int level) {LoggingParameter::instance().setVerboseLevel(static_cast<LoggingParameter::VerboseLevel>(level));}

    QString const currentModel();
    QStringList const getHistory();
    // accessing list as Q_PROPERTY is ineffective and apparently can cause some bugs - when you want to only read the list
    // without assigning it as a dataModel for some qml component, use this method instead of the historyList property
    Q_INVOKABLE QStringList getHistoryList();
    Q_INVOKABLE QString getValidHistoryName(QString const& historyName);
    Q_INVOKABLE void addNewHistory(QString const& historyName);
    Q_INVOKABLE void renameCurrentModel(QString const& proposal);
    // updates the VTK representation of the current project's FE model
    Q_INVOKABLE void updateModelVTKRepresentation();

    /// <summary>
    /// Loads data from the current hbm into the context's VtkDisplay.
    /// </summary>
    /// <param name="loadFullMesh">If set to <c>true</c>, an actor representing the whole FE mesh will be created.
    /// The actor is added to the display in the FULL_MESH display mode.</param>
    /// <param name="loadEntities">If set to <c>true</c>, actors for individual entites of the FE model will be created.
    /// All these actors are added to the display in the ENTITIY display mode.</param>
    /// <param name="loadLandmarks">If set to <c>true</c>, two actors representing the FE model's landmarks will be created.
    /// <param name="loadGenericMetadatass">If set to <c>true</c>, actors for individual genericMetadatas of the FE model will be created.
    /// All these actors are added to the display in the GENERICMETADATA display mode.</param>
    /// One represents each landmark as the group of points that it is defined by, the other by the final position of the landmark (i.e. as a single point).
    /// Both are added in the LANDMARK display mode.</param>
    /// <param name="forceReload">If set to <c>true</c>, the selected data will be force to reload. Otherwise (default), it will be loaded only if it was not loaded yet.</param>
    Q_INVOKABLE void loadDataIntoDisplay(bool loadFullMesh, bool loadEntities, bool loadLandmarks, bool loadGenericMetadatas, bool forceReload = false);

    
public slots:

    void setBusy();
    void setNotBusy();

	void newEmptyProject();
    void openProject(const QUrl& projectFile);
    void saveProject(const QUrl& projectFile);

    void importModel(const QUrl& formatRulesFile, const QUrl& modelRulesFile, const QUrl& sourceModelFile, QString lengthUnit);
    void loadModel(const QUrl& modelFile);
    void saveModel(const QUrl& modelFile);
    void exportModel(const QUrl& modelDirectory);
    void setCurrentModel(QString const& historyname);
	void reloadFEMesh();

    void addenvModel(const QString& name, const QUrl& envmodelFile, const QUrl& formatRulesFile, QString lengthUnit);

//    void setBodyDimDBFileName(QString filename){ setBodyDimDBFileName(filename.toStdString()); }
	
    void loadTarget(const QUrl& targetFile);
    void saveTarget(const QUrl& targetFile);
    void clearTarget();

	void clearLog();

    void log(QString const& message);
    void logSuccess(QString const& message);
    void logInfo(QString const& message);
    void logStart(QString const& message);
    void logDone(QString const& message="");
    void logWarning(QString const& message);
    void logError(QString const& message);
    void logFailed(QString const& message);
    
signals:
    void busyChanged(bool isBusy);
    void projectFileChanged();
    /** This signal is emitted after operation that causes the internal structure of the model to change,
    * e.g. when a new model is opened, when parts of the model (metadata, nodes, elements) are added or removed etc.
    * Emitting this signal will, among others, cause a reload and reinitialization of all data related to visualization - this can be a lengthy action!
    * \sa Context::setOperationSignals
    */
    void modelChanged();
    /** This signal is emitted when the current model is changes, but its internal structure remains the same,
    * namely when the coordinates of nodes change.
    * \sa Context::setOperationSignals
    */
    void modelUpdated();
    void targetChanged();
    void envChanged();
    /** This signal is emitted when an operation is finished
     * \sa Context::setOperationSignals
     */
    void operationFinished();
    void logMessageChanged();
    void importantMessageReceived();
    void memoryUsageChanged();
    void historyListChanged();

    // signals for visualization
    void visDataLoaded();

private:
    
    /** Select the signals which are emitted when the operation finishes.
    * Also disconnects all other signals that were previously associated with the operation watcher.
    * the Context::operationFinished() signal is always emitted as the last signal
    * \sa Context::operationWatcher
    */
    void setOperationSignals(bool modelChanged, bool modelUpdated, bool target, bool environment);

//    FRIEND_TEST(common_test, read);
    friend void piper::logPanelMessageHandler(QtMsgType type, const QMessageLogContext &context, const QString &msg);
    // singleton design pattern
    Context();
    Context(Context const&) { }

    // does the actual loading of data - called using the operation watcher from loadDataIntoDisplay
    void doLoadDataIntoDisplay(bool loadFullMesh, bool loadEntities, bool loadLandmarks, bool loadGenericMetadatas);
    // VtkDisplay-related methods
    // converts the whole context HBM into a single mesh
    void createActorFullHBM();
    // converts the hbm in the context of the app into a set of entities, displays each in a different color
    void createEntityActorsFromHBM();
    // converts the landmarks of the hbm in the context of the app into a set of meshes
    void createLandmarkActorsFromHBM();
	// converts the hbm in the context of the app into a set of genericMetadatas, displays each in a different color
	void createGenericMetadataActorsFromHBM();
    
    /// <summary>
    /// Checks which type of data was previously loaded with loadDataIntoDisplay and reloads them. Should be called after the data has changed.
    /// </summary>
    void reloadVisualization();

//    Context& operator=(Context const&) { } //must return a value

    QFutureWatcher<void> m_operationWatcher; ///< object to monitor operations worker thread

    bool m_isBusy; ///< Is the application busy ? to notify the GUI
    // boolean: true if current operation are related to open/save project operations
    Project m_project;
    QUrl m_projectFile; ///< current project file
    unsigned int m_memoryUsage; ///< current memory usage (in byte)

    QString m_logMessage;
    OctaveProcess m_octaveProcess;

    void setProjectFile(QUrl const& projectFile);

    VtkDisplay m_display; // for displaying context data
    MetaViewManager m_metaManager; // for managing what metadata are displayed in the m_display
    bool entitiesLoadedInDisplay = false;
    bool fullModelLoadedInDisplay = false;
    bool landmarksLoadedInDisplay = false;
	bool genericMetadatasLoadedInDisplay = false;


private slots:
    void onOperationWatcherFinished();
    void updateMemoryUsage();

};

} // namespace piper

#endif
