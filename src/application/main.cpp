#include <cstdio>

#include <Python.h>

#include <QApplication>
#include <QCommandLineParser>
#include <QtQml>
#include <QQmlApplicationEngine>
#include <QQmlContext>

#include <common/Context.h>

#include <module/check/Check.h>

using namespace piper;

int main(int argc, char *argv[])
{
    // TODO: this command disable the multithreaded render loop, currently we need this on Linux/OSX because our implementation of the sofa interface is not thread-safe
    qputenv("QML_BAD_GUI_RENDER_LOOP", "1");

    QApplication app(argc, argv);
    app.addLibraryPath(QCoreApplication::applicationDirPath() + "/../extsofa/lib");

    app.setOrganizationName(QStringLiteral("Piper"));
    app.setOrganizationDomain(QStringLiteral("www.piper-project.eu/"));
    app.setApplicationName(QStringLiteral("Piper"));
    app.setApplicationVersion(QStringLiteral("1.0"));

    QCommandLineParser argumentParser;
    argumentParser.setApplicationDescription("Piper application");
    argumentParser.addHelpOption();
    argumentParser.addVersionOption();
    QCommandLineOption batchOption(QStringList() << "batch",
                                   QCoreApplication::translate("main", "Start in batch mode"),
                                   QCoreApplication::translate("main", "script"));
    argumentParser.addOption(batchOption);

    argumentParser.process(app);

    if (argumentParser.isSet(batchOption)) {
        // batch mode

        QString script = argumentParser.value(batchOption);
        Py_SetProgramName(argv[0]);
        Py_Initialize();

        // add piper package path
        QString pythonInit = "import sys\n"
                "sys.path.append('" + QCoreApplication::applicationDirPath() + "../lib/python/dist-packages')\n";
        PyRun_SimpleString(pythonInit.toUtf8());

        // execute the script
        FILE *fp = fopen(script.toUtf8(), "r");
        PyRun_SimpleFile(fp, script.toUtf8());

        Py_Finalize();
        return EXIT_SUCCESS;
    }
    else {
        // interactive mode

        // plugin initialization
        QPluginLoader pluginLoader("SofaQtQuickGUI");

        // first call to instance() initialize the plugin
        if(0 == pluginLoader.instance())
            qCritical() << "SofaQtQuickGUI plugin has not been found!";

        QQmlApplicationEngine engine;
        engine.addImportPath("qrc:/");
        engine.addImportPath(QCoreApplication::applicationDirPath() + "/../extsofa/lib/qml");

        // register modules
        qmlRegisterType<piper::Check>("piper.Check",1,0,"Check");


        engine.rootContext()->setContextProperty("context", &Context::instance());
        engine.load(QUrl(QStringLiteral("qrc:/qml/main.qml")));

        return app.exec();
    }
}
