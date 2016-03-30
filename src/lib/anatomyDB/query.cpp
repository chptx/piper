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

    query.prepare("SELECT entity FROM synonym WHERE synonym=:name");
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
    query.prepare("SELECT synonym.synonym FROM synonym WHERE synonym.entity=:name");
    query.bindValue(":name", QString::fromStdString(synonymList.front()));
    query.exec();
    while (query.next())
        synonymList.push_back(query.value(0).toString().toStdString());

    return synonymList;
}

std::string getEntityDescription(std::string const& name)
{
    QSqlQuery query;
    query.prepare("SELECT entity.description FROM entity WHERE entity.name=:name");
    query.bindValue(":name", QString::fromStdString(getReferenceName(name)));
    query.exec();
    if (query.next())
        return query.value(0).toString().toStdString();
    return "";
}

bool isEntitySubClassOf(std::string const& name, std::string const& className)
{
    if (!exists(name))
        return false;
    QSqlQuery query;
    query.prepare("SELECT * FROM subClassOf WHERE subClassOf.entity=:name AND subClassOf.subClassOf = :class");
    query.bindValue(":class", QString::fromStdString(className));
    query.bindValue(":name", QString::fromStdString(getReferenceName(name)));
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
    query.prepare("SELECT subClassOf.entity FROM subClassOf WHERE subClassOf.subClassOf=:className");
    query.bindValue(":className", QString::fromStdString(className));
    query.exec();
    while (query.next())
        entityList.push_back(query.value(0).toString().toStdString());
    return entityList;
}

std::vector<std::string> getParentClassList(std::string const& name)
{
    std::vector<std::string> parentClassList;

    QSqlQuery query;
    query.prepare("SELECT subClassOf.subClassOf FROM subClassOf WHERE subClassOf.entity=:name");
    query.bindValue(":name", QString::fromStdString(getReferenceName(name)));
    query.exec();
    while (query.next())
        parentClassList.push_back(query.value(0).toString().toStdString());

    return parentClassList;
}

std::vector<std::string> getPartOfList(std::string const& name, const std::string &className)
{
    std::vector<std::string> partOfList;

    QSqlQuery query;
    query.prepare("SELECT partOf.partOf FROM partOf,subClassOf WHERE partOf.entity=:name "
                  "AND subClassOf.entity=partOf.partOf AND subClassOf.subClassOf=:class");
    query.bindValue(":name", QString::fromStdString(getReferenceName(name)));
    query.bindValue(":class", QString::fromStdString(className));
    query.exec();
    while (query.next())
        partOfList.push_back(query.value(0).toString().toStdString());

    return partOfList;
}

std::vector<std::string> getSubPartOfList(std::string const& name, const std::string &className)
{
    std::vector<std::string> subPartOfList;

    QSqlQuery query;
    query.prepare("SELECT partOf.entity FROM partOf,subClassOf WHERE partOf.partOf=:name "
                  "AND subClassOf.entity=partOf.entity AND subClassOf.subClassOf=:class");
    query.bindValue(":name", QString::fromStdString(getReferenceName(name)));
    query.bindValue(":class", QString::fromStdString(className));
    query.exec();
    while (query.next())
        subPartOfList.push_back(query.value(0).toString().toStdString());

    return subPartOfList;
}

std::vector<std::string> getEntityBibliographyList(std::string const& name)
{
    std::vector<std::string> bibliographyList;
    QSqlQuery query;
    query.prepare("SELECT fromBibliography FROM fromBibliography WHERE fromBibliography.entity=:name");
    query.bindValue(":name", QString::fromStdString(getReferenceName(name)));
    query.exec();
    while (query.next())
        bibliographyList.push_back(query.value(0).toString().toStdString());

    return bibliographyList;
}

std::vector<std::string> getLandmarkBoneList(std::string const& name)
{
    std::vector<std::string> entityList;
    QSqlQuery query;
    query.prepare("SELECT partOf.partOf FROM partOf,subClassOf "
                  "WHERE partOf.entity=:name "
                  "AND subClassOf.entity=partOf.partOf AND subClassOf.subClassOf='Bone'" );
    query.bindValue(":name", QString::fromStdString(getReferenceName(name)));
    query.exec();
    while (query.next()) {
        entityList.push_back(query.value(0).toString().toStdString());
        query.bindValue(":name", QString::fromStdString(entityList.back()));
        query.exec();
    }
    return entityList;
}

void getSubClassOfList(std::string const& className, std::vector<std::string> &entityList)
{
    entityList.clear();
    QSqlQuery query;
    query.prepare("SELECT subClassOf.entity FROM subClassOf WHERE subClassOf.subClassOf=:className");
    query.bindValue(":className", QString::fromStdString(className));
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
    query.prepare("SELECT subClassOf.entity FROM subClassOf,fromBibliography "
                  "WHERE subClassOf.entity=fromBibliography.entity "
                  "AND subClassOf.subClassOf=:className AND fromBibliography.fromBibliography=:bibliography");
    query.bindValue(":className", QString::fromStdString(className));
    query.bindValue(":bibliography", QString::fromStdString(bibliography));
    query.exec();
    while (query.next())
        entityList.push_back(query.value(0).toString().toStdString());
    return entityList;
}

} // anatomydb
