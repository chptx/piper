#include "parseTools.h"

#include <sstream>

namespace piper {
namespace hbm {

void parseIds(std::set<Id>& idCont, tinyxml2::XMLElement* element)
{
    if (element != nullptr) {
        Id id;
        std::stringstream ids(element->GetText());
        while(ids >> id)
            idCont.insert(id);
    }
}

}
}

