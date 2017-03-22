#include <Python.h>

#include <QCoreApplication>
#include <QDir>
#include <QTextDocument>

#include <gtest/gtest.h>

#include <common/logging.h>
#include <common/helper.h>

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

void cleanup()
{
    pDebug() << "Cleaning up PIPER test_common...";

    // Python
    Py_Finalize();

    // remove tmp directory
    QDir(QString::fromStdString(piper::tempDirectoryPath())).removeRecursively();
}

int main(int argc, char *argv[])
{
    QCoreApplication app(argc, argv);

    piper::LoggingParameter::instance().addMessageHandler(piper::consoleMessageHandler);
//    piper::LoggingParameter::instance().addMessageHandler(gtestMessageHandler);

    // create this piper instance temporary path
    piper::tempDirectoryPath("", true);

    // python initialization
    Py_SetProgramName(argv[0]);
    Py_Initialize();
    // add piper package path
    QString pythonInit =
            "import sys\n"
            "sys.path.append('" + QCoreApplication::applicationDirPath() + "/../lib/python2.7/site-packages')\n"
            "import locale\n"
            "locale.setlocale(locale.LC_ALL, 'C')\n";
    PyRun_SimpleString(pythonInit.toUtf8());

    ::testing::InitGoogleTest(&argc, argv);

    std::atexit(cleanup);

    return RUN_ALL_TESTS();
}
