#include "ControlPoint.h"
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
        setId(atoi(element->Attribute("id")));
    }
    else setId(0);

    parsePoint3d(this->point3dCont, element->FirstChildElement("point3d"));
    parseIds(this->node, element->FirstChildElement("nodeId"));
}

void GenericControlPoint::serializeXml(tinyxml2::XMLElement* element) const
{
    doSerializeXml(element);

        std::stringstream stringStream;
        stringStream << _id; 
        element->SetAttribute("id",stringStream.str().c_str());


    if(node.size()){
        tinyxml2::XMLElement* xmlNodeIds;
        xmlNodeIds = element->GetDocument()->NewElement("nodeId");
        serializeIds(xmlNodeIds, node);
        element->InsertEndChild(xmlNodeIds);
    }

    if(point3dCont.size()){
        tinyxml2::XMLElement* xmlPoint3d;
        xmlPoint3d = element->GetDocument()->NewElement("point3d");
        serializePoint3d(xmlPoint3d, point3dCont);
        element->InsertEndChild(xmlPoint3d);
    }

    //if(this->node.size()){
    //    tinyxml2::XMLElement* xmlNodeIds;
    //    xmlNodeIds = element->GetDocument()->NewElement("nodeId");
    //    serializeIds(xmlNodeIds, this->node);
    //    element->InsertEndChild(xmlNodeIds);
    //}
}

void GenericControlPoint::setId(Id id){
    _id=id;
}

Id GenericControlPoint::id(){
    return _id;
}
std::vector<Coord> const& GenericControlPoint::getControlPt3dCont() const
{
    return point3dCont;
}

int GenericControlPoint::getNbControlPt() const
{
    return node.size()>0?node.size():point3dCont.size();
}


 SId const& GenericControlPoint::getNodes() const {
     return node;
 }

void GenericControlPoint::move3DPointsToFEModel(piper::hbm::FEModel& femodel){
    //get femodel max node id (vendor format id)
    //femodel.setMeshDef_NID();
    //Id maxFEModelId=femodel.getMaxNodeId();
    //femodel.setMeshDef_INDEX();
    Id maxPiperId = femodel.getMaxNodeId();
    std::vector<Node*> ctrlPtNodeVec;
	int count = 0;
	for (auto it = point3dCont.begin(); it != point3dCont.end(); ++it){
		Node* nd = new Node();
		nd->setCoord(*it);
		femodel.registerComponent(nd, "NodeCreateforControlPoint", count, "none");
        node.insert(nd->getId());
		count++;
		//Node* nd = new Node("NodeCreateforControlPoint",++maxFEModelId);
		//nd->setCoord( *it);
  //      ctrlPtNodeVec.push_back( nd);
  //      node.insert(maxFEModelId);
    }
    //add point3d to femodel
    //femodel.set(ctrlPtNodeVec);
    point3dCont.clear(); //remove point3d from controlpoint

    //go back to fem NID mode
    //femodel.setMeshDef_NID();
}

void GenericControlPoint::moveFEModelNodeSIdTo3DPoints(piper::hbm::FEModel& femodel){
    for(auto it=node.begin(); it!=node.end();++it){
        //should require sthg like that :
        // if(node.getIdFormat(*it).k.compare("NodeCreateforControlPoint")==0)
        point3dCont.push_back(femodel.getNode(*it).get());
        femodel.delNode(*it);
    }
    node.clear();
}

void GenericControlPoint::duplicateCtrlPtFromFEModel(piper::hbm::FEModel& femodel){
    for(auto it=node.begin(); it!=node.end();++it){
        point3dCont.push_back(femodel.getNode(*it).get());
    }
    node.clear();
    move3DPointsToFEModel(femodel);
}

void GenericControlPoint::clearCtrlPtFromFEModel(piper::hbm::FEModel& femodel){
    for(auto it=node.begin(); it!=node.end();++it){
        //should require sthg like that :
        // if(node.getIdFormat(*it).k.compare("NodeCreateforControlPoint")==0)
        femodel.delNode(*it);
    }
    node.clear();
}

InteractionControlPoint::InteractionControlPoint() {}

InteractionControlPoint::InteractionControlPoint(SId const& ctrlPtSId){
    node=ctrlPtSId;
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

