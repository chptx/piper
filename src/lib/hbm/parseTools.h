#include <set>

#include <tinyxml/tinyxml2.h>

#include "IMeshComponent.h"

namespace piper {
namespace hbm {

void parseIds(std::set<Id>& idCont, tinyxml2::XMLElement* element);

}
}

