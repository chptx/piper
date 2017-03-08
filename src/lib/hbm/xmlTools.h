#ifndef PIPER_HBM_XMLTOOLS_H
#define PIPER_HBM_XMLTOOLS_H

#include <set>
#include <vector>
#include <sstream>

#include <tinyxml/tinyxml2.h>

#include "types.h"
#define NB_MAX_ELEMENT_PER_LINE 500

namespace piper {

/** \ingroup libhbm
 * Some xml parsing/serializing re-usable functions
 * @{
 */
namespace hbm {


void parseCoord(Coord& point3d, const tinyxml2::XMLElement* element);
void parseVecCoord(std::vector<Coord>& point3dCont, const tinyxml2::XMLElement* element);

template<class ContainerType>
void parseValueCont(ContainerType& valueCont, const tinyxml2::XMLElement* element)
{
    if (element != nullptr && element->GetText() != nullptr) {
        typename ContainerType::value_type value;
        std::stringstream elemValue(element->GetText());
        while(elemValue >> value) {
            valueCont.insert(valueCont.end(), value);
        }
    }
}

void serializeCoord(tinyxml2::XMLElement* element, Coord const& point3d);
void serializeVecCoord(tinyxml2::XMLElement* element, std::vector<Coord> const& point3dCont);
void serializeVecCoord(tinyxml2::XMLElement* element, std::vector<Coord> const& point3dCont, VId const& vid);

template<class ContainerType>
void serializeValueCont(tinyxml2::XMLElement* element, ContainerType const& valueCont)
{
    std::stringstream values;
    int count=1;
    for (typename ContainerType::const_iterator it=valueCont.begin(); it!=valueCont.end(); ++it, ++count){
        values << *it << " ";
    if(count%NB_MAX_ELEMENT_PER_LINE==0)
            values<<"\n";
    }
    element->SetText(values.str().c_str());
}

}
}

#endif // PIPER_HBM_XMLTOOLS_H
