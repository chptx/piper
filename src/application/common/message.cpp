#include "message.h"

#include <QTime>

#include "Context.h"

namespace piper {

// Used to measure duration between a START and a DONE
static QTime timing;

QTextStream& DEBUG(QTextStream& out)
{
        return out << "<font face=\"monospace\" color=\"purple\">[DEBUG]&nbsp;&nbsp;</font> ";
}

QTextStream& SUCCESS(QTextStream& out)
{
    return out << "<font face=\"monospace\" color=\"green\">[SUCCESS]</font> ";
}

QTextStream& INFO(QTextStream& out)
{
    return out << "<font face=\"monospace\" color=\"blue\">[INFO]&nbsp;&nbsp;&nbsp;</font> ";
}

QTextStream& START(QTextStream& out)
{
    timing.start();
    return out << "<font face=\"monospace\" color=\"green\">[START]&nbsp;&nbsp;</font> ";
}

QTextStream& DONE(QTextStream& out)
{
    return out << "<font face=\"monospace\" color=\"green\">[DONE]&nbsp;&nbsp;&nbsp;</font> " << TIMING(timing.elapsed()) << " ";
}

QTextStream& WARNING(QTextStream& out)
{
    return out << "<font face=\"monospace\" color=\"orange\">[WARNING]</font> ";
}

QTextStream& ERRORMSG(QTextStream& out)
{
    return out << "<font face=\"monospace\" color=\"red\">[ERROR]&nbsp;&nbsp;</font> ";
}

// QTextStream& FAILED(QTextStream& out)
QTextStream& FAILEDMSG(QTextStream& out)
{
    return out << "<font face=\"monospace\" color=\"red\">[FAILED]&nbsp;</font> ";
}

QTextStream& endl(QTextStream& out)
{
    return out << "<br/>";
}

QTextStream& lendl(QTextStream& out)
{
//    out << endl;
//    Context::instance().logMessageChanged();
    return out;
}

QString TIMING(unsigned int msec)
{
    QTime time(0,0);
    time = time.addMSecs(msec);
    QString format="mm:ss";
    if (time.hour()>0)
        format = "hh:"+format;
    return "timing: " + time.toString(format);
}

}
