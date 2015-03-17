#ifndef PIPER_CONTEXT_H
#define PIPER_CONTEXT_H

#include <QObject>
#include <QList>
#include <QUrl>
#include <QStringList>

#include <QFutureWatcher>

#include <hbm/HumanBodyModel.h>

namespace piper {

/** @brief Context of the application
 *
 * @author Thomas Lemaire @date 2014
 */
class Context : public QObject
{
    Q_OBJECT
    Q_PROPERTY(bool isBusy READ isBusy NOTIFY isBusyChanged)
    Q_PROPERTY(QStringList availableSourceFormat READ availableSourceFormat)
    Q_PROPERTY(QUrl modelFile READ modelFile NOTIFY modelFileChanged)
    Q_PROPERTY(QString logMessage READ logMessage NOTIFY logMessageChanged)

public:
    /// @return the unique context
    static Context& instance();

    void setBusy(bool busy);
    bool isBusy() const {return m_isBusy;}

    QStringList availableSourceFormat() const;
    QUrl modelFile() const;

    hbm::HumanBodyModel& model();

    QString const& logMessage() const {return m_logMessage;}

public slots:
    void newModel(const QList<QUrl>& rulesAndModelFile);
    void openModel(const QUrl& modelFile);
    void saveModel(const QUrl& modelFile);

    void sendMessageToLog(QString const& message);
    void sendMessageToLog(std::string const& message);
    void clearLog();

signals:
    void isBusyChanged();
    void modelFileChanged();
    void modelChanged();
    void logMessageChanged();

private:
    // singleton design pattern
    Context();
    Context(Context const&) { }
    Context& operator=(Context const&) { }

    QFutureWatcher<void> m_modelOperationWatcher;

    bool m_isBusy; ///< Is the application busy ? to notify the GUI
    QUrl m_modelFile; ///< current model
    hbm::HumanBodyModel m_model;

    QString m_logMessage;

private slots:

    void onModelOperationStarted();
    void onModelOperationFinished();

};

} // namespace piper

#endif
