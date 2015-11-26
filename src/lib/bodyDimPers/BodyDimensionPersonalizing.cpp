#include "BodyDimensionPersonalizing.h"
#include <iostream>
#include <exception>

#ifdef WIN32
#ifndef __func__
#define __func__ __FUNCTION__
#endif
#endif

BodyGraphNode::BodyGraphNode(std::shared_ptr<std::vector<VectorXd > > ctrlPtCoordsVecPtr) :_name("root"),_ctrlPtCoordsVecPtr(ctrlPtCoordsVecPtr),_parent(NULL),_origin(VectorXd::Zero(4)),_isOrphan(true),_isOriginAnId(false)
{
	_origin.bottomRows(1)<<1.0;
    init(MatrixXd::Identity(3,3),MatrixXd::Identity(4,4));
	computeLocalGlobalMatrices();
}

BodyGraphNode::BodyGraphNode(std::string name, std::shared_ptr<std::vector<VectorXd > > ctrlPtCoordsVecPtr, BodyGraphNode* parent, unsigned int originId, bool isOrphan) : _name(name),_ctrlPtCoordsVecPtr(ctrlPtCoordsVecPtr),_parent(parent),_originCoordId(originId),_isOrphan(isOrphan),_isOriginAnId(true)
{
     init(MatrixXd::Identity(3,3),MatrixXd::Identity(4,4));
	computeLocalGlobalMatrices();
}

BodyGraphNode::BodyGraphNode(std::string name, std::shared_ptr<std::vector<VectorXd > > ctrlPtCoordsVecPtr, BodyGraphNode* parent, const Ref<const VectorXd > origin, bool isOrphan) :_name(name),_ctrlPtCoordsVecPtr(ctrlPtCoordsVecPtr),_parent(parent),_origin(origin),_isOrphan(isOrphan),_isOriginAnId(false)
{
    init(MatrixXd::Identity(3,3),MatrixXd::Identity(4,4));
	computeLocalGlobalMatrices();
}

BodyGraphNode::BodyGraphNode(std::string name, std::shared_ptr<std::vector<VectorXd > > ctrlPtCoordsVecPtr, BodyGraphNode* parent, unsigned int originId, bool isOrphan, const Ref<const MatrixXd > frame, const Ref<const MatrixXd > transform) : _name(name),_ctrlPtCoordsVecPtr(ctrlPtCoordsVecPtr),_parent(parent),_originCoordId(originId),_isOrphan(isOrphan),_isOriginAnId(true){
    init(frame, transform);
	computeLocalGlobalMatrices();
}

BodyGraphNode::BodyGraphNode(std::string name, std::shared_ptr<std::vector<VectorXd > > ctrlPtCoordsVecPtr, BodyGraphNode* parent, const Ref<const VectorXd > origin, bool isOrphan, const Ref<const MatrixXd > frame, const Ref<const MatrixXd > transform) : _name(name),_ctrlPtCoordsVecPtr(ctrlPtCoordsVecPtr),_parent(parent),_origin(origin),_isOrphan(isOrphan),_isOriginAnId(false){
    init(frame, transform);
	computeLocalGlobalMatrices();
}


void BodyGraphNode::init(const Ref<const MatrixXd > frame, const Ref<const MatrixXd > transform){
    setFrame(frame);
    setTransform(transform);
   /* if(_parent!=nullptr){
        if(this->isOrphan())
            _parent->addOrphanChild(std::shared_ptr<BodyGraphNode>(this)); 
        else
            _parent->addChild(std::shared_ptr<BodyGraphNode>(this));
    }*/
}

void BodyGraphNode::setFrame(const Ref<const MatrixXd > frame){
    if(frame.rows()==3 && frame.cols()==3)
        _frame=frame;
    else
        _frame = MatrixXd::Identity(3,3);
}

void BodyGraphNode::setTransform(const Ref<const MatrixXd > transform){
    if(transform.rows() == 4 && transform.cols()== 4)
        _transform = transform;
    else
        _transform = MatrixXd::Identity(4,4);
}

void BodyGraphNode::addPoint(unsigned int id){
    _localPoints.insert(std::make_pair(id, getLocalToAbsoluteMatrix().inverse() * _ctrlPtCoordsVecPtr->at(id)));
}
    
void BodyGraphNode::update(const Ref<const MatrixXd > parentTransform){
    if(isOrphan()){
        //update local frame in case origin was based on any previously updated node (otherwise if absolute origin, it is not affected by parentTransform)
        computeLocalGlobalMatrices(); 
    }
    else{
        //local frame update
        _localToParentMat = parentTransform * _localToParentMat;
        _parentToLocalMat = _localToParentMat.inverse();
    }
    //points update
    for(auto it=_localPoints.begin() ; it!=_localPoints.end(); ++it){
        (*it).second = _transform * (*it).second ;
        _ctrlPtCoordsVecPtr->at((*it).first)= getLocalToAbsoluteMatrix() * (*it).second;
    }
    //children update
    for(auto it = _children.begin(); it!=_children.end() ; ++it){
        (*it)->update(_transform);
    }
    //orphan children update
    for(auto it = _orphanChildren.begin() ; it!=_orphanChildren.end(); ++it){
        (*it)->update(MatrixXd::Identity(4,4));
    }
}

void BodyGraphNode::addChild(std::shared_ptr<BodyGraphNode > child){
    _children.push_back(child);
}

void BodyGraphNode::addOrphanChild(std::shared_ptr<BodyGraphNode > child){
    _orphanChildren.push_back(child);
}

bool BodyGraphNode::isOrphan(){
    return _isOrphan;
}

bool BodyGraphNode::isOriginAnId(){
    return _isOriginAnId;
}

void BodyGraphNode::setOrigin( unsigned int originId){
    _originCoordId = originId;
    _isOriginAnId = true;
}

void BodyGraphNode::setOrigin( const Ref<const VectorXd > origin){
  if(origin.rows()==4)
        _origin = origin;
    else if(origin.rows()==3)
    {
        _origin = VectorXd::Zero(4);
        _origin << origin,1;
    }
    else{
        _origin = VectorXd::Zero(4);
        _origin(3)=1;
    }

    _isOriginAnId = false;
}


Ref<const MatrixXd> BodyGraphNode::getLocalToAbsoluteMatrix(){
    if(isOrphan()){
        return _localToParentMat;
    }
    else
    {
        if(_parent!=nullptr)
            return _parent->getLocalToAbsoluteMatrix() * _localToParentMat;
        else
            return _localToParentMat;
    }
}
void BodyGraphNode::recomputeMatricesNPointsLocalCoord(){
    MatrixXd oldLocalToParentMat = _localToParentMat;
    computeLocalGlobalMatrices();

    for(auto it=_localPoints.begin(); it!=_localPoints.end();++it)
    {
        (*it).second=_parentToLocalMat*oldLocalToParentMat*(*it).second;
    }

    computeChildrenLocalGlobalMatrices();
}

void BodyGraphNode::computeChildrenLocalGlobalMatrices(){
    computeLocalGlobalMatrices();
        for(auto it=_children.begin(); it!=_children.end();++it){
        (*it)->computeChildrenLocalGlobalMatrices();
    }
}



void BodyGraphNode::computeLocalGlobalMatrices(){
    MatrixXd tempAbsoluteMatrix = MatrixXd::Identity(4,4);
    tempAbsoluteMatrix.rightCols(1)<<(isOriginAnId()?_ctrlPtCoordsVecPtr->at(_originCoordId):_origin);
    tempAbsoluteMatrix.topLeftCorner(3,3)<<_frame;
    if(isOrphan() || _parent==nullptr){
        _localToParentMat = tempAbsoluteMatrix;}
    else{
        _localToParentMat = _parent->getLocalToAbsoluteMatrix().inverse() * tempAbsoluteMatrix;}
    _parentToLocalMat = _localToParentMat.inverse();
}

BodyGraph::BodyGraph(){
    _ctrlPtSrcCoordsVecPtr=std::make_shared<std::vector<VectorXd > >();
    _ctrlPtTargetCoordsVecPtr=std::make_shared<std::vector<VectorXd > >();
    _root=std::make_shared<BodyGraphNode>(_ctrlPtTargetCoordsVecPtr);
}


/*void BodyGraph::addNode(){
    BodyGraphNode n_spine((*SPINE.first).first, ctrlPt, &_root, boDiPers.m_landmarkNameIds.at("SITTING_SURFACE_ORIGIN"), false);
    for(auto it=(*SPINE.first).second.begin; it!=(*SPINE.first).second.end; ++it) {n_spine.addPoint((*it));}
}
*/
BodyGraphNode& BodyGraph::addNode(BodyGraphNode & parent, std::string entityDimName, std::string originLandmarkName, bool orphan){
    if(m_landmarkNameIds.find(originLandmarkName)==m_landmarkNameIds.end())
		std::cerr<<"[BodyDimensionPersonalizing] BodyGraph::addNode : originLandmarkName not found : "<<originLandmarkName<<std::endl;
    //retourner un message d'erreur non bloquant
    return addNode(parent, entityDimName, m_landmarkNameIds.at(originLandmarkName), orphan);
}

BodyGraphNode& BodyGraph::addNode(BodyGraphNode & parent, std::string entityDimName, unsigned int originLandmarkId, bool orphan){
	if(_ctrlPtSrcCoordsVecPtr->size()<originLandmarkId)
		std::cerr<<"[BodyDimensionPersonalizing] BodyGraph::addNode : originLandmarkId not found : "<<originLandmarkId<<std::endl;
    //retourner un message d'erreur non bloquant
    if(m_entitiesCtrlPtIds.find(entityDimName)==m_entitiesCtrlPtIds.end())
		std::cerr<<"[BodyDimensionPersonalizing] BodyGraph::addNode : entityDimName not found : "<<entityDimName<<std::endl;
    //retourner un message d'erreur non bloquant
	std::shared_ptr<BodyGraphNode> node=std::make_shared<BodyGraphNode>(entityDimName, _ctrlPtTargetCoordsVecPtr, &parent, originLandmarkId, orphan);
    if(orphan)
		parent.addOrphanChild(node);
	else
		parent.addChild(node);
    m_graphNodes.insert(std::make_pair(entityDimName,node));

	for(auto it=m_entitiesCtrlPtIds.at(entityDimName).begin(); it!=m_entitiesCtrlPtIds.at(entityDimName).end(); ++it) {node->addPoint((*it));}
    return *node;
}

std::shared_ptr<BodyGraphNode > BodyGraph::getNode(std::string entityDimName){
    if(m_graphNodes.find(entityDimName)!=m_graphNodes.end())
        return m_graphNodes.at(entityDimName);
    else
        return nullptr;
}