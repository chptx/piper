#include "xmlTools.h"
#include <iomanip> 
#include <limits>
#include <sstream>

namespace piper {
namespace hbm {

void parseIds(SId& idCont, tinyxml2::XMLElement* element)
{
    if (element != nullptr && element->GetText() != nullptr) {
        Id id;
        std::stringstream ids(element->GetText());
        while(ids >> id)
            idCont.insert(id);
    }
}

void parseIds(VId& idCont, tinyxml2::XMLElement* element)
{
    if (element != nullptr && element->GetText() != nullptr) {
        Id id;
        std::stringstream ids(element->GetText());
        while(ids >> id)
            idCont.push_back(id);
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

 void parseValue(std::vector<double>& valueCont, tinyxml2::XMLElement* element)
{
    if (element != nullptr && element->GetText() != nullptr) {
        double value;
        std::stringstream elemValue(element->GetText());
        while(elemValue >> value){
            valueCont.push_back(value);
        }
    }
}

void parseValue(std::vector<bool>& valueCont, tinyxml2::XMLElement* element)
{
    if (element != nullptr && element->GetText() != nullptr) {
        bool value;
        std::stringstream elemValue(element->GetText());
        while(elemValue >> value){
            valueCont.push_back(value);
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

void parseNames(std::vector<std::string>& nameCont, tinyxml2::XMLElement* element)
{
    if (element != nullptr && element->GetText() != nullptr) {
        std::string name;
        std::stringstream names(element->GetText());
        while(names >> name)
            nameCont.push_back(name);
    }
}

void serializeIds(tinyxml2::XMLElement* element, SId const& idCont)
{
    std::stringstream ids;
    int count=1;
    for (SId::const_iterator it=idCont.begin(); it!=idCont.end(); ++it, ++count){
        ids << *it << " ";
        if(count%NB_MAX_ELEMENT_PER_LINE==0)
            ids<<"\n";
    }
    element->SetText(ids.str().c_str());
}

void serializeIds(tinyxml2::XMLElement* element, VId const& idCont)
{
    std::stringstream ids;
    int count=1;
    for (VId::const_iterator it=idCont.begin(); it!=idCont.end(); ++it, ++count){
        ids << *it << " ";
    if(count%NB_MAX_ELEMENT_PER_LINE==0)
            ids<<"\n";
    }
    element->SetText(ids.str().c_str());
}

void serializePoint3d(tinyxml2::XMLElement* element, std::vector<Nodecoord> const& point3dCont)
{
    std::stringstream ids;
    int count=1;
    ids<<std::setprecision(std::numeric_limits<double>::digits10 + 1); //TODO : template double / float ?
    for (std::vector<Nodecoord>::const_iterator it=point3dCont.begin(); it!=point3dCont.end(); ++it, ++count){
        ids << *it << " ";
    if(count%NB_MAX_ELEMENT_PER_LINE==0)
            ids<<"\n";
    }
    element->SetText(ids.str().c_str());
}


void serializeValue(tinyxml2::XMLElement* element, std::vector<double> const& valueCont)
{
    std::stringstream values;
    int count=1;
    for (std::vector<double>::const_iterator it=valueCont.begin(); it!=valueCont.end(); ++it, ++count){
        values << *it << " ";
    if(count%NB_MAX_ELEMENT_PER_LINE==0)
            values<<"\n";
    }
    element->SetText(values.str().c_str());
}

void serializeValue(tinyxml2::XMLElement* element, std::vector<bool> const& valueCont)
{
    std::stringstream values;
    int count=1;
    for (std::vector<bool>::const_iterator it=valueCont.begin(); it!=valueCont.end(); ++it, ++count){
        values << *it << " ";
    if(count%NB_MAX_ELEMENT_PER_LINE==0)
            values<<"\n";
    }
    element->SetText(values.str().c_str());
}

void serializeStr(tinyxml2::XMLElement* element, std::vector<std::string> const& valueCont)
{
    std::stringstream values;
    int count=1;
    for (std::vector<std::string>::const_iterator it=valueCont.begin(); it!=valueCont.end(); ++it, ++count){
        values << *it << " ";
    if(count%NB_MAX_ELEMENT_PER_LINE==0)
            values<<"\n";
    }
    element->SetText(values.str().c_str());
}

}
}
