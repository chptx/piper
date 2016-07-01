#ifndef PIPER_ANATOMYDB_CHECK_H
#define PIPER_ANATOMYDB_CHECK_H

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

namespace anatomydb {

/// TODO check that all entities in the synonym column are subclass of Synonym
ANATOMYDB_EXPORT bool checkSynonym();

/** This function check for synonym/entity name duplication.
 * There is no database lowlevel constraint mechanism to enforce the unicity of {enttity.name, synonym.synonym}
 * \todo Would it be possible to enforce such constraint using the CHECK clause in the synonym CREATE TABLE ?
 */
ANATOMYDB_EXPORT bool checkSynonymUnicity();

/// TODO
//ANATOMYDB_EXPORT bool checkFrameExistance();

/// TODO check that all entities in the fromBibliography column are subclass of Bibliographiy
ANATOMYDB_EXPORT bool checkBibliography();

/// TODO check bibliography refers to a single entity (the reference entity or its synonym)
//ANATOMYDB_EXPORT bool checkBibliographyUnicity();

///TODO check the partOf relation describes a tree for each class (except joint)
ANATOMYDB_EXPORT bool checkTreePartOf();

} // anatomydb

#endif // PIPER_ANATOMYDB_CHECK_H
