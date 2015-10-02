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


bool isBone(std::string const& name)
{
    QSqlQuery query;
    query.prepare("SELECT * FROM subClassOf,synonym WHERE (subClassOf.entity=synonym.entity AND synonym.synonym=:name AND subClassOf.subClassOf = 'Bone') OR (subClassOf.entity=:name AND subClassOf.subClassOf = 'Bone')");
    query.bindValue(":name", QString::fromStdString(name));
    query.exec();
    return query.next();
}

} // anatomydb
} // piper
