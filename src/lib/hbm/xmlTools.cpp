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


void parsePoint3d(std::vector<Nodecoord>& point3dCont, tinyxml2::XMLElement* element)
{
    if (element != nullptr && element->GetText() != nullptr) {
        double coords[3];
        std::stringstream elemCoords(element->GetText());
        while(elemCoords >> coords[0] && elemCoords >> coords[1] && elemCoords >> coords[2]){
            point3dCont.push_back(Nodecoord(coords[0],coords[1],coords[2]));
        }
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

void serializePoint3d(tinyxml2::XMLElement* element, std::vector<Nodecoord> const& point3dCont)
{
    std::stringstream ids;
    for (std::vector<Nodecoord>::const_iterator it=point3dCont.begin(); it!=point3dCont.end(); ++it)
        ids << *it << " ";
    element->SetText(ids.str().c_str());
}

}
}
