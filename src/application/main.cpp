#include <QApplication>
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
