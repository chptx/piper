#include <QString>
#include <QApplication>
#include <QCommandLineParser>
#include <QtQml>
#include <QQmlApplicationEngine>
#include <QQmlContext>


#include <sofa/helper/system/FileRepository.h>
#include <sofa/gui/BaseGUI.h>

#include "version.h"

#include <common/message.h>
#include <common/Context.h>
#include <common/BatchEngine.h>

#include <module/check/Check.h>
#include "pathHelper.h"

using namespace piper;

int main(int argc, char *argv[])
{
    // TODO: this command disable the multithreaded render loop, currently we need this on Linux/OSX because our implementation of the sofa interface is not thread-safe
    qputenv("QML_BAD_GUI_RENDER_LOOP", "1");

    QCoreApplication::setOrganizationName(QStringLiteral("Piper"));
    QCoreApplication::setOrganizationDomain(QStringLiteral("www.piper-project.eu/"));
    QCoreApplication::setApplicationName(QStringLiteral("Piper"));
    QCoreApplication::setApplicationVersion(QString("%1.%2").arg(PIPER_VERSION_MAJOR).arg(PIPER_VERSION_MINOR));

    int i = 1;

    std::cerr << i << std::endl;
    i++;

    QApplication app(argc, argv);
    app.addLibraryPath(QCoreApplication::applicationDirPath() + "/../lib/sofa/");

#ifdef WIN32
    const std::string pluginDir = "./"; 
    const std::string pythonDir = "../share/sofa";
#else
    const std::string pluginDir = "../lib/sofa";
    const std::string pythonDir = "../lib/python/dist-packages/sofa/";
#endif
    sofa::helper::system::PluginRepository.addFirstPath(QCoreApplication::applicationDirPath().toStdString() + "/" + pluginDir);
    sofa::helper::system::PluginRepository.addFirstPath(QCoreApplication::applicationDirPath().toStdString() + "/" + pythonDir);

    sofa::helper::system::PluginRepository.addFirstPath(QCoreApplication::applicationDirPath().toStdString()); // really necessary ?
    sofa::helper::system::DataRepository.addFirstPath(QCoreApplication::applicationDirPath().toStdString());
    // Initialise paths
//    sofa::gui::BaseGUI::setConfigDirectoryPath(sofa::gui::BaseGUI::getPathPrefix() + "/config");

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

        // TODO: take care of log in batch mode
        // execute the script
        BatchEngine::instance().run(argumentParser.value(batchOption));
    }
    else {
        // interactive mode

        // plugin initialization
#ifdef WIN32
        QString pluginPath("SofaQtQuickGUI_");
        pluginPath.append(SOFA_VERSION_NUM);
        pluginPath.append(SOFA_BUILD_SUFFIX);
        QPluginLoader pluginLoader(pluginPath);
#else
       	QString pluginPath("SofaQtQuickGUI");
        pluginPath.append(SOFA_BUILD_SUFFIX);
        QPluginLoader pluginLoader(pluginPath);
#endif

        std::cerr << i << std::endl;
        i++;
        // first call to instance() initialize the plugin
        if(0 == pluginLoader.instance())
            qCritical() << "SofaQtQuickGUI plugin has not been found!";
        std::cerr << i << std::endl;
        i++;

        QQmlApplicationEngine engine;
        engine.addImportPath("qrc:/");
//        engine.addImportPath(QCoreApplication::applicationDirPath() + "/../lib/sofa/qml");

        // register modules
        qmlRegisterType<piper::Check>("piper.Check",1,0,"Check");
        engine.rootContext()->setContextProperty("context", &Context::instance());

        std::cerr << i << std::endl;
        i++;

        Context::log() << INFO << QStringLiteral("Piper application started") << lendl;
        engine.load(QUrl(QStringLiteral("qrc:/qml/main.qml")));

        std::cerr << i << std::endl;
        i++;

        return app.exec(); // FIX strange bug: main window does not show up
    }

    return app.exec();
}
