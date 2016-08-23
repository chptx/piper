#include <QApplication>
#include <QQmlApplicationEngine>

#include <anatomyDB/query.h>
#include <anatomyDB/anatomictreemodel.h>

int main(int argc, char *argv[])
{
    QApplication app(argc, argv);
    QQmlApplicationEngine engine;

    anatomydb::init();

    qmlRegisterType<AnatomicTreeModel>("AnatomicTreeModel", 1, 0, "AnatomicTreeModel");
    engine.addImportPath("qrc:/qml");
    engine.load(QUrl("qrc:/demo_anatomicalTree.qml"));

    return app.exec();
}
