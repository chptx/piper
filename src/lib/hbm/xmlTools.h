#include <set>
#include <vector>

#include <tinyxml/tinyxml2.h>
#include "Node.h"
#include "IMeshComponent.h"

/** \defgroup hbm_xmlTools
 * Some xml parsing/serializing re-usable functions
 * @{
 */

namespace piper {
namespace hbm {

void parseIds(std::vector<Id>& idCont, tinyxml2::XMLElement* element);
void parseIds(std::set<Id>& idCont, tinyxml2::XMLElement* element);
void parsePoint3d(std::vector<Nodecoord>& point3dCont, tinyxml2::XMLElement* element);
void parseValue(std::vector<double>& valueCont, tinyxml2::XMLElement* element);

void parseNames(std::set<std::string>& nameCont, tinyxml2::XMLElement* element);

void serializeIds(tinyxml2::XMLElement* element, std::set<Id> const& idCont);
void serializePoint3d(tinyxml2::XMLElement* element, std::vector<Nodecoord> const& point3dCont);
void serializeValue(tinyxml2::XMLElement* element, std::vector<double> const& valueCont);

}
}

/** @} */
