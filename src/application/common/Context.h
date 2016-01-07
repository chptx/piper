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

#include <boost/filesystem.hpp>

#include <QObject>
#include <QList>
#include <QUrl>
#include <QStringList>
#include <QTextStream>
#include <QCoreApplication>

#include <QFutureWatcher>

//#include "gtest/gtest.h"

#include <sofa/simulation/common/Simulation.h>

#include <hbm/HumanBodyModel.h>
#include <hbm/EnvironmentModels.h>
#include "hbm/target.h"

#include "message.h"
#include "ModuleParameter.h"

namespace piper {

/** Context of the application
 *
 * @author Thomas Lemaire @date 2014
 */
class PIPERCOMMON_EXPORT Context : public QObject
{
    Q_OBJECT
    Q_PROPERTY(bool checkRequired NOTIFY checkRequired) // TODO this property / signal should not exist
	Q_PROPERTY(bool isBusy READ isBusy NOTIFY isBusyChanged)
	Q_PROPERTY(bool hasModel READ hasModel NOTIFY modelChanged)
    //Q_PROPERTY(QUrl modelFile READ modelFile NOTIFY modelFileChanged)
	Q_PROPERTY(QUrl projectFile READ projectFile NOTIFY projectFileChanged)
	Q_PROPERTY(QString logMessage READ logMessage NOTIFY logMessageChanged)
    Q_PROPERTY(QString applicationDirPath READ applicationDirPath)
    Q_PROPERTY(QString modelLengthUnit READ modelLengthUnit)
    Q_PROPERTY(QString bodyDimDBFileName READ bodyDimDBFileName WRITE setBodyDimDBFileName)

public:
    /// @return the unique context
    static Context& instance();

    void setBusyProject(bool busy);
	void setBusyModel(bool busy);
	void setBusyTarget(bool busy);
	void setBusyEnv(bool busy);
	bool isBusy() const;

    /** @return a safe temporary dir to be used in the piper application
     * @todo make it process dependent to avoid clashes when several application run at the same time.
     */
    std::string tempDirectoryPath() const {return (boost::filesystem::temp_directory_path() / "piper").string();}

	bool hasModel() { return !m_model.empty(); }

	//QStringList availableSourceFormat() const;
    QUrl modelFile() const;
	QUrl projectFile() const;

    /// @return the current hbm::HumanBodyModel
    hbm::HumanBodyModel& model();
	/// @return the current hbm::HumanBodyModel in the state before the last deformation action was perormed on it
	/// if no action was performed yet, the original model is returned instead
	hbm::HumanBodyModel& modelOriginal();
	/// saves the current state of the current hbm::HumanBodyModel so that it can be later fetched with modelBeforeAction()
	/// CURRENTLY DOES NOT WORK PROPERLY!
	void storeModelsState();
	/// reverts the last model change by setting the stored HumanBodyModel as the current one
	/// CURRENTLY DOES NOT WORK PROPERLY!
	void restoreModelsState();
    hbm::EnvironmentModels& environment();

	void openProject(std::string const& projectFile);
	void setModelProperties(std::string const& lengthUnit);
	void saveProject(std::string const& projectFile);

	void newModel(std::string const& formatrulesFile, std::string const& modelrulesFile, std::string const& sourceModelFile, std::string const& lengthUnit);
	void openModel(std::string const& modelFile, const bool projectAction = false);
	void saveModel(std::string const& modelFile, const bool projectAction = false);
    void addenvModel(std::string const& name, std::string const& envmodelFile, std::string const& formatrulesFile, std::string const& lengthUnit, const bool projectAction = false);
    void deleteEnvModel(std::string const& name);
    
    void setBodyDimDBFileName(std::string filename);

    /// @return the current TargetList
    hbm::TargetList& target();
    void loadTarget(std::string const& targetFile);
    void saveTarget(std::string const& targetFile);

    QString const& logMessage() const {return m_logMessage;}

    QString applicationDirPath() const {return QCoreApplication::applicationDirPath();}

    QString modelLengthUnit();

    QString bodyDimDBFileName();

    /** Return the logging stream of the application.
     * The log messages are sent to a dedicated log panel in the GUI.
     * Rich text is supported.
     * After you sent your messages to the stream, you must call Context::logMessageChanged(), or use piper::lendl line termination
     * @see piper::lendl
     */
    QTextStream& logStream() {return m_logStream;}

    ModuleParameter & moduleParameter() { return m_moduleParameter;}

    sofa::simulation::Simulation* sofaSimulation();

    /** shortcut to get the log stream
     * @see Context::logStream()
     */
    static QTextStream& log() {return instance().logStream();}

    ///Call function with args, catch any exception and display an error message to the log.
    template<typename FunctionPtrT, typename... Args>
    static void wrapFunctionCall(FunctionPtrT function, Args... args) {
        try {
            (*function)(args...);
        }
        catch (std::exception const& e) {
            Context::log() << ERRORMSG << e.what() << lendl;
        }
    }
    ///Call method of instance with args, catch any exception and display an error message to the log.
    template<class ClassT, typename MethodPtrT, typename... Args>
    static void wrapClassMethodCall(ClassT *instance, MethodPtrT method, Args... args) {
        try {
            (instance->*method)(args...);
        }
        catch (std::exception const& e) {
            Context::log() << ERRORMSG << e.what() << lendl;
        }
    }

public slots:
	void newEmptyProject();
	void openProject(const QUrl& projectFile) { openProject(projectFile.toLocalFile().toStdString()); }
	void saveProject(const QUrl& projectFile) { saveProject(projectFile.toLocalFile().toStdString()); }

    void newModel(const QUrl& formatRulesFile, const QUrl& modelRulesFile, const QUrl& sourceModelFile, QString lengthUnit);
	void openModel(const QUrl& modelFile, const bool projectAction = false) { openModel(modelFile.toLocalFile().toStdString(), projectAction); }
    void saveModel(const QUrl& modelFile, const bool projectAction = false) { saveModel(modelFile.toLocalFile().toStdString(), projectAction); }
    void exportModel(const QUrl& modelDirectory);
	void setModelProperties(QString lengthUnit) {setModelProperties(lengthUnit.toStdString());}
    
    void addenvModel(const QString& name, const QUrl& envmodelFile, const QUrl& formatRulesFile, QString lengthUnit, const bool projectAction = false);
    void deleteEnvModel(const QString& name);

    void setBodyDimDBFileName(QString filename){ setBodyDimDBFileName(filename.toStdString()); }
	
    void loadTarget(const QUrl& targetFile) { loadTarget(targetFile.toLocalFile().toStdString()); }
    void saveTarget(const QUrl& targetFile) { saveTarget(targetFile.toLocalFile().toStdString()); }
    void clearTarget();

	void clearLog();

    void log(QString const& message);
    void logSuccess(QString const& message);
    void logInfo(QString const& message);
    void logStart(QString const& message);
    void logDone(QString const& message);
    void logWarning(QString const& message);
    void logError(QString const& message);
    void logFailed(QString const& message);

signals:
    void isBusyChanged();
	//void modelFileChanged();
	void projectFileChanged();
	void modelChanged();
	//void projectChanged();
	void targetChanged();
    void logMessageChanged();
	void envChanged();
    void checkRequired(); // TODO: this breaks the logic/semantic of signals/slots !

private:
//    FRIEND_TEST(common_test, read);
    // singleton design pattern
    Context();
    Context(Context const&) { }
//    Context& operator=(Context const&) { } //must return a value
	void clear();

	//xmlvalidation
	bool validxml(std::string const& file, std::string const& dtd, std::string const& msg);

	// read a project file
	void readProject(std::string const& file);
	// write a project file
	void writeProject(std::string const& file);

    void operationAfterOperationsFinished();

	QFutureWatcher<void> m_projectOperationWatcher;
	QFutureWatcher<void> m_modelOperationWatcher;
    QFutureWatcher<void> m_targetOperationWatcher;
	QFutureWatcher<void> m_envOperationWatcher;

	bool m_isBusyProject, m_isBusyModel, m_isBusyTarget, m_isBusyEnv; ///< Is the application busy related to a specific watcher? to notify the GUI
    // boolean: true if current operation are related to open/save project operations
    bool m_projectAction;
    QUrl m_projectFile; ///< current project file
	//std::string m_projectPath;
	//std::string m_projectName;
	//QUrl m_modelFile; ///< current model
    hbm::HumanBodyModel m_model;
	hbm::HumanBodyModel m_model_orig; // model before any modifications, to allow comparison of the model before and after deformation etc.
	hbm::EnvironmentModels m_env;

    hbm::TargetList m_target;

    QString m_logMessage;
    QTextStream m_logStream;

    ModuleParameter m_moduleParameter;

    std::string _bodyDimDBFileName;

private slots:

	void onModelOperationStarted();
	void onProjectOperationStarted();
	void onTargetOperationStarted();
	void onEnvOperationStarted();
    void onModelOperationFinished();
	void onProjectOperationFinished();
	void onTargetOperationFinished();
	void onEnvOperationFinished();

};

} // namespace piper

#endif
