#ifndef PIPER_ANATOMYDB_QUERY_H
#define PIPER_ANATOMYDB_QUERY_H

#ifdef WIN32
#	ifdef anatomyDB_EXPORTS
#		define ANATOMYDB_EXPORT __declspec( dllexport )
#	else
#		define ANATOMYDB_EXPORT __declspec( dllimport )
#	endif
#else
#	define ANATOMYDB_EXPORT
#endif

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
ANATOMYDB_EXPORT void init(std::string const& databaseFile = "");

/// @return get the reference name for \a name
ANATOMYDB_EXPORT std::string getReferenceName(std::string const& name);

/// @return synonyms and reference name for \a name, \a name is searched in synonyms too, reference name is returned first
ANATOMYDB_EXPORT std::vector<std::string> getSynonymList(std::string const& name);

/// @returns description for \a name
ANATOMYDB_EXPORT std::string getEntityDescription(std::string const& name);

/// Is \a name subclass of \a className ?
ANATOMYDB_EXPORT bool isEntitySubClassOf(std::string const& name, std::string const& className);

/// Is \a name an anatomical entity ? search for synonyms too
ANATOMYDB_EXPORT bool isAnatomicalEntity(std::string const& name);

/// Is \a name a bone ? search for synonyms too
ANATOMYDB_EXPORT bool isBone(std::string const& name);

/// Is \a name a landmark ? search for synonyms too
ANATOMYDB_EXPORT bool isLandmark(std::string const& name);

ANATOMYDB_EXPORT std::vector<std::string> getSubClassOfList(std::string const& name);

ANATOMYDB_EXPORT std::vector<std::string> getPartOfList(std::string const& name);

ANATOMYDB_EXPORT std::vector<std::string> getSubPartOfList(std::string const& name);

// TODO
// ANATOMYDB_EXPORT std::vector<std::string> getReferenceName(std::string const& name);

/// @return bibliography entries for entity \a name
ANATOMYDB_EXPORT std::vector<std::string> getEntityBibliographyList(std::string const& name);

/** @return the list of entities to which landmark \a name belongs (partOf relation)
 *  @todo get synonyms too ?
 */
ANATOMYDB_EXPORT std::vector<std::string> getLandmarkBoneList(std::string const& name);

ANATOMYDB_EXPORT void getSubClassOfList(std::string className, std::vector<std::string> &entityList);

ANATOMYDB_EXPORT void getAnatomicalEntityList(std::vector<std::string> &entityList);

/// Fill \a jointList the list of joints
ANATOMYDB_EXPORT void getJointList(std::vector<std::string> &jointList);

/// Fill \a landmarkList the list of landmarks
ANATOMYDB_EXPORT void getLandmarkList(std::vector<std::string> &landmarkList);

/** @return the list of bones that are part of a joint
 */
ANATOMYDB_EXPORT std::vector<std::string> getBoneListPartOfJoint(std::string const& name);

/*! @} */

} // anatomydb
} // piper

#endif // PIPER_ANATOMYDB_QUERY_H
