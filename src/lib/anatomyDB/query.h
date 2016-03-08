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
 * \note
 * The queries look for entity name in synonyms, but the result contains only reference name(s).
 * This is the responsability of the user to get the synonyms of the result if needed using getSynonymList(std::string const& name).
 * @{
 */

/** Initialize the the database.
 * @param databaseFile optionnal sqlite3 database file (used for testing)
 */
ANATOMYDB_EXPORT void init(std::string const& databaseFile = "");

/// @return true if \a name exists in the database (either as a reference name or a synonym)
ANATOMYDB_EXPORT bool exists(std::string const& name);

/// @return get the reference name for \a name
ANATOMYDB_EXPORT std::string getReferenceName(std::string const& name);

/// @return reference name and synonyms for \a name, \a name is searched in synonyms too, reference name is returned first
ANATOMYDB_EXPORT std::vector<std::string> getSynonymList(std::string const& name);

/// @returns description for \a name
ANATOMYDB_EXPORT std::string getEntityDescription(std::string const& name);

/// Is \a name subclass of \a className ?
ANATOMYDB_EXPORT bool isEntitySubClassOf(std::string const& name, std::string const& className);

/// Is \a name an anatomical entity ?
ANATOMYDB_EXPORT bool isAnatomicalEntity(std::string const& name);

/// Is \a name a bone ?
ANATOMYDB_EXPORT bool isBone(std::string const& name);

/// Is \a name a landmark ?
ANATOMYDB_EXPORT bool isLandmark(std::string const& name);

/// @return list parent classes of \a name
ANATOMYDB_EXPORT std::vector<std::string> getParentClassList(std::string const& name);

/// @return list of entities which \a name is part of and are of class \a className
ANATOMYDB_EXPORT std::vector<std::string> getPartOfList(std::string const& name, std::string const& className);

/// @return list of entities sub part of \a name and are of class \a className
ANATOMYDB_EXPORT std::vector<std::string> getSubPartOfList(std::string const& name, std::string const& className);

/// @return bibliography entries for entity \a name
ANATOMYDB_EXPORT std::vector<std::string> getEntityBibliographyList(std::string const& name);

/// @return the list of entities to which landmark \a name belongs (partOf relation)
ANATOMYDB_EXPORT std::vector<std::string> getLandmarkBoneList(std::string const& name);

/** get entities that are subClass of \a className
 * result is output in \a entityList
 */
ANATOMYDB_EXPORT void getSubClassOfList(std::string className, std::vector<std::string> &entityList);

/// get all anatomical entities in \a entityList
ANATOMYDB_EXPORT void getAnatomicalEntityList(std::vector<std::string> &entityList);

/// get all joints in \a jointList
ANATOMYDB_EXPORT void getJointList(std::vector<std::string> &jointList);

/// get all landmarks in \a landmarkList
ANATOMYDB_EXPORT void getLandmarkList(std::vector<std::string> &landmarkList);

/** \todo subClassOf relation could be defined between classes, either update subClass queries or implement a database "saturation" to add implicit relations
 */

/*! @} */

} // anatomydb
} // piper

#endif // PIPER_ANATOMYDB_QUERY_H
