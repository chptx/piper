#include <QTextStream>

namespace piper {

/** Predefined messages to send to a QTextStream
 * @{
 */

QTextStream& SUCCESS(QTextStream& out);

QTextStream& INFO(QTextStream& out);

QTextStream& START(QTextStream& out);

QTextStream& DONE(QTextStream& out);

QTextStream& FAILEDMSG(QTextStream& out);

QTextStream& endl(QTextStream& out);

/// special endl for log, it triggers the logMessageChanged() of the piper::Context
QTextStream& lendl(QTextStream& out);

///@}

}
