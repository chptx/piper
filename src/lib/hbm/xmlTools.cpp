#include "xmlTools.h"

#include <sstream>

namespace piper {
namespace hbm {

void parseIds(std::set<Id>& idCont, tinyxml2::XMLElement* element)
{
    if (element != nullptr && element->GetText() != nullptr) {
        Id id;
        std::stringstream ids(element->GetText());
        while(ids >> id)
            idCont.insert(id);
    }
}

void parseNames(std::set<std::string>& nameCont, tinyxml2::XMLElement* element)
{
    if (element != nullptr && element->GetText() != nullptr) {
        std::string name;
        std::stringstream names(element->GetText());
        while(names >> name)
            nameCont.insert(name);
    }
}

void serializeIds(tinyxml2::XMLElement* element, std::set<Id> const& idCont)
{
    std::stringstream ids;
    for (std::set<Id>::const_iterator it=idCont.begin(); it!=idCont.end(); ++it)
        ids << *it << " ";
    element->SetText(ids.str().c_str());
}

}
}

