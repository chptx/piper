#include "Landmark.h"

#include <exception>

#include "xmlTools.h"
#include "FEModel.h"

namespace piper {
namespace hbm {

Landmark::Landmark()
{}

Landmark::Landmark(std::string const& name, Type type)
    : m_name(name), m_type(type)
{}

Landmark::Landmark(tinyxml2::XMLElement* element)
{
    parseXml(element);
}

void Landmark::parseXml(tinyxml2::XMLElement* element)
{
    if(element && element->Attribute("type")){
        setLandmarkType(element->Attribute("type"));
    }

    m_name = element->FirstChildElement("name")->GetText();

    parseIds(this->node, element->FirstChildElement("node"));
    parseIds(this->groupNode, element->FirstChildElement("groupNode"));
}

void Landmark::serializeXml(tinyxml2::XMLElement* element) const
{
    std::string type;
    if(getLandmarkTypeString(type)){
        element->SetAttribute("type",type.c_str());
    }
    tinyxml2::XMLElement* xmlName = element->GetDocument()->NewElement("name");
    xmlName->SetText(name().c_str());
    element->InsertEndChild(xmlName);

    tinyxml2::XMLElement* xmlIds;
    if (!this->node.empty()) {
        xmlIds = element->GetDocument()->NewElement("node");
        serializeIds(xmlIds, this->node);
        element->InsertEndChild(xmlIds);
    }
    if (!this->groupNode.empty()) {
        xmlIds = element->GetDocument()->NewElement("groupNode");
        serializeIds(xmlIds, this->groupNode);
        element->InsertEndChild(xmlIds);
    }
}

Coord Landmark::position(FEModel const& fem) const
{
    switch(type()) {
    case Type::POINT:
        if (node.size()!=1)
            throw std::runtime_error("Cannot compute landmark position");
        return fem.getNode(*node.begin()).get();
    case Type::SPHERE:
        throw std::runtime_error("Not implemented");
    case Type::BARYCENTER:
        throw std::runtime_error("Not implemented");
    }
}

bool Landmark::getLandmarkTypeString(std::string& iLandmarkType) const{
    switch(m_type){
    case Type::POINT : {
            iLandmarkType = "point";
            return true;}
        case Type::SPHERE : {
            iLandmarkType = "sphere";
            return true;}
        case Type::BARYCENTER : {
            iLandmarkType = "barycenter";
            return true;}
    }
}

void Landmark::setLandmarkType(const char* type){
    if(!type)
        throw std::runtime_error("Unknown Landmark type");

    std::string typeStr(type);
    std::transform(typeStr.begin(), typeStr.end(), typeStr.begin(), ::tolower);
    if(!typeStr.compare("point")){
        m_type=Type::POINT;
        return;}
    if(!typeStr.compare("sphere")){
        m_type=Type::SPHERE;
        return;}
    if(!typeStr.compare("barycenter")){
        m_type=Type::BARYCENTER;
        return;}
    throw std::runtime_error("Unknown Landmark type");
}

}
}

