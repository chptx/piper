#include <QTextStream>

namespace piper {

/** Predefined messages to send to a QTextStream
 * @{
 */

QTextStream& SUCCESS(QTextStream& out);

QTextStream& INFO(QTextStream& out);

QTextStream& START(QTextStream& out);

QTextStream& DONE(QTextStream& out);

QTextStream& WARNING(QTextStream& out);

QTextStream& ERRORMSG(QTextStream& out);

// QTextStream& FAILED(QTextStream& out); // TODO: msvc does not compile this, try to find a workaround
QTextStream& FAILEDMSG(QTextStream& out);

QTextStream& endl(QTextStream& out);

/// special endl for log, it triggers the Context::logMessageChanged()
QTextStream& lendl(QTextStream& out);

///@}

}
