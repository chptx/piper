#include <string>
#include <QSqlDatabase>

namespace piper {
namespace anatomydb {

void init(std::string const& databaseFile="");
bool isBone(std::string const& entity);


} // anatomydb
} // piper
