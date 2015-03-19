#include <QString>
#include <QApplication>
#include <QtQml>
#include <QQmlApplicationEngine>
#include <QQmlContext>

#include "version.h"

#include <common/message.h>
#include <common/Context.h>

#include <module/check/Check.h>
#include <module/kriging/Kriging.h>

using namespace piper;

int main(int argc, char *argv[])
{
    QCoreApplication::setOrganizationName(QStringLiteral("Piper"));
    QCoreApplication::setOrganizationDomain(QStringLiteral("www.piper-project.eu/"));
    QCoreApplication::setApplicationName(QStringLiteral("Piper"));
    QCoreApplication::setApplicationVersion(QString("%1.%2").arg(PIPER_VERSION_MAJOR).arg(PIPER_VERSION_MINOR));

    QApplication app(argc, argv);
    QQmlApplicationEngine engine;

    Context::log() << INFO << QStringLiteral("Piper application started") << lendl;

    // register modules
    qmlRegisterType<piper::Check>("piper.Check",1,0,"Check");
    qmlRegisterType<piper::kriging::Kriging>("piper.Kriging",1,0,"Kriging");

    engine.rootContext()->setContextProperty("context", &Context::instance());
    engine.load(QUrl(QStringLiteral("qrc:/qml/main.qml")));

    return app.exec();
}
