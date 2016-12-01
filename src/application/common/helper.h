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

namespace piper {

/// @return a safe temporary dir to be used in the piper application, append \a module as the last directory
PIPERCOMMON_EXPORT std::string tempDirectoryPath(std::string const& module = "", bool doCreateNotExisting=false);

/// @return the path to octave scripts
PIPERCOMMON_EXPORT QString octaveScriptDirectoryPath();

/// @return the path to Qt Help piper file
PIPERCOMMON_EXPORT QString qtHelpFilePath();

}

#endif // PIPER_HELPER_H
