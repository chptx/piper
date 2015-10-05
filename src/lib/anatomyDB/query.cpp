#include "query.h"

#include <stdexcept>
#include <QDebug>
#include <QFileInfo>
#include <QCoreApplication>
#include <QSqlError>
#include <QSqlQuery>
#include <QVariant>

namespace piper {
namespace anatomydb {

void init(std::string const& databaseFile)
{
    QSqlDatabase db = QSqlDatabase::addDatabase("QSQLITE");

    QString _databaseFile;
    if (databaseFile.empty())
        _databaseFile = QCoreApplication::applicationDirPath()+"anatomyDB.sqlite";
    else
        _databaseFile = QString::fromStdString(databaseFile);

    if (!QFileInfo().exists(_databaseFile))
        throw std::runtime_error("AnatomyDB: database not found - " + _databaseFile.toStdString());

    db.setDatabaseName(_databaseFile);
    if (!db.open())
        throw std::runtime_error(db.lastError().text().toStdString());
}

bool isEntityOrSynonymSubClassOf(std::string const& name, std::string const& entityClass)
{
    QSqlQuery query;
    query.prepare("SELECT * FROM subClassOf,synonym WHERE (subClassOf.entity=synonym.entity AND synonym.synonym=:name AND subClassOf.subClassOf = :class) OR (subClassOf.entity=:name AND subClassOf.subClassOf = :class)");
    query.bindValue(":class", QString::fromStdString(entityClass));
    query.bindValue(":name", QString::fromStdString(name));
    query.exec();
    return query.next();
}

bool isBone(std::string const& name)
{
    return isEntityOrSynonymSubClassOf(name,"Bone");
}

bool isLandmark(std::string const& name)
{
    return isEntityOrSynonymSubClassOf(name,"Landmark");
}

std::vector<std::string> getLandmarkEntityList(std::string const& name)
{
    std::vector<std::string> entityList;
    QSqlQuery query;
    query.prepare("SELECT partOf.partOf FROM entity,partOf,subClassOf "
                  "WHERE entity.name=:name "
                  "AND subClassOf.entity=entity.name AND subClassOf.subClassOf='Landmark' "
                  "AND partOf.entity=entity.name;");
    query.bindValue(":name", QString::fromStdString(name));
    query.exec();
    while (query.next()) {
        entityList.push_back(query.value(0).toString().toStdString());
        query.prepare("SELECT partOf.partOf FROM partOf WHERE partOf.entity=:entity");
        query.bindValue(":entity", QString::fromStdString(entityList.back()));
        query.exec();
    }

    return entityList;
}

} // anatomydb
} // piper
