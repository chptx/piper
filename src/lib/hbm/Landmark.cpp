#include "Landmark.h"
#include "xmlTools.h"
#include <sstream>
#include <string>
#include <algorithm>
#include "FEModel.h"

namespace piper {
namespace hbm {

GenericControlPoint::GenericControlPoint() {}

void GenericControlPoint::parseXml(tinyxml2::XMLElement* element)
{
    doParseXml(element);

    if(element && element->Attribute("id")){
        reSetControlPtId(atoi(element->Attribute("id")));
    }

    parsePoint3d(this->point3dCont, element->FirstChildElement("point3d"));
    parseIds(this->groupNodeId, element->FirstChildElement("nodeId"));
}

void GenericControlPoint::serializeXml(tinyxml2::XMLElement* element) const
{
    doSerializeXml(element);

    if(controlPointId.size()){
        std::stringstream stringStream;
        stringStream << *(controlPointId.begin()); 
        element->SetAttribute("id",stringStream.str().c_str());
    }

    if(groupNodeId.size()){
        tinyxml2::XMLElement* xmlNodeIds;
        xmlNodeIds = element->GetDocument()->NewElement("nodeId");
        serializeIds(xmlNodeIds, groupNodeId);
        element->InsertEndChild(xmlNodeIds);
    }

    if(point3dCont.size()){
        tinyxml2::XMLElement* xmlPoint3d;
        xmlPoint3d = element->GetDocument()->NewElement("point3d");
        serializePoint3d(xmlPoint3d, point3dCont);
        element->InsertEndChild(xmlPoint3d);
    }

    if(this->groupNodeId.size()){
        tinyxml2::XMLElement* xmlNodeIds;
        xmlNodeIds = element->GetDocument()->NewElement("nodeId");
        serializeIds(xmlNodeIds, this->groupNodeId);
        element->InsertEndChild(xmlNodeIds);
    }
}

void GenericControlPoint::reSetControlPtId(Id id){
    controlPointId.clear();
    controlPointId.insert(id);
}

bool GenericControlPoint::hasId(){
   return !controlPointId.empty();
}

Id GenericControlPoint::id(){
    if(hasId())
        return *controlPointId.begin();
    else
        return 0;
}
std::vector<Coord> const& GenericControlPoint::getControlPt3dCont() const
{
    return point3dCont;
}

int GenericControlPoint::getNbControlPt() const
{
    return groupNodeId.size()>0?groupNodeId.size():point3dCont.size();
}

SId const& GenericControlPoint::getContrPtId() const{
    return controlPointId;
}

 SId const& GenericControlPoint::getGroupNodeId() const {
     return groupNodeId;
 }

void GenericControlPoint::move3DPointsToFEModel(piper::hbm::FEModel& femodel){
    //get femodel max node id (vendor format id)
    femodel.setMeshDef_NID();
    Id maxFEModelId=femodel.getMaxNodeId();
    femodel.setMeshDef_INDEX();
    Id maxPiperId = femodel.getMaxNodeId();
    std::vector<Node*> ctrlPtNodeVec;
    for(auto it=point3dCont.begin(); it!=point3dCont.end();++it){
        //Id idFormat=Node::getIdfromIdFormat( IdFormat("NodeCreateforControlPoint",++maxFEModelId));
		Node* nd = new Node("NodeCreateforControlPoint",++maxFEModelId);
		nd->setCoord( *it);
        ctrlPtNodeVec.push_back( nd);
        groupNodeId.insert(maxFEModelId); 
	}
    //add point3d to femodel
    femodel.set(ctrlPtNodeVec);
    point3dCont.clear(); //remove point3d from controlpoint

    //go back to fem NID mode
    femodel.setMeshDef_NID();
}

void GenericControlPoint::moveFEModelNodeSIdTo3DPoints(piper::hbm::FEModel& femodel){
    for(auto it=groupNodeId.begin(); it!=groupNodeId.end();++it){
        //should require sthg like that :
        // if(node.getIdFormat(*it).k.compare("NodeCreateforControlPoint")==0)
        point3dCont.push_back(femodel.getNode(*it).get());
        femodel.delNode(*it);
    }
    groupNodeId.clear();
}

void GenericControlPoint::duplicateCtrlPtFromFEModel(piper::hbm::FEModel& femodel){
    for(auto it=groupNodeId.begin(); it!=groupNodeId.end();++it){
        point3dCont.push_back(femodel.getNode(*it).get());
    }
    groupNodeId.clear();
    move3DPointsToFEModel(femodel);
}

void GenericControlPoint::clearCtrlPtFromFEModel(piper::hbm::FEModel& femodel){
    for(auto it=groupNodeId.begin(); it!=groupNodeId.end();++it){
        //should require sthg like that :
        // if(node.getIdFormat(*it).k.compare("NodeCreateforControlPoint")==0)
        femodel.delNode(*it);
    }
    groupNodeId.clear();
}

Landmark::Landmark() {}

Landmark::Landmark(std::string const& name)
    : m_name(name)
{}


Landmark::Landmark(std::string const& name, LandmarkType type, const SId& gnid)
	: m_name(name), _landmarkType(type)
{
groupNodeId=gnid;
}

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


InteractionControlPoint::InteractionControlPoint() {}

InteractionControlPoint::InteractionControlPoint(SId const& ctrlPtSId){
    groupNodeId=ctrlPtSId;
}

void InteractionControlPoint::doParseXml(tinyxml2::XMLElement* element)
{
    if(element && element->Attribute("role")){
        setControlPointRole(element->Attribute("role"));
    }
    parseValue(weightCont, element->FirstChildElement("weight"));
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
        serializeValue(xmlWeight, weightCont);
        element->InsertEndChild(xmlWeight);
    }

}


InteractionControlPoint::ControlPointRole InteractionControlPoint::getControlPointRole() const{
    return ctrlPtRole;
}

std::string InteractionControlPoint::getControlPointRoleStr() const{
    std::string role;
    getControlPointRoleString(role);
    return role;
}

bool InteractionControlPoint::getControlPointRoleString(std::string& iControlPointRole) const{
    switch(ctrlPtRole){
    case ControlPointRole::CONTROLPOINT_SOURCE : {
            iControlPointRole = "source";
            return true;}
        case ControlPointRole::CONTROLPOINT_TARGET : {
            iControlPointRole = "target";
            return true;}
        case ControlPointRole::CONTROLPOINT_ROLENOTSET:
        default :
            iControlPointRole="";
            return false;
    }
}


void InteractionControlPoint::setControlPointRole(ControlPointRole iControlPointRole){
    ctrlPtRole=iControlPointRole;
}

void InteractionControlPoint::setControlPointRole(const char* role){
    if(!role){
        ctrlPtRole=ControlPointRole::CONTROLPOINT_ROLENOTSET;
        return;
    }
    std::string roleString(role);
    std::transform(roleString.begin(), roleString.end(), roleString.begin(), ::tolower);
    if(!roleString.compare("source")){
        ctrlPtRole=ControlPointRole::CONTROLPOINT_SOURCE;
        return;}
    if(!roleString.compare("target")){
        ctrlPtRole=ControlPointRole::CONTROLPOINT_TARGET;
        return;}
    ctrlPtRole=ControlPointRole::CONTROLPOINT_ROLENOTSET;
}

std::vector<double> const& InteractionControlPoint::getWeight() const{
    return weightCont;
}

std::vector<Coord> & InteractionControlPoint::getControlPt3dCont(){
       return point3dCont;
}
std::vector<double> & InteractionControlPoint::getWeight() {
    return weightCont;
}

}
}

