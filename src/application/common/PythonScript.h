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

class PIPERCOMMON_EXPORT PythonScript {
public:
    PythonScript();

    void run(QString scriptPath);
    bool success() const {return 0 == m_errorCode;}

private:
    int m_errorCode;
};

}

#endif // PIPER_PYTHONSCRIPT_H
