#include "Landmark.h"
#include "xmlTools.h"
#include <sstream>
#include <string>
#include <algorithm>

namespace piper {
namespace hbm {

GenericControlPoint::GenericControlPoint() {}

void GenericControlPoint::parseXml(tinyxml2::XMLElement* element)
{
    doParseXml(element);

    if(element && element->Attribute("id")){
        controlPointId.clear();
        controlPointId.insert(atoi(element->Attribute("id")));
    }

    parsePoint3d(this->point3dCont, element->FirstChildElement("point3d"));
    parseIds(this->nodeIdCont, element->FirstChildElement("nodeId"));
}

void GenericControlPoint::serializeXml(tinyxml2::XMLElement* element) const
{
    doSerializeXml(element);

    if(controlPointId.size()){
        std::stringstream stringStream;
        stringStream << *(controlPointId.begin()); 
        element->SetAttribute("id",stringStream.str().c_str());
    }

    if(this->point3dCont.size()){
        tinyxml2::XMLElement* xmlPoint3d;
        xmlPoint3d = element->GetDocument()->NewElement("point3d");
        serializePoint3d(xmlPoint3d, this->point3dCont);
        element->InsertEndChild(xmlPoint3d);
    }

    if(this->nodeIdCont.size()){
        tinyxml2::XMLElement* xmlNodeIds;
        xmlNodeIds = element->GetDocument()->NewElement("nodeId");
        serializeIds(xmlNodeIds, this->nodeIdCont);
        element->InsertEndChild(xmlNodeIds);
    }
}

bool GenericControlPoint::id(Id& i_id){
    if(controlPointId.empty()){
        i_id=0;
        return false;
    }
    i_id=*controlPointId.begin();
    return true;
}

std::vector<Nodecoord> const& GenericControlPoint::getPoint3dCont() const
{
    return point3dCont;
}

Landmark::Landmark() {}

std::string const& Landmark::name() const
{
    return m_name;
}

void Landmark::doParseXml(tinyxml2::XMLElement* element)
{
    if(element && element->Attribute("type")){
        setLandmarkType(element->Attribute("type"));
    }
    
    m_name = element->FirstChildElement("name")->GetText();

}

void Landmark::doSerializeXml(tinyxml2::XMLElement* element) const
{
    std::string type;
    if(getLandmarkTypeString(type)){
        element->SetAttribute("type",type.c_str());
    }
    tinyxml2::XMLElement* xmlName = element->GetDocument()->NewElement("name");
    xmlName->SetText(name().c_str());
    element->InsertEndChild(xmlName);
}

Landmark::LandmarkType Landmark::getLandmarkType(){
    return _landmarkType;
}

bool Landmark::getLandmarkTypeString(std::string& iLandmarkType) const{
    switch(_landmarkType){
        case LANDMARK_POINT : {
            iLandmarkType = "point";
            return true;}
        case LANDMARK_SPHERE : {
            iLandmarkType = "sphere";
            return true;}
        case LANDMARK_BARYCENTER : {
            iLandmarkType = "barycenter";
            return true;}
        case LANDMARK_NOTYPE:
        default :
            iLandmarkType="";
            return false;
    }
}

void Landmark::setLandmarkType(const char* type){
    if(!type){
        _landmarkType=LANDMARK_NOTYPE;
        return;
    }
    std::string typeStr(type);
    std::transform(typeStr.begin(), typeStr.end(), typeStr.begin(), ::tolower);
    if(!typeStr.compare("point")){
        _landmarkType=LANDMARK_POINT;
        return;}
    if(!typeStr.compare("sphere")){
        _landmarkType=LANDMARK_SPHERE;
        return;}
    if(!typeStr.compare("barycenter")){
        _landmarkType=LANDMARK_BARYCENTER;
        return;}
    _landmarkType=LANDMARK_NOTYPE;
}

Landmark::LandmarkType Landmark::getLandmarkType(){
    return _landmarkType;
}

bool Landmark::getLandmarkTypeString(std::string& iLandmarkType) const{
    switch(_landmarkType){
        case LANDMARK_POINT : {
            iLandmarkType = "point";
            return true;}
        case LANDMARK_SPHERE : {
            iLandmarkType = "sphere";
            return true;}
        case LANDMARK_BARYCENTER : {
            iLandmarkType = "barycenter";
            return true;}
        case LANDMARK_NOTYPE:
        default :
            iLandmarkType="";
            return false;
    }
}

void Landmark::setLandmarkType(const char* type){
    if(!type){
        _landmarkType=LANDMARK_NOTYPE;
        return;
    }
    std::string typeStr(type);
    std::transform(typeStr.begin(), typeStr.end(), typeStr.begin(), ::tolower);
    if(!typeStr.compare("point")){
        _landmarkType=LANDMARK_POINT;
        return;}
    if(!typeStr.compare("sphere")){
        _landmarkType=LANDMARK_SPHERE;
        return;}
    if(!typeStr.compare("barycenter")){
        _landmarkType=LANDMARK_BARYCENTER;
        return;}
    _landmarkType=LANDMARK_NOTYPE;
}

Landmark::LandmarkType Landmark::getLandmarkType(){
    return _landmarkType;
}

bool Landmark::getLandmarkTypeString(std::string& iLandmarkType) const{
    switch(_landmarkType){
        case LANDMARK_POINT : {
            iLandmarkType = "point";
            return true;}
        case LANDMARK_SPHERE : {
            iLandmarkType = "sphere";
            return true;}
        case LANDMARK_BARYCENTER : {
            iLandmarkType = "barycenter";
            return true;}
        case LANDMARK_NOTYPE:
        default :
            iLandmarkType="";
            return false;
    }
}

void Landmark::setLandmarkType(const char* type){
    if(!type){
        _landmarkType=LANDMARK_NOTYPE;
        return;
    }
    std::string typeStr(type);
    std::transform(typeStr.begin(), typeStr.end(), typeStr.begin(), ::tolower);
    if(!typeStr.compare("point")){
        _landmarkType=LANDMARK_POINT;
        return;}
    if(!typeStr.compare("sphere")){
        _landmarkType=LANDMARK_SPHERE;
        return;}
    if(!typeStr.compare("barycenter")){
        _landmarkType=LANDMARK_BARYCENTER;
        return;}
    _landmarkType=LANDMARK_NOTYPE;
}


InteractionControlPoint::InteractionControlPoint() {}

void InteractionControlPoint::doParseXml(tinyxml2::XMLElement* element)
{
    if(element && element->Attribute("role")){
        setControlPointRole(element->Attribute("role"));
    }
    parseValue(this->weightCont, element->FirstChildElement("weight"));
}

void InteractionControlPoint::doSerializeXml(tinyxml2::XMLElement* element) const
{
    std::string role;
    if(getControlPointRoleString(role)){
        element->SetAttribute("role",role.c_str());
    }

    if(weightCont.size()){
        tinyxml2::XMLElement* xmlWeight;
        xmlWeight = element->GetDocument()->NewElement("weight");
        serializeValue(xmlWeight, this->weightCont);
        element->InsertEndChild(xmlWeight);
    }

}


InteractionControlPoint::ControlPointRole InteractionControlPoint::getControlPointRole() const{
    return ctrlPtRole;
}

bool InteractionControlPoint::getControlPointRoleString(std::string& iControlPointRole) const{
    switch(ctrlPtRole){
        case CONTROLPOINT_SOURCE : {
            iControlPointRole = "source";
            return true;}
        case CONTROLPOINT_TARGET : {
            iControlPointRole = "target";
            return true;}
        case CONTROLPOINT_ROLENOTSET:
        default :
            iControlPointRole="";
            return false;
    }
}

void InteractionControlPoint::setControlPointRole(const char* role){
    if(!role){
        ctrlPtRole=CONTROLPOINT_ROLENOTSET;
        return;
    }
    std::string roleString(role);
    std::transform(roleString.begin(), roleString.end(), roleString.begin(), ::tolower);
    if(!roleString.compare("source")){
        ctrlPtRole=CONTROLPOINT_SOURCE;
        return;}
    if(!roleString.compare("target")){
        ctrlPtRole=CONTROLPOINT_TARGET;
        return;}
    ctrlPtRole=CONTROLPOINT_ROLENOTSET;
}

}
}

