#ifndef PIPER_LOGGING_H
#define PIPER_LOGGING_H

#include <string>

#include <QString>
#include <QList>
#include <QtDebug>
#include <QLoggingCategory>


#include "common/message.h"

/** It is based on the Qt debugging technique and the QDebug class
 * \see Qt debugging techniques http://doc.qt.io/qt-5/debug.html
 * \defgroup logging Logging facility for the piper application
 */

Q_DECLARE_LOGGING_CATEGORY(piperApp)

namespace piper {

/** Logging stream macro tuned for Piper.
 * \ingroup logging
 * @{
 */
#define pDebug(...)    qCDebug(piperApp,__VA_ARGS__).nospace().noquote()
#define pInfo(...)     qCInfo(piperApp,__VA_ARGS__).nospace().noquote()
#define pWarning(...)  qCWarning(piperApp,__VA_ARGS__).nospace().noquote()
#define pCritical(...) qCCritical(piperApp,__VA_ARGS__).nospace().noquote()
/// @}

/** Make QDebug knows about std::string we are using extensively
 *\ingroup logging
 */
QDebug operator<<(QDebug debug, std::string const& str);

/** The unique instance of this class is used to control the logging system behavior.
 * \ingroup logging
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

/* Message handler to send messages to the application log panel
 * \ingroup logging
 */
void logPanelMessageHandler(QtMsgType type, const QMessageLogContext &context, const QString &msg);

/* Message handler to send messages to the console
 * \ingroup logging
 */
void consoleMessageHandler(QtMsgType type, const QMessageLogContext &context, const QString &msg);

}

#endif // PIPER_LOGGING_H
