#include <set>

#include <tinyxml/tinyxml2.h>

#include "IMeshComponent.h"

/** \defgroup hbm_xmlTools
 * Some xml parsing/serializing re-usable functions
 * @{
 */

namespace piper {
namespace hbm {

void parseIds(std::set<Id>& idCont, tinyxml2::XMLElement* element);

void parseNames(std::set<std::string>& nameCont, tinyxml2::XMLElement* element);

void serializeIds(tinyxml2::XMLElement* element, std::set<Id> const& idCont);

}
}

/** @} */
