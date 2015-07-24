#include "Landmark.h"

#include "xmlTools.h"
#include "FEModel.h"

namespace piper {
namespace hbm {

Landmark::Landmark() {}

Landmark::Landmark(std::string const& name)
    : m_name(name)
{}


Landmark::Landmark(std::string const& name, LandmarkType type, const SId& gnid)
	: m_name(name), _landmarkType(type)
{}

std::string const& Landmark::name() const
{
    return m_name;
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

Landmark::LandmarkType Landmark::getLandmarkType(){
    return _landmarkType;
}

bool Landmark::getLandmarkTypeString(std::string& iLandmarkType) const{
    switch(_landmarkType){
    case LandmarkType::LANDMARK_POINT : {
            iLandmarkType = "point";
            return true;}
        case LandmarkType::LANDMARK_SPHERE : {
            iLandmarkType = "sphere";
            return true;}
        case LandmarkType::LANDMARK_BARYCENTER : {
            iLandmarkType = "barycenter";
            return true;}
        case LandmarkType::LANDMARK_NOTYPE:
        default :
            iLandmarkType="";
            return false;
    }
}

void Landmark::setLandmarkType(const char* type){
    if(!type){
        _landmarkType=LandmarkType::LANDMARK_NOTYPE;
        return;
    }
    std::string typeStr(type);
    std::transform(typeStr.begin(), typeStr.end(), typeStr.begin(), ::tolower);
    if(!typeStr.compare("point")){
        _landmarkType=LandmarkType::LANDMARK_POINT;
        return;}
    if(!typeStr.compare("sphere")){
        _landmarkType=LandmarkType::LANDMARK_SPHERE;
        return;}
    if(!typeStr.compare("barycenter")){
        _landmarkType=LandmarkType::LANDMARK_BARYCENTER;
        return;}
    _landmarkType=LandmarkType::LANDMARK_NOTYPE;
}

}
}

