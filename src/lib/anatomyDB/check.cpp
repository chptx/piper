#include "check.h"

#include <iostream>

#include <QVariant>
#include <QSqlQuery>

namespace piper {
namespace anatomydb {

bool checkSynonymUnicity()
{
    QSqlQuery query;
    query.prepare("SELECT entity.name,synonym.synonym FROM entity,synonym WHERE entity.name=synonym.synonym");
    query.exec();
    if (!query.next())
        return true;
    else {
        do {
            std::cerr << "entity: " << query.value(0).toString().toStdString() << " synonym: " << query.value(1).toString().toStdString() << std::endl;
        } while (query.next());
        return false;
    }
}

}
}
