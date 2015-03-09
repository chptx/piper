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

#include <QFutureWatcher>

#include <hbm/HumanBodyModel.h>

namespace piper {

/** Context of the application
 *
 * @author Thomas Lemaire @date 2014
 */
class PIPERCOMMON_EXPORT Context : public QObject
{
    Q_OBJECT
    Q_PROPERTY(bool isBusy READ isBusy NOTIFY isBusyChanged)
    Q_PROPERTY(QStringList availableSourceFormat READ availableSourceFormat)
    Q_PROPERTY(QUrl modelFile READ modelFile NOTIFY modelFileChanged)

public:
    /// @return the unique context
    static Context& instance();

    void setBusy(bool busy);
    bool isBusy() const {return m_isBusy;}

    QStringList availableSourceFormat() const;
    QUrl modelFile() const;

    hbm::HumanBodyModel& model();

    void newModel(std::string const& rulesFile, std::string const& sourceModelFile);
    void openModel(std::string const& modelFile);
    void saveModel(std::string const& modelFile);

public slots:
    void newModel(const QList<QUrl>& rulesAndSourceModelFile);
    void openModel(const QUrl& modelFile) {openModel(modelFile.toLocalFile().toStdString());}
    void saveModel(const QUrl& modelFile) {saveModel(modelFile.toLocalFile().toStdString());}

signals:
    void isBusyChanged();
    void modelFileChanged();
    void modelChanged();

private:
    // singleton design pattern
    Context();
    Context(Context const&) { }
//    Context& operator=(Context const&) { } //must return a value

    QFutureWatcher<void> m_modelOperationWatcher;

    bool m_isBusy; ///< Is the application busy ? to notify the GUI
    QUrl m_modelFile; ///< current model
    hbm::HumanBodyModel m_model;

private slots:

    void onModelOperationStarted();
    void onModelOperationFinished();

};

} // namespace piper

#endif
