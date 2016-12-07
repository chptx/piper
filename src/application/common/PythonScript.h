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

    /// run the script file at \a scriptPath
    void run(QString scriptPath);
    bool success() const {return m_success;}

private:
    bool m_success;
};

}

#endif // PIPER_PYTHONSCRIPT_H
