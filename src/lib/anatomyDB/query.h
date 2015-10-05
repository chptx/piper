#ifndef PIPER_ANATOMYDB_QUERY_H
#define PIPER_ANATOMYDB_QUERY_H

#include <string>
#include <vector>

namespace piper {
namespace anatomydb {

/*! \addtogroup anatomyDB Anatomy Data Base
 * @{
 */

/** Initialize the the database.
 * @param databaseFile optionnal sqlite3 database file (used for testing)
 */
void init(std::string const& databaseFile="");

bool isEntityOrSynonymSubClassOf(std::string const& name, std::string const& entityClass);

/// Is \a name a bone ? search for synonyms too
bool isBone(std::string const& name);
/// Is \a name a landmark ? search for synonyms too
bool isLandmark(std::string const& name);
/// @return the list of entities to which landmark \a name belongs (partOf relation)
std::vector<std::string> getLandmarkEntityList(std::string const& name);

/*! @} */

} // anatomydb
} // piper

#endif // PIPER_ANATOMYDB_QUERY_H
