#include <QApplication>
#include <QtQml>
#include <QQmlApplicationEngine>
#include <QQmlContext>

#include <common/Context.h>

#include <module/check/Check.h>
#include <module/kriging/Kriging.h>

using namespace piper;

int main(int argc, char *argv[])
{
    QCoreApplication::setOrganizationName(QStringLiteral("Piper"));
    QCoreApplication::setOrganizationDomain(QStringLiteral("www.piper-project.eu/"));
    QCoreApplication::setApplicationName(QStringLiteral("Piper"));

    QApplication app(argc, argv);
    QQmlApplicationEngine engine;

    // register modules
    qmlRegisterType<piper::Check>("piper.Check",1,0,"Check");
    qmlRegisterType<piper::kriging::Kriging>("piper.Kriging",1,0,"Kriging");

    engine.rootContext()->setContextProperty("context", &Context::instance());
    engine.load(QUrl(QStringLiteral("qrc:/qml/main.qml")));

    return app.exec();
}
