#include "ControlPoint.h"
#include "xmlTools.h"
#include <sstream>
#include <string>
#include <algorithm>
#include "FEModel.h"

namespace piper {
namespace hbm {

GenericControlPoint::GenericControlPoint() {}

GenericControlPoint::GenericControlPoint(std::string const& name) : m_name(name) {}

void GenericControlPoint::parseXml(tinyxml2::XMLElement* element)
{
    doParseXml(element);

    parseVecCoord(this->point3dCont, element->FirstChildElement("point3d"));
    parseValueCont(this->groupNodeId, element->FirstChildElement("nodeId"));
    m_name = element->FirstChildElement("name")->GetText();
}

void GenericControlPoint::serializeXml(tinyxml2::XMLElement* element) const
{
    doSerializeXml(element);
    tinyxml2::XMLElement* xmlName;
    xmlName = element->GetDocument()->NewElement("name");
    xmlName->SetText(m_name.c_str());
    element->InsertEndChild(xmlName);
    if(groupNodeId.size()){
        tinyxml2::XMLElement* xmlNodeIds;
        xmlNodeIds = element->GetDocument()->NewElement("nodeId");
        serializeValueCont(xmlNodeIds, groupNodeId);
        element->InsertEndChild(xmlNodeIds);
    }

    if(point3dCont.size()){
        tinyxml2::XMLElement* xmlPoint3d;
        xmlPoint3d = element->GetDocument()->NewElement("point3d");
        serializeVecCoord(xmlPoint3d, point3dCont);
        element->InsertEndChild(xmlPoint3d);
    }

    //if(this->groupNodeId.size()){
    //    tinyxml2::XMLElement* xmlNodeIds;
    //    xmlNodeIds = element->GetDocument()->NewElement("nodeId");
    //    serializeValueCont(xmlNodeIds, this->groupNodeId);
    //    element->InsertEndChild(xmlNodeIds);
    //}
}

std::string const& GenericControlPoint::name() const {
    return m_name;
}

void GenericControlPoint::setName(std::string const& name)  { 
    m_name = name;
}

std::vector<Coord> const& GenericControlPoint::getControlPt3dCont() const
{
    return point3dCont;
}

size_t GenericControlPoint::getNbControlPt() const
{
    return groupNodeId.size() > 0 ? groupNodeId.size() : point3dCont.size();
}

 VId const& GenericControlPoint::getGroupNodeId() const {
     return groupNodeId;
 }

 void GenericControlPoint::addNodeId(Id& id) {
     groupNodeId.push_back(id);
 }


void GenericControlPoint::move3DPointsToFEModel(piper::hbm::FEModel& femodel){
    //get femodel max node id (vendor format id)
    //femodel.setMeshDef_NID();
    //Id maxFEModelId=femodel.getMaxNodeId();
    //femodel.setMeshDef_INDEX();
    Id maxPiperId = femodel.getMaxNodeId();
    std::vector<NodePtr> ctrlPtNodeVec;
	int count = 0;
	for (auto it = point3dCont.begin(); it != point3dCont.end(); ++it){
		NodePtr nd = std::make_shared<Node>();
		nd->setCoord(*it);
		femodel.set(nd, "NodeCreateforControlPoint", IdKey(count));
        groupNodeId.push_back(nd->getId());
		count++;
		//Node* nd = new Node("NodeCreateforControlPoint",++maxFEModelId);
		//nd->setCoord( *it);
  //      ctrlPtNodeVec.push_back( nd);
  //      groupNodeId.insert(maxFEModelId);
    }
    //add point3d to femodel
    //femodel.set(ctrlPtNodeVec);
    point3dCont.clear(); //remove point3d from controlpoint

    //go back to fem NID mode
    //femodel.setMeshDef_NID();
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

void GenericControlPoint::getCoordControlPoint(hbm::FEModel const& femModel, std::vector<Coord>& vcoord) const {
    vcoord.clear();
    for (auto const& curid : groupNodeId)
        vcoord.push_back(femModel.getNode(curid).get());
    for (auto const& curcoord : point3dCont)
        vcoord.push_back(curcoord);

}


InteractionControlPoint::InteractionControlPoint() {}

InteractionControlPoint::InteractionControlPoint(std::string const& name) : GenericControlPoint(name) {}

InteractionControlPoint::InteractionControlPoint(tinyxml2::XMLElement* element) {
    parseXml(element);
}

InteractionControlPoint::InteractionControlPoint(std::string const& name, VId const& ctrlPtSId) : GenericControlPoint(name) {
    groupNodeId=ctrlPtSId;
}

void InteractionControlPoint::doParseXml(tinyxml2::XMLElement* element)
{
    if(element && element->Attribute("role")){
        setControlPointRole(element->Attribute("role"));
    }
    parseValueCont(weightCont, element->FirstChildElement("weight"));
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
        serializeValueCont(xmlWeight, weightCont);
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

std::vector<Coord> const& InteractionControlPoint::getControlPt3dCont() const{
    return point3dCont;
}

}
}

