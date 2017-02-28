#include "xmlTools.h"
#include <iomanip>
#include <limits>
#include <sstream>

namespace piper {
namespace hbm {

void parseCoord(Coord& point3d, const tinyxml2::XMLElement* element)
{
    if (element != nullptr && element->GetText() != nullptr) {
        Coord coord;
        std::stringstream elemCoords(element->GetText());
        if (elemCoords >> coord[0] && elemCoords >> coord[1] && elemCoords >> coord[2])
            point3d = coord;
        else {
            std::ostringstream ss;
            ss << "parseCoord: Error when parsing element " << element->Name() << " - invalid data: " << element->GetText();
            throw std::runtime_error(ss.str());
        }
    }
    else {
        std::ostringstream ss;
        ss << "parseCoord: Error when parsing element " << element->Name() << " - no data";
        throw std::runtime_error(ss.str());
    }
}

void parseVecCoord(std::vector<Coord>& point3dCont, const tinyxml2::XMLElement* element)
{
    if (element != nullptr && element->GetText() != nullptr) {
        double coords[3];
        std::istringstream elemCoords(element->GetText());
        while(elemCoords >> coords[0] && elemCoords >> coords[1] && elemCoords >> coords[2]){
            point3dCont.push_back(Coord(coords[0],coords[1],coords[2]));
        }
    }
}

void serializeCoord(tinyxml2::XMLElement* element, Coord const& point3d)
{
    std::ostringstream ss;
    ss<<std::setprecision(std::numeric_limits<double>::digits10 + 1); //TODO : template double / float ?
    ss << point3d;
    element->SetText(ss.str().c_str());
}

void serializeVecCoord(tinyxml2::XMLElement* element, std::vector<Coord> const& point3dCont)
{
    std::ostringstream ids;
    int count=1;
    ids<<std::setprecision(std::numeric_limits<double>::digits10 + 1); //TODO : template double / float ?
    for (Coord const& coord : point3dCont) {
        ids << coord(0) << " " << coord(1) << " " << coord(2) << "  \n";
    //if(count%NB_MAX_ELEMENT_PER_LINE==0)
    //        ids<<"\n";
    }
    element->SetText(ids.str().c_str());
}

void serializeVecCoord(tinyxml2::XMLElement* element, std::vector<Coord> const& point3dCont, VId const& vid) {
    std::ostringstream ids;
    int count = 1;
    ids << std::setprecision(std::numeric_limits<double>::digits10 + 1); //TODO : template double / float ?
    for (Coord const& coord : point3dCont) {

        ids << vid[count - 1] << " " << coord(0) << " " << coord(1) << " " << coord(2) << "\n";
        count++;
        //if (count%NB_MAX_ELEMENT_PER_LINE == 0)
        //    ids << "\n";
    }
    element->SetText(ids.str().c_str());
}

}
}
