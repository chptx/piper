#include <QApplication>
#include <QQmlApplicationEngine>
#include <QQmlComponent>
#include <QQmlProperty>
#include <QVariant>
#include <QString>
#include <QtQml>

#include <stdlib.h>
#include <iostream>

#include "anatomyDB/query.h"
#include "anatomyDB/anatomictreemodel.h"

int main(int argc, char *argv[])
{
    QApplication app(argc, argv);                            //Create the qml environment
    QQmlApplicationEngine engine;

    anatomydb::init();

/************************************ Tree Model ************************************/
    QList<QVariant> rootData;
    QStringList classes = {};
//    classes << QString::fromStdString("Anatomical_entity");
    std::vector<std::string> listData ;//= anatomydb::getSubClassOfList("Landmark");
    anatomydb::getAnatomicalEntityList(listData);

    std::vector<std::string> otherData = anatomydb::getSubClassOfList("Landmark");
    listData.insert( listData.end(), otherData.begin(), otherData.end() );

    otherData.clear();
    otherData = anatomydb::getSubClassOfList("Bibliography");
    listData.insert( listData.end(), otherData.begin(), otherData.end() );

    std::cerr << "List data has " << listData.size() << " elements.";//, + landmarks = ";

    //    listData= {"Body","Right_forearm","Right_arm",
    //                "Right_hand","Skeleton_of_right_forearm","Right_distal_radio-ulnar_joint",
    //                "Right_proximal_radio-ulnar_joint","Right_radius","Right_ulna","Skull","Center_lower_plate_of_C1"};

    //This data has to match with the qml views' roles that we want to display
    rootData << "Name" << "Synonyms" << "Class" << "PartOf" << "Bibliography";
    classes << "Landmark" << "Region" << "Bibliography" << "Bone" << "Joint";

    AnatomicTreeModel* tree = new AnatomicTreeModel(listData,classes,rootData);
//    AnatomicTreeModel* tree = new AnatomicTreeModel(listData);

/************************************ settle QML environment ************************************/

    qmlRegisterType<AnatomicTreeModel>("AnatomicTreeModel", 1, 0, "AnatomicTreeModel");



    engine.addImportPath("qrc:/qml");
//    engine.addImportPath("qrc:/");
    engine.rootContext()->setContextProperty("initAnatomicTree", tree);   //Set the tree as modelTree

    QQmlComponent component(&engine, QUrl("qrc:/demo.qml"));
    QObject *object = component.create();

    return app.exec();

}

