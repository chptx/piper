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

#include <QFutureWatcher>

#include <boost/filesystem.hpp>

#include <sofa/simulation/common/Simulation.h>

#include "message.h"
#include "Project.h"

namespace piper {

/** Context of the application. It makes the glue between the GUI and the application core.
 *
 * @author Thomas Lemaire @date 2014
 */
class PIPERCOMMON_EXPORT Context : public QObject
{
    Q_OBJECT
    Q_PROPERTY(bool isBusy READ isBusy NOTIFY busyChanged)
    Q_PROPERTY(QUrl projectFile READ projectFile NOTIFY projectFileChanged)
    Q_PROPERTY(bool hasModel READ hasModel NOTIFY modelChanged)
    Q_PROPERTY(QString modelLengthUnit READ modelLengthUnit)
	Q_PROPERTY(QString logMessage READ logMessage NOTIFY logMessageChanged)
    Q_PROPERTY(QString applicationDirPath READ applicationDirPath)
//    Q_PROPERTY(QString bodyDimDBFileName READ bodyDimDBFileName WRITE setBodyDimDBFileName) Where is it used ?

public:
    /// @return the unique context
    static Context& instance();

	bool isBusy() const;

    QUrl const& projectFile() const { return m_projectFile; }
    Project& project() { return m_project; }
    Project const& project() const { return m_project; }
    void clearProject();

    bool hasModel() { return !project().model().empty(); }
    QString modelLengthUnit();

    /// @return a safe temporary dir to be used in the piper application
    static std::string tempDirectoryPath() {return (boost::filesystem::temp_directory_path() /
                                                    ("piper-"+QString::number(QCoreApplication::applicationPid()).toStdString())).string();}

    /** Select the signals which are emitted when the operation finishes.
     * the Context::operationFinished() signal is always emitted as the last signal
     * \sa Context::operationWatcher
     */
    void setOperationSignals(bool model, bool target, bool environment);
	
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

    QString applicationDirPath() const {return QCoreApplication::applicationDirPath();}

//    QString bodyDimDBFileName();

    /** Return the logging stream of the application.
     * The log messages are sent to a dedicated log panel in the GUI.
     * Rich text is supported.
     * After you sent your messages to the stream, you must call Context::logMessageChanged(), or use piper::lendl line termination
     * @see piper::lendl
     */
    QTextStream& logStream() {return m_logStream;}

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

    void setBusy();
    void setNotBusy();

	void newEmptyProject();
    void openProject(const QUrl& projectFile);
    void saveProject(const QUrl& projectFile);

    void importModel(const QUrl& formatRulesFile, const QUrl& modelRulesFile, const QUrl& sourceModelFile, QString lengthUnit);
    void loadModel(const QUrl& modelFile);
    void saveModel(const QUrl& modelFile);
    void exportModel(const QUrl& modelDirectory);
    void setModelProperties(QString const& lengthUnit);
    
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
    void busyChanged();
    void projectFileChanged();
    void modelChanged();
    void targetChanged();
    void envChanged();
    /** This signal is emitted when an operation is finished
     * \sa Context::setOperationSignals
     */
    void operationFinished();
    void logMessageChanged();

private:
//    FRIEND_TEST(common_test, read);
    // singleton design pattern
    Context();
    Context(Context const&) { }
//    Context& operator=(Context const&) { } //must return a value

    QFutureWatcher<void> m_operationWatcher; ///< object to monitor operations worker thread

    bool m_isBusy; ///< Is the application busy ? to notify the GUI
    // boolean: true if current operation are related to open/save project operations
    bool m_projectAction;

    Project m_project;
    QUrl m_projectFile; ///< current project file

    QString m_logMessage;
    QTextStream m_logStream;

    void setProjectFile(QUrl const& projectFile);

private slots:
    void onOperationWatcherFinished();

};

} // namespace piper

#endif
