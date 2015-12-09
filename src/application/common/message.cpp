#include "message.h"

#include <QTime>

#include "Context.h"

namespace piper {

// Used to measure duration between a START and a DONE
static QTime timing;

QTextStream& SUCCESS(QTextStream& out)
{
    return out << "<b><font color=\"green\">[SUCCESS]</font></b> ";
}

QTextStream& INFO(QTextStream& out)
{
    return out << "<font color=\"blue\">[INFO]</font> ";
}

QTextStream& START(QTextStream& out)
{
    timing.start();
    return out << "<font color=\"green\">[START]</font> ";
}

QTextStream& DONE(QTextStream& out)
{
    return out << "<font color=\"blue\">[DONE]</font> " << TIMING(timing.elapsed()) << " ";
}

QTextStream& WARNING(QTextStream& out)
{
    return out << "<font color=\"orange\">[WARNING]</font> ";
}

QTextStream& ERRORMSG(QTextStream& out)
{
    return out << "<font color=\"red\">[ERROR]</font> ";
}

// QTextStream& FAILED(QTextStream& out)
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
