#include <QApplication>
#include <QtQml>
#include <QQmlApplicationEngine>
#include <QQmlContext>

#include <common/message.h>
#include <common/Context.h>

#include <module/check/Check.h>

using namespace piper;

int main(int argc, char *argv[])
{
    QCoreApplication::setOrganizationName(QStringLiteral("Piper"));
    QCoreApplication::setOrganizationDomain(QStringLiteral("www.piper-project.eu/"));
    QCoreApplication::setApplicationName(QStringLiteral("Piper"));

    QApplication app(argc, argv);
    QQmlApplicationEngine engine;

    Context::instance().logStream() << INFO << QStringLiteral("Piper application started") << lendl;

    // register modules
    qmlRegisterType<piper::Check>("piper.Check",1,0,"Check");

    engine.rootContext()->setContextProperty("context", &Context::instance());
    engine.load(QUrl(QStringLiteral("qrc:/qml/main.qml")));

    return app.exec();
}
