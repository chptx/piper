#include <QApplication>
#include <QtQml>
#include <QQmlApplicationEngine>
#include <QQmlContext>

#include <common/Context.h>

#include <module/info/Info.h>

#include <SofaQtQuickGUI/Application.h>

using namespace piper;

int main(int argc, char *argv[])
{
    QApplication app(argc, argv);

    Application engine;
    qmlRegisterType<piper::Info>("piper.Info",1,0,"Info");
    engine.rootContext()->setContextProperty("context", &Context::instance());
    engine.load(QUrl(QStringLiteral("qrc:/qml/main.qml")));

    return app.exec();
}
