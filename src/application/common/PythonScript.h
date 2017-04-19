#ifndef PIPER_PYTHONSCRIPT_H
#define PIPER_PYTHONSCRIPT_H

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
#include <QString>
#include <QUrl>
#include <QStringList>

namespace piper {

/** This class offers an simple interface to run an external python script.
 *
 * \todo make the runAsynchronous() spawn its own thread, not using the mechanism in Context, to have its own "scriptFinished" signal
 * \author Thomas Lemaire \date 2016
 */
class PIPERCOMMON_EXPORT PythonScript : public QObject {
    Q_OBJECT

public:
    PythonScript();

    QString path() {return m_scriptPath;}
    void setPath(QString scriptPath) {m_scriptPath = scriptPath;}
    Q_INVOKABLE QUrl pathUrl() const;
    Q_INVOKABLE void setPathUrl(QUrl scriptPath);

    Q_INVOKABLE QStringList args() const {return m_args;}
    Q_INVOKABLE void setArgs(QStringList args = QStringList()) {m_args = args;}
    Q_INVOKABLE QString description() const;

    /** Run the script asynchroneously.
    */
    Q_INVOKABLE void runAsynchronous();

    /// run the current script file with its current arguments
    void run(QString scriptPath, QStringList args = QStringList());
    Q_INVOKABLE void run();
    bool success() const {return m_success;}

signals:
    void descriptionChanged();

private:
    bool m_success;
    QString m_scriptPath;
    QStringList m_args;

    void updateDescription();
};

}

#endif // PIPER_PYTHONSCRIPT_H
