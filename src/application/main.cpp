#include <QApplication>
#include <QQmlApplicationEngine>
#include <QQmlContext>

#include <common/Context.h>

using namespace piper;

int main(int argc, char *argv[])
{
    QApplication app(argc, argv);

    QQmlApplicationEngine engine;
    engine.rootContext()->setContextProperty("context", &Context::instance());
    engine.load(QUrl(QStringLiteral("qrc:/qml/main.qml")));

    return app.exec();
}
