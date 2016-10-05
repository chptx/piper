#include <QCoreApplication>
#include <QTextDocument>

#include <gtest/gtest.h>

#include <common/logging.h>

void gtestMessageHandler(QtMsgType type, const QMessageLogContext &context, const QString &msg)
{
    static QTextDocument document;
    switch (type) {
    case QtCriticalMsg:
    case QtFatalMsg:
        document.setHtml(msg);
        ADD_FAILURE_AT(context.file, context.line) << document.toPlainText().toStdString();
    }
}

int main(int argc, char *argv[])
{
    QCoreApplication app(argc, argv);
    piper::LoggingParameter::instance().addMessageHandler(piper::consoleMessageHandler);
    piper::LoggingParameter::instance().addMessageHandler(gtestMessageHandler);
    ::testing::InitGoogleTest(&argc, argv);
    return RUN_ALL_TESTS();
}
