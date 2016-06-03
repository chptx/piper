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
 */
PIPERCOMMON_EXPORT void init();
PIPERCOMMON_EXPORT void cleanup();

/** init Sofa when used without the sofa GUI, that is to say in batch mode
*/
PIPERCOMMON_EXPORT void sofaInit();

}

#endif // PIPER_INIT_H
