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

#include <QString>
#include <QStringList>

namespace piper {

/** This class offers an simple interface to run an external python script.
 *
 * \author Thomas Lemaire \date 2016
 * \todo get python error message, currently it goes to application standard error stream
 * \todo option to get standard output to the log
 * \todo add input parameters to the script
 */
class PIPERCOMMON_EXPORT PythonScript {
public:
    PythonScript();

    /// Set the python interpretter sys.argv using \a args
//    void setArgs(QStringList args);
    /// run the script file at \a scriptPath
    void run(QString scriptPath, QStringList args = QStringList());
    bool success() const {return m_success;}

private:
    bool m_success;
};

}

#endif // PIPER_PYTHONSCRIPT_H
