#ifndef PIPER_HELPER_H
#define PIPER_HELPER_H

#ifdef WIN32
#	ifdef pipercommon_EXPORTS
#		define PIPERCOMMON_EXPORT __declspec( dllexport )
#	else
#		define PIPERCOMMON_EXPORT __declspec( dllimport )
#	endif
#else
#	define PIPERCOMMON_EXPORT
#endif

#include <string>

#include <QString>
#include <QStringList>

namespace piper {

/// @return a safe temporary dir to be used in the piper application, append \a module as the last directory
PIPERCOMMON_EXPORT std::string tempDirectoryPath(std::string const& module = "", bool doCreateNotExisting=false);

/// @return the path to octave scripts
PIPERCOMMON_EXPORT QString octaveScriptDirectoryPath();

/// @return the path to Qt Help piper file
PIPERCOMMON_EXPORT QString qtHelpFilePath();

/// @return the path to piper share folder
PIPERCOMMON_EXPORT QString shareFolderPath();

/** wrapper around the PyRun_SimpleFile CPython function.
 * set current application directory to the path containing the script
 * this is what the user expects, in the script path to external files are given relative to the script location
 * the previous working dir is restored after script execution
 * \return error code
 */
PIPERCOMMON_EXPORT int runPythonScript(QString scriptPath, QStringList args = QStringList());

}

#endif // PIPER_HELPER_H
