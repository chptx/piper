#ifndef PIPER_LOG_H
#define PIPER_LOG_H

#include <string>

#include <QString>
#include <QtDebug>

#include "common/message.h"

namespace piper {

QDebug pInfo();
QDebug pWarning();
QDebug pError();

QDebug operator<<(QDebug debug, std::string const& str);

void logPanelMessageHandler(QtMsgType type, const QMessageLogContext &context, const QString &msg);
void consoleMessageHandler(QtMsgType type, const QMessageLogContext &context, const QString &msg);

}

#endif // PIPER_LOG_H
