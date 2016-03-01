#include "logging.h"

#include <cstdlib>

#include <QTextStream>
#include <QTextDocument>

#include "common/Context.h"

namespace piper {

QDebug pInfo()
{
    return qInfo().nospace().noquote();
}

QDebug pWarning()
{
    return qWarning().nospace().noquote();
}

QDebug pError()
{
    return qCritical().nospace().noquote();
}

QDebug operator<<(QDebug debug, std::string const& str)
{
    debug << QString::fromStdString(str);
    return debug;
}

/*
 * class LoggingParameter
 */

// mesage handler to dispatch messages to registered message handlers
void piperMessageHandler(QtMsgType type, const QMessageLogContext &context, const QString &msg)
{
    for(QtMessageHandler handler: LoggingParameter::instance().m_messageHandlers)
        handler(type, context, msg);
}

LoggingParameter::LoggingParameter()
    : m_verbose(false)
{
    qInstallMessageHandler(piper::piperMessageHandler);
}

LoggingParameter& LoggingParameter::instance() {
    static LoggingParameter logParam;
    return logParam;
}

void LoggingParameter::addMessageHandler(QtMessageHandler handler)
{
    m_messageHandlers.append(handler);
}

void LoggingParameter::removeMessageHandler(QtMessageHandler handler)
{
    m_messageHandlers.removeOne(handler);
}

void LoggingParameter::clearMessageHandler()
{
    m_messageHandlers.clear();
}

/*
 * message handlers
 */

void logPanelMessageHandler(QtMsgType type, const QMessageLogContext &context, const QString &msg)
{
    static QTextStream stream(&Context::instance().m_logMessage, QIODevice::Append);
    switch (type) {
    case QtDebugMsg:
        if (!LoggingParameter::instance().isVerbose()) return;
        stream << DEBUG << msg << endl;
        break;
    case QtInfoMsg:
        stream << msg << endl;
        break;
    case QtWarningMsg:
        stream << WARNING << msg << endl;
        break;
    case QtCriticalMsg:
    case QtFatalMsg:
        stream << ERRORMSG << msg << endl;
        break;
    }
    Context::instance().logMessageChanged();
}

void consoleMessageHandler(QtMsgType type, const QMessageLogContext &context, const QString &msg)
{

    static QTextStream qStdout(stdout);
    static QTextStream qStderr(stderr);

    // this QTextDocument is used to convert from rich text content to plain text content suitable for console or log file output
    static QTextDocument document;
    static QString formatedMessage;
    static QTextStream messageFormater(&formatedMessage, QIODevice::Append);
    switch (type) {
    case QtDebugMsg:
        if (!LoggingParameter::instance().isVerbose()) return;
        formatedMessage.clear();
        messageFormater << DEBUG << msg;
        document.setHtml(formatedMessage);
        qStdout << document.toPlainText() << ::endl;
        break;
    case QtInfoMsg:
        document.setHtml(msg);
        qStdout << document.toPlainText() << ::endl;
        break;
    case QtWarningMsg:
        formatedMessage.clear();
        messageFormater << WARNING << msg;
        document.setHtml(formatedMessage);
        qStdout << document.toPlainText() << ::endl;
        break;
    case QtCriticalMsg:
    case QtFatalMsg:
        formatedMessage.clear();
        messageFormater << ERRORMSG << msg;
        document.setHtml(formatedMessage);
        qStderr << document.toPlainText() << ::endl;
        qStderr.flush();
        std::abort();
    }
    qStdout.flush();
}

}
