#include "query.h"

#include <stdexcept>
#include <QDebug>
#include <QFileInfo>
#include <QCoreApplication>
#include <QSqlError>
#include <QSqlQuery>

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


bool isBone(std::string const& entity)
{
    QSqlQuery query;
    query.prepare("SELECT name FROM entity,subclassOf WHERE entity.name=:entity AND entity.name=subClassOf.entity AND subClassOf.subClassOf = 'Bone'");
    query.bindValue(":entity", QString::fromStdString(entity));
    query.exec();
    return query.next();
}

} // anatomydb
} // piper
