#include "Landmark.h"

#include <exception>

#include "xmlTools.h"
#include "FEModel.h"
#include "Helper.h"

namespace piper {
namespace hbm {


Landmark::Landmark() {}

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
    VCoord allCoord;
    gatherNodesCoord(fem, allCoord);
    switch(type()) {
    case Type::POINT: {
        if (allCoord.size()!=1)
            throw std::runtime_error("Cannot compute position - landmark: "+name());
        return allCoord[0];
    }
    case Type::SPHERE: {
        if (allCoord.size()<4)
            throw std::runtime_error("Cannot compute position - landmark: "+name());
        Coord position; double radius;
        fitSphere(allCoord, position, radius);
        return position;
    }
    case Type::BARYCENTER: {
        if (allCoord.empty())
            throw std::runtime_error("Cannot compute position - landmark: "+name());
        Coord position = allCoord[0];
        for (unsigned int i=1; i<allCoord.size(); ++i)
            position += allCoord[i];
        position /= allCoord.size();
        return position;
    }
    case Type::IITD_WORKAROUND_GOUPNODE: {
        if (allCoord.empty())
            throw std::runtime_error("Cannot compute position - landmark: " + name());
        return allCoord[0];
    }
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
        case Type::IITD_WORKAROUND_GOUPNODE: {
            iLandmarkType = "iitd_workaround_groupnode";
            return true; }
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
    if (!typeStr.compare("iitd_workaround_groupnode")){
        m_type = Type::IITD_WORKAROUND_GOUPNODE;
        return;
    }
    throw std::runtime_error("Unknown Landmark type");
}

void Landmark::gatherNodesCoord(FEModel const& fem, VCoord& coords) const
{
    for (SId::const_iterator it=node.begin(); it!=node.end(); ++it)
        coords.push_back(fem.getNode(*it).get());
    for (SId::const_iterator it1=groupNode.begin(); it1!=groupNode.end(); ++it1) {
        const VId& currentGroupNode = fem.getGroupNode(*it1).get();
        for (VId::const_iterator it2=currentGroupNode.begin(); it2!=currentGroupNode.end(); ++it2)
            coords.push_back(fem.getNode(*it2).get());
    }
}

}
}

