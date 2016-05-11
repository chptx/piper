#ifndef PIPER_INIT_H
#define PIPER_INIT_H

#ifdef WIN32
#	ifdef pipercommon_EXPORTS
#		define PIPERCOMMON_EXPORT __declspec( dllexport )
#	else
#		define PIPERCOMMON_EXPORT __declspec( dllimport )
#	endif
#else
#	define PIPERCOMMON_EXPORT
#endif

namespace piper {

/** This function initializes : logging, anatomyDB, python, sofa paths
 *
 */
PIPERCOMMON_EXPORT void init();
PIPERCOMMON_EXPORT void cleanup();

}

#endif // PIPER_INIT_H
