#include <string>
#include <vector>

namespace piper {
namespace anatomydb {

void init(std::string const& databaseFile="");

bool isEntityOrSynonymSubClassOf(std::string const& name, std::string const& entityClass);

bool isBone(std::string const& name);
bool isLandmark(std::string const& name);

std::vector<std::string> getLandmarkEntityList(std::string const& name);


} // anatomydb
} // piper
