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
 * \todo option to get standard output/error to the log, see http://stackoverflow.com/questions/24386818/how-can-i-get-output-of-pyerr-print-in-windows-or-save-it-as-a-string
 */
class PIPERCOMMON_EXPORT PythonScript {
public:
    PythonScript();

    /// run the script file at \a scriptPath with arguments in \a args
    void run(QString scriptPath, QStringList args = QStringList());
    bool success() const {return m_success;}

private:
    bool m_success;
};

}

#endif // PIPER_PYTHONSCRIPT_H
