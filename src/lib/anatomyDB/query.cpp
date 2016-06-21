#include "query.h"

#include <iostream>

#include <stdexcept>
#include <QDebug>
#include <QFileInfo>
#include <QDir>
#include <QCoreApplication>
#include <QSqlError>
#include <QSqlQuery>
#include <QVariant>

namespace anatomydb {

void init(std::string const& databaseFile)
{
    QSqlDatabase db = QSqlDatabase::addDatabase("QSQLITE");

    QString _databaseFile;
    if (databaseFile.empty())
        _databaseFile = QDir(QCoreApplication::applicationDirPath()).filePath("anatomyDB.sqlite");
    else
        _databaseFile = QString::fromStdString(databaseFile);

    if (!QFileInfo().exists(_databaseFile))
        throw std::runtime_error("AnatomyDB: database not found - " + _databaseFile.toStdString());

    db.setDatabaseName(_databaseFile);
    if (!db.open())
        throw std::runtime_error(db.lastError().text().toStdString());
}

unsigned int getEntityId(std::string const& name)
{
    QSqlQuery query;
    query.prepare("SELECT id FROM entity WHERE entity.name=:name");
    query.bindValue(":name", QString::fromStdString(name));
    query.exec();
    if (query.next())
        return query.value(0).toUInt();
    query.prepare("SELECT entity FROM synonym WHERE synonym=:name");
    query.bindValue(":name", QString::fromStdString(name));
    query.exec();
    if (!query.next())
        throw std::runtime_error("anatomyDB: unknown name "+name);
    return query.value(0).toUInt();
}

bool exists(std::string const& name)
{
    QSqlQuery query;
    query.prepare("SELECT name FROM entity WHERE entity.name=:name");
    query.bindValue(":name", QString::fromStdString(name));
    query.exec();
    if (query.next())
        return true;
    query.prepare("SELECT entity FROM synonym WHERE synonym=:name");
    query.bindValue(":name", QString::fromStdString(name));
    query.exec();
    return query.next();
}

std::string getReferenceName(std::string const& name)
{
    QSqlQuery query;
    query.prepare("SELECT name FROM entity WHERE entity.name=:name");
    query.bindValue(":name", QString::fromStdString(name));
    query.exec();
    if (query.next())
        return name;

    query.prepare("SELECT entity.name FROM entity,synonym WHERE entity.id=synonym.entity AND synonym=:name");
    query.bindValue(":name", QString::fromStdString(name));
    query.exec();
    if (!query.next())
        throw std::runtime_error("anatomyDB: unknown name "+name);
    return query.value(0).toString().toStdString();
}

std::string getReferenceNameNoThrow(std::string const& name)
{
    try {
        return getReferenceName(name);
    }
    catch(...) {
        return "";
    }
}

std::vector<std::string> getSynonymList(std::string const& name)
{
    std::vector<std::string> synonymList;
    synonymList.push_back(getReferenceName(name));

    QSqlQuery query;
    query.prepare("SELECT synonym FROM synonym WHERE synonym.entity=:id");
    query.bindValue(":id", getEntityId(synonymList.front()));
    query.exec();
    while (query.next())
        synonymList.push_back(query.value(0).toString().toStdString());

    return synonymList;
}

std::string getEntityDescription(std::string const& name)
{
    QSqlQuery query;
    query.prepare("SELECT entity.description FROM entity WHERE entity.id=:id");
    query.bindValue(":id", getEntityId(name));
    query.exec();
    if (query.next())
        return query.value(0).toString().toStdString();
    return "";
}

bool isEntitySubClassOf(std::string const& name, std::string const& className)
{
    if (!exists(name))
        return false;
    if (!exists(className))
        return false;
    QSqlQuery query;
    query.prepare("SELECT * FROM subClassOf WHERE subClassOf.entity=:entityId AND subClassOf.subClassOf=:classId");
    query.bindValue(":classId", getEntityId(className));
    query.bindValue(":entityId", getEntityId(name));
    query.exec();
    return query.next();
}

bool isAnatomicalEntity(std::string const& name)
{
    return isEntitySubClassOf(name,"Anatomical_entity");
}

bool isBone(std::string const& name)
{
    return isEntitySubClassOf(name,"Bone");
}

bool isLandmark(std::string const& name)
{
    return isEntitySubClassOf(name,"Landmark");
}

std::vector<std::string> getSubClassOfList(std::string const& className)
{
    std::vector<std::string> entityList;
    QSqlQuery query;
    query.prepare("SELECT name FROM entity,subClassOf WHERE subClassOf.subClassOf=:classId AND entity.id=subclassOf.entity");
    query.bindValue(":classId", getEntityId(className));
    query.exec();
    while (query.next())
        entityList.push_back(query.value(0).toString().toStdString());
    return entityList;
}

std::vector<std::string> getParentClassList(std::string const& name)
{
    std::vector<std::string> parentClassList;

    QSqlQuery query;
    query.prepare("SELECT entity.name FROM entity,subClassOf "
                  "WHERE subClassOf.entity=:id AND entity.id=subClassOf.subClassOf");
    query.bindValue(":id", getEntityId(name));
    query.exec();
    while (query.next())
        parentClassList.push_back(query.value(0).toString().toStdString());

    return parentClassList;
}

// internal non recursive version
bool _isEntityPartOf(std::string const& entity, std::string const& parent)
{
    QSqlQuery query;
    query.prepare("SELECT entity FROM partOf "
                  "WHERE partOf.entity=:entityId "
                  "AND partOf.partOf=:partId");
    query.bindValue(":entityId", getEntityId(entity));
    query.bindValue(":partId", getEntityId(parent));
    query.exec();
    return query.next();
}

bool isEntityPartOf(std::string const& entity, std::string const& parent, bool recursive)
{
    if (!recursive)
        return _isEntityPartOf(entity, parent);
    else
        throw std::runtime_error("Not implemented");
}

std::vector<std::string> getPartOfList(std::string const& name, const std::string &className)
{
    std::vector<std::string> partOfList;

    QSqlQuery query;
    query.prepare("SELECT entity.name FROM entity,partOf,subClassOf "
                  "WHERE partOf.entity=:id "
                  "AND subClassOf.entity=partOf.partOf AND subClassOf.subClassOf=:classId "
                  "AND partOf.partOf=entity.id");
    query.bindValue(":id", getEntityId(name));
    query.bindValue(":classId", getEntityId(className));
    query.exec();
    while (query.next())
        partOfList.push_back(query.value(0).toString().toStdString());

    return partOfList;
}

std::vector<std::string> getSubPartOfList(std::string const& name, const std::string &className)
{
    std::vector<std::string> subPartOfList;

    QSqlQuery query;
    query.prepare("SELECT entity.name FROM entity,partOf,subClassOf "
                  "WHERE partOf.partOf=:id "
                  "AND subClassOf.entity=partOf.entity AND subClassOf.subClassOf=:classId "
                  "AND partOf.entity=entity.id");
    query.bindValue(":id", getEntityId(name));
    query.bindValue(":classId", getEntityId(className));
    query.exec();
    while (query.next())
        subPartOfList.push_back(query.value(0).toString().toStdString());

    return subPartOfList;
}

std::vector<std::string> getEntityBibliographyList(std::string const& name)
{
    std::vector<std::string> bibliographyList;
    QSqlQuery query;
    query.prepare("SELECT entity.name FROM entity,fromBibliography "
                  "WHERE fromBibliography.entity=:id AND entity.id=fromBibliography.fromBibliography");
    query.bindValue(":id", getEntityId(name));
    query.exec();
    while (query.next())
        bibliographyList.push_back(query.value(0).toString().toStdString());

    return bibliographyList;
}

std::vector<std::string> getLandmarkBoneList(std::string const& name)
{
    std::vector<std::string> entityList;
    QSqlQuery query;
    query.prepare("SELECT entity.name FROM entity,partOf,subClassOf "
                  "WHERE partOf.entity=:id AND entity.id=partOf.partOf "
                  "AND subClassOf.entity=partOf.partOf AND subClassOf.subClassOf=:boneClassId" );
    query.bindValue(":id", getEntityId(name));
    query.bindValue(":boneClassId", getEntityId("Bone"));
    query.exec();
    while (query.next()) {
        entityList.push_back(query.value(0).toString().toStdString());
        query.bindValue(":id", getEntityId(entityList.back()));
        query.exec();
    }
    return entityList;
}

void getSubClassOfList(std::string const& className, std::vector<std::string> &entityList)
{
    entityList.clear();
    QSqlQuery query;
    query.prepare("SELECT entity.name FROM entity,subClassOf "
                  "WHERE subClassOf.subClassOf=:classId AND subClassOf.entity=entity.id");
    query.bindValue(":classId", getEntityId(className));
    query.exec();
    while (query.next())
        entityList.push_back(query.value(0).toString().toStdString());
}

void getAnatomicalEntityList(std::vector<std::string> &entityList)
{
    getSubClassOfList("Anatomical_entity", entityList);
}

void getLandmarkList(std::vector<std::string> &landmarkList)
{
    getSubClassOfList("Landmark", landmarkList);
}

void getJointList(std::vector<std::string> &jointList)
{
    getSubClassOfList("Joint", jointList);
}

std::list<std::string> getSubClassOfFromBibliographyList(std::string const& className, std::string const& bibliography)
{
    std::list<std::string> entityList;
    QSqlQuery query;
    query.prepare("SELECT entity.name FROM entity,subClassOf,fromBibliography "
                  "WHERE subClassOf.entity=fromBibliography.entity "
                  "AND entity.id=subClassOf.entity "
                  "AND subClassOf.subClassOf=:classId AND fromBibliography.fromBibliography=:bibliographyId");
    query.bindValue(":classId", getEntityId(className));
    query.bindValue(":bibliographyId", getEntityId(bibliography));
    query.exec();
    while (query.next())
        entityList.push_back(query.value(0).toString().toStdString());
    return entityList;
}

} // anatomydb
