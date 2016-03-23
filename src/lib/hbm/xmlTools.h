#ifndef PIPER_HBM_XMLTOOLS_H
#define PIPER_HBM_XMLTOOLS_H

#include <set>
#include <vector>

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
void parseValue(std::vector<double>& valueCont, tinyxml2::XMLElement* element);
void parseValue(std::vector<bool>& valueCont, tinyxml2::XMLElement* element);


void parseNames(std::set<std::string>& nameCont, tinyxml2::XMLElement* element);
void parseNames(std::vector<std::string>& nameCont, tinyxml2::XMLElement* element);

void serializeIds(tinyxml2::XMLElement* element, SId const& idCont);
void serializeIds(tinyxml2::XMLElement* element, VId const& idCont);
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

void serializeStr(tinyxml2::XMLElement* element, std::vector<std::string> const& valueCont);

}
}

#endif // PIPER_HBM_XMLTOOLS_H
