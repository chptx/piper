#ifndef PIPER_LOGGING_H
#define PIPER_LOGGING_H

#include <string>

#include <QString>
#include <QList>
#include <QtDebug>

#include "common/message.h"

namespace piper {

/** Logging stream tuned for Piper
 * \see Qt debugging techniques http://doc.qt.io/qt-5/debug.html
 * @{
 */
QDebug pInfo();
QDebug pWarning();
QDebug pError();
/// @}

/// Make QDebug knows about std::string we are using extensively
QDebug operator<<(QDebug debug, std::string const& str);

/** The unique instance of this class is used to control the logging system behavior.
 */
class LoggingParameter {
public:
    /// @return the unique logging parameters
    static LoggingParameter& instance();

    /// if \param verbose is true, the debug messages are displayed, else they are ignored.
    void setVerbose(bool verbose=true) {m_verbose=verbose;}
    bool isVerbose() const {return m_verbose;}

    void addMessageHandler(QtMessageHandler handler);
    void removeMessageHandler(QtMessageHandler handler);
    void clearMessageHandler();

private:
    friend void piperMessageHandler(QtMsgType type, const QMessageLogContext &context, const QString &msg);
    // singleton design pattern
    LoggingParameter();
    LoggingParameter(LoggingParameter const&) { }

    bool m_verbose;
    QList<QtMessageHandler> m_messageHandlers;
};

void logPanelMessageHandler(QtMsgType type, const QMessageLogContext &context, const QString &msg);
void consoleMessageHandler(QtMsgType type, const QMessageLogContext &context, const QString &msg);

}

#endif // PIPER_LOGGING_H
