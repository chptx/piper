#include <Python.h>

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
//    piper::LoggingParameter::instance().addMessageHandler(gtestMessageHandler);

    // Python initialization
    Py_SetProgramName(argv[0]);
    // python initialization
    Py_Initialize();
    // add piper package path
    QString pythonInit =
            "import sys\n"
            "sys.path.append('" + QCoreApplication::applicationDirPath() + "/../lib/python2.7/site-packages')\n"
            "import locale\n"
            "locale.setlocale(locale.LC_ALL, 'C')\n";
    PyRun_SimpleString(pythonInit.toUtf8());

    ::testing::InitGoogleTest(&argc, argv);
    return RUN_ALL_TESTS();
}
