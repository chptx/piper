#include "message.h"

#include "Context.h"

namespace piper {

/** Predefined messages to send to a QTextStream
 * @{
 */

QTextStream& SUCCESS(QTextStream& out)
{
    return out << "<font color=\"green\">[SUCCESS]</font> ";
}

QTextStream& INFO(QTextStream& out)
{
    return out << "<font color=\"blue\">[INFO]</font> ";
}

QTextStream& START(QTextStream& out)
{
    return out << "<font color=\"blue\">[START]</font> ";
}

QTextStream& DONE(QTextStream& out)
{
    return out << "<font color=\"blue\">[DONE]</font> ";
}

QTextStream& FAILEDMSG(QTextStream& out)
{
    return out << "<font color=\"red\">[FAILED]</font> ";
}

QTextStream& endl(QTextStream& out)
{
    return out << "<br/>";
}

QTextStream& lendl(QTextStream& out)
{
    out << endl;
    Context::instance().logMessageChanged();
    return out;
}

///@}

}
