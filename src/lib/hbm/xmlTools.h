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

void parseIds(VId& idCont, tinyxml2::XMLElement* element);
void parseIds(SId& idCont, tinyxml2::XMLElement* element);
void parsePoint3d(std::vector<Coord>& point3dCont, tinyxml2::XMLElement* element);

template<class ContainerType>
void parseValueCont(ContainerType& valueCont, tinyxml2::XMLElement* element)
{
    if (element != nullptr && element->GetText() != nullptr) {
        typename ContainerType::value_type value;
        std::stringstream elemValue(element->GetText());
        while(elemValue >> value) {
            valueCont.insert(valueCont.end(), value);
        }
    }
}

void parseNames(std::set<std::string>& nameCont, tinyxml2::XMLElement* element);
void parseNames(std::vector<std::string>& nameCont, tinyxml2::XMLElement* element);

void serializePoint3d(tinyxml2::XMLElement* element, std::vector<Coord> const& point3dCont);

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
