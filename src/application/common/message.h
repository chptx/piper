#include <QTextStream>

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

/** Predefined rich text messages to send to a QTextStream
 * @{
 */

/// print [DEBUG]
PIPERCOMMON_EXPORT QTextStream& DEBUG(QTextStream& out);

/// print [SUCCESS]
PIPERCOMMON_EXPORT QTextStream& SUCCESS(QTextStream& out);

/// print [INFO]
PIPERCOMMON_EXPORT QTextStream& INFO(QTextStream& out);

/// print [START] and start a timer
PIPERCOMMON_EXPORT QTextStream& START(QTextStream& out);

/// print [DONE] and display the duration from the previous START
PIPERCOMMON_EXPORT QTextStream& DONE(QTextStream& out);

/// print [WARNING]
PIPERCOMMON_EXPORT QTextStream& WARNING(QTextStream& out);

/// print [ERROR]
PIPERCOMMON_EXPORT QTextStream& ERRORMSG(QTextStream& out);

//PIPERCOMMON_EXPORT QTextStream& FAILED(QTextStream& out); // TODO: msvc does not compile this, try to find a workaround
PIPERCOMMON_EXPORT QTextStream& FAILEDMSG(QTextStream& out);


PIPERCOMMON_EXPORT QTextStream& endl(QTextStream& out);

/// special endl for log, it triggers the Context::logMessageChanged()
PIPERCOMMON_EXPORT QTextStream& lendl(QTextStream& out);

///@}

/// Pretty print the duration expressed in milliseconds
PIPERCOMMON_EXPORT QString TIMING(unsigned int msec);

}
