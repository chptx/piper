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

    if (element->FirstChildElement("ctrlPtNodeGroupNamesMap") != nullptr && element->FirstChildElement("ctrlPtNodeGroupNamesMap")->GetText() != nullptr){
        std::vector<std::string > ctrlPtNodeGroupNamesVec;
        parseNames(ctrlPtNodeGroupNamesVec, element->FirstChildElement("ctrlPtNodeGroupNamesMap")->FirstChildElement("ctrlPtNodeGroupNames"));

        VId ctrlPtNodeGroupSId;
        parseIds(ctrlPtNodeGroupSId, element->FirstChildElement("ctrlPtNodeGroupNamesMap")->FirstChildElement("ctrlPtNodeGroupIds"));

        insertNodeGroup(ctrlPtNodeGroupNamesVec, ctrlPtNodeGroupSId);
    }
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

    if (this->ctrlPtNodeGroupNames.size()){
        tinyxml2::XMLElement* xmlctrlPtNodeGroupNamesMap;
        xmlctrlPtNodeGroupNamesMap = element->GetDocument()->NewElement("ctrlPtNodeGroupNamesMap");

        tinyxml2::XMLElement* xmlctrlPtNodeGroupNames;
        xmlctrlPtNodeGroupNames = element->GetDocument()->NewElement("ctrlPtNodeGroupNames");
        std::vector<std::string > ctrlPtNodeGroupNamesVec;
        for (auto it = this->ctrlPtNodeGroupNames.begin(); it != this->ctrlPtNodeGroupNames.end(); ++it){ ctrlPtNodeGroupNamesVec.push_back((*it).first); }
        serializeStr(xmlctrlPtNodeGroupNames, ctrlPtNodeGroupNamesVec);

        tinyxml2::XMLElement* xmlctrlPtNodeGroupIds;
        xmlctrlPtNodeGroupIds = element->GetDocument()->NewElement("ctrlPtNodeGroupIds");
        VId ctrlPtNodeGroupSId;
        for (auto it = this->ctrlPtNodeGroupNames.begin(); it != this->ctrlPtNodeGroupNames.end(); ++it){ ctrlPtNodeGroupSId.push_back((*it).second); }
        serializeIds(xmlctrlPtNodeGroupIds, ctrlPtNodeGroupSId);

        xmlctrlPtNodeGroupNamesMap->InsertEndChild(xmlctrlPtNodeGroupNames);
        xmlctrlPtNodeGroupNamesMap->InsertEndChild(xmlctrlPtNodeGroupIds);

        element->InsertEndChild(xmlctrlPtNodeGroupNamesMap);
    }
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

 std::map<std::string,Id> const& GenericControlPoint::getCtrlPtNodeGroupNames() const{
     return ctrlPtNodeGroupNames;
 }

 void GenericControlPoint::insertNodes(const SId& ctrlPtNodeSId){
     node.insert(ctrlPtNodeSId.begin(), ctrlPtNodeSId.end());
 }

 void GenericControlPoint::insertNodeGroups(const SId& ctrlPtNodeGoups, piper::hbm::FEModel& femodel){
     
     for (auto it = ctrlPtNodeGoups.begin(); it != ctrlPtNodeGoups.end(); ++it){
         if(insertNodeGroup(femodel.get<GroupNode>((*it))->getName(), femodel.get<GroupNode>((*it))->getId()))
            insertNodes(femodel.get<GroupNode>((*it))->get());
     }
 }

 void GenericControlPoint::insertNodeGroup(std::vector<std::string > const& ctrlPtNodeNames, VId const& ctrlPtNodeSId){
//only used by internal mechanism parsing xml piper format; nodes should already be there, no need to add
     if (ctrlPtNodeNames.size() != ctrlPtNodeSId.size())
         throw std::runtime_error("ControlPoint groupnode insertion : ctrlPtNodeNames + ctrlPtNodeSId  vectors must have same size");
     for (int i = 0; i < ctrlPtNodeNames.size(); i++){
         ctrlPtNodeGroupNames.insert(std::make_pair(ctrlPtNodeNames[i], ctrlPtNodeSId[i]));
     }
 }

 bool GenericControlPoint::insertNodeGroup(std::string const& ctrlPtNodeName, Id const& ctrlPtNodeId){
     auto ret = ctrlPtNodeGroupNames.insert(std::make_pair(ctrlPtNodeName, ctrlPtNodeId));
     if (!ret.second)
         std::cerr << "[WARNING] [ControlPointCreation] Duplicated ControlPoint ignored: " << ctrlPtNodeName << std::endl;
     return ret.second;
 }

void GenericControlPoint::move3DPointsToFEModel(piper::hbm::FEModel& femodel){
    //TODOThomas : this method should modify nodegroups to point to the new nodes (make it coherent with duplicateCtrlPtFromFEModel)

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
    ctrlPtNodeGroupNames.clear(); //TODOThomas : this method should modify nodegroups  so that they dont point to deleted ctrlpoints but keep track that they point to 3dpointcont 
}

void GenericControlPoint::duplicateCtrlPtFromFEModel(piper::hbm::FEModel& femodel){
    for(auto it=node.begin(); it!=node.end();++it){
        point3dCont.push_back(femodel.getNode(*it).get());
    }
    node.clear();
    ctrlPtNodeGroupNames.clear(); //TODOThomas : this method should modify nodegroups to point to the new duplicated nodes (make sure the method move3DpointsToFeModel does not clear groupnodenames as well)
    move3DPointsToFEModel(femodel);
}

void GenericControlPoint::clearCtrlPtFromFEModel(piper::hbm::FEModel& femodel){
    for(auto it=node.begin(); it!=node.end();++it){
        //should require sthg like that :
        // if(node.getIdFormat(*it).k.compare("NodeCreateforControlPoint")==0)
        femodel.delNode(*it);
    }
    node.clear();
    ctrlPtNodeGroupNames.clear(); //TODOThomas : this method should modify nodegroups so that they dont point to deleted ctrlpoints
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

