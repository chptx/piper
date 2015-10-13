#ifndef PIPER_ANATOMYDB_CHECK_H
#define PIPER_ANATOMYDB_CHECK_H

#include <string>
#include <vector>

namespace piper {
namespace anatomydb {

/** This function check for synonym/entity name duplication.
 * There is no database lowlevel constraint mechanism to enforce the unicity of {enttity.name, synonym.synonym}
 * \todo Would it be possible to enforce such constraint using the CHECK clause in the synonym CREATE TABLE ?
 */
bool checkSynonymUnicity();

} // anatomydb
} // piper

#endif // PIPER_ANATOMYDB_CHECK_H
