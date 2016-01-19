/******************************************************************************
*       SOFA, Simulation Open-Framework Architecture, version 1.0 RC 1        *
*                (c) 2006-2011 MGH, INRIA, USTL, UJF, CNRS                    *
*                                                                             *
* This library is free software; you can redistribute it and/or modify it     *
* under the terms of the GNU Lesser General Public License as published by    *
* the Free Software Foundation; either version 2.1 of the License, or (at     *
* your option) any later version.                                             *
*                                                                             *
* This library is distributed in the hope that it will be useful, but WITHOUT *
* ANY WARRANTY; without even the implied warranty of MERCHANTABILITY or       *
* FITNESS FOR A PARTICULAR PURPOSE. See the GNU Lesser General Public License *
* for more details.                                                           *
*                                                                             *
* You should have received a copy of the GNU Lesser General Public License    *
* along with this library; if not, write to the Free Software Foundation,     *
* Inc., 51 Franklin Street, Fifth Floor, Boston, MA  02110-1301 USA.          *
*******************************************************************************
*                               SOFA :: Modules                               *
*                                                                             *
* Authors: The SOFA Team and external contributors (see Authors.txt)          *
*                                                                             *
* Contact information: contact@sofa-framework.org                             *
******************************************************************************/

#include "PiperMeshLoader.h"

#include <sofa/core/ObjectFactory.h>
#include <sofa/core/topology/Topology.h>
#include <application/common/Context.h>
#include <hbm/HumanBodyModel.h>
#include <hbm/FEModel.h>
#include <hbm/EnvironmentModels.h>


namespace sofa
{

namespace component
{

namespace loader
{

using namespace sofa::defaulttype;
using namespace piper::hbm;

SOFA_DECL_CLASS(PiperMeshLoader)

int PiperMeshLoaderClass = core::RegisterObject("Load geometry from the Piper model")
        .add<PiperMeshLoader>()
        ;

PiperMeshLoader::PiperMeshLoader()
    : d_loadModel(initData(&d_loadModel, false, "loadModel", "flag to load the full model"))
    , d_envelopOnly(initData(&d_envelopOnly, false, "envelopOnly", "flag to load only the 2d envelop of the entity"))
    , d_loadAllNodes(initData(&d_loadAllNodes, false, "loadAllNodes", "flag to load all nodes from the model"))
    , d_entityName(initData(&d_entityName, "entityName", "Name of the entity"))
    , d_environmentName(initData(&d_environmentName, "environmentName", "Name of the environment"))
    , d_controlPointId(initData(&d_controlPointId, "controlPointId", "Id of the controlPointSet"))
    , d_landmarkName(initData(&d_landmarkName, "landmarkName", "Name of the landmark"))
    , d_positionsId(initData(&d_positionsId, "positionId", "ids of the positions"))
    , m_piperIdToIndex2(initData(&m_piperIdToIndex2, "piperIdToIndex", "map of piper id / sofa ids"))
    , piperMeshLoaderPath( initData(&piperMeshLoaderPath,"piperMeshLoaderPath","path to piperMeshLoader.") )
    , localNormal(initData(&localNormal, false, "localNormal", "when piperMeshLoaderPath and topologyData is set (+createSubElements), this recomputes local normal instead of updating the one from pipermeshloaderpath") )
    , m_lastNodeIndex(0)
    ,_topologyFromData(false)
    , _extPiperMeshLoaderPtr(nullptr)
    
{ }

bool PiperMeshLoader::canLoad()
{
    //in case this loader is linked to an external loader
    if(piperMeshLoaderPath.isSet() && !piperMeshLoaderPath.getValue().empty()){
        this->getContext()->getRootContext()->get(_extPiperMeshLoaderPtr,piperMeshLoaderPath.getValue());
        if(_extPiperMeshLoaderPtr==nullptr)
            this->getContext()->get(_extPiperMeshLoaderPtr,piperMeshLoaderPath.getValue());
        if(_extPiperMeshLoaderPtr == nullptr)
            serr << "canLoad() : cannot find pipermeshloaderpath"<<sendl;
    }

     if (edges.isSet() || triangles.isSet() || quads.isSet() || polygons.isSet() || tetrahedra.isSet() || hexahedra.isSet() || pentahedra.isSet()
    || pyramids.isSet() || normals.isSet() || edgesGroups.isSet() || trianglesGroups.isSet() || quadsGroups.isSet() || polygonsGroups.isSet()
    || tetrahedraGroups.isSet() || hexahedraGroups.isSet() || pentahedraGroups.isSet() || pyramidsGroups.isSet()) {   //position
        _topologyFromData=true;
    }

    if (d_entityName.isSet()) {
        auto const& entities = piper::Context::instance().project().model().metadata().entities();
        return entities.find(d_entityName.getValue()) != entities.end();
    }
    else if (d_environmentName.isSet()) {
        return piper::Context::instance().project().environment().isExistingName(d_environmentName.getValue());
    }
    else if (d_controlPointId.isSet()){
        auto ctrlPtIdCont = piper::Context::instance().project().model().metadata().interactionControlPoints();
        return ctrlPtIdCont.find(d_controlPointId.getValue())!=ctrlPtIdCont.end();
    }
    else if (d_landmarkName.isSet())
        return piper::Context::instance().project().model().metadata().hasLandmark(d_landmarkName.getValue());
    else if (d_loadModel.getValue()||d_loadAllNodes.getValue())
        return true;
    else if (piperMeshLoaderPath.isSet() && _extPiperMeshLoaderPtr !=nullptr)
        return true;
    else
        serr << "canLoad(): nothing to load" << sendl;
    return false;
}


void PiperMeshLoader::addNode(Node const& node)
{
    if (m_piperIdToIndex->count(node.getId()) == 0) {
        m_editPosition->push_back(Vector3(node.getCoordX(), node.getCoordY(), node.getCoordZ()));
        m_editPositionsId->push_back(node.getId());
        m_piperIdToIndex->insert(std::make_pair(node.getId(), m_lastNodeIndex));
        ++m_lastNodeIndex;
    }
}

void PiperMeshLoader::addElement1D(Element1D const& elem, bool doAddNodes)
{
    FEModel const& fem = piper::Context::instance().project().model().fem();
    ElemDef const& elemDef = elem.get();

    if (doAddNodes) {
        // add element nodes
        if (m_editPosition!=nullptr && m_editPositionsId!=nullptr){
            for (auto it = elemDef.begin(); it!=elemDef.end(); ++it)
                addNode(fem.getNode(*it));
        }
    }

    // add element
    switch(elem.getType()) {
    case ElementType::ELT_BAR:{
        addEdge(m_editBar, Edge((*m_piperIdToIndex).at(elemDef[0]),(*m_piperIdToIndex).at(elemDef[1])));
        break;
    }
    default:
        serr << "ElementType not handled: " << (int)elem.getType() << sendl;
        break;
    }
}

void PiperMeshLoader::addElement2D(Element2D const& elem, piper::hbm::FEModel const& fem, bool doAddNodes)
{
    ElemDef const& elemDef = elem.get();

    if (doAddNodes) {
        // add element nodes
        if (m_editPosition!=nullptr && m_editPositionsId!=nullptr){
            for (auto it = elemDef.begin(); it!=elemDef.end(); ++it)
                addNode(fem.getNode(*it));
        }
    }

    // add element
    switch(elem.getType()) {
    case ElementType::ELT_TRI:
    case ElementType::ELT_TRI_THICK:
        addTriangle(m_editTriangles, Triangle((*m_piperIdToIndex).at(elemDef[0]), (*m_piperIdToIndex).at(elemDef[1]), (*m_piperIdToIndex).at(elemDef[2])));
        break;
    case ElementType::ELT_QUAD:
    case ElementType::ELT_QUAD_THICK:
        addQuad(m_editQuads, Quad((*m_piperIdToIndex).at(elemDef[0]), (*m_piperIdToIndex).at(elemDef[1]), (*m_piperIdToIndex).at(elemDef[2]), (*m_piperIdToIndex).at(elemDef[3])));
        break;
     default:
        serr << "ElementType not handled: " << (int)elem.getType() << sendl;
        break;
    }
}

void PiperMeshLoader::addElement3D(Element3D const& elem, bool doAddNodes)
{
    FEModel const& fem = piper::Context::instance().project().model().fem();
    ElemDef const& elemDef = elem.get();

    if (doAddNodes) {
        // add element nodes
        if (m_editPosition!=nullptr && m_editPositionsId!=nullptr){
            for (auto it = elemDef.begin(); it!=elemDef.end(); ++it)
                addNode(fem.getNode(*it));
        }
    }

    // add element
    switch(elem.getType()) {
    case ElementType::ELT_TETRA:{
        addTetrahedron(m_editTetra, Tetrahedron((*m_piperIdToIndex).at(elemDef[0]),(*m_piperIdToIndex).at(elemDef[1]),(*m_piperIdToIndex).at(elemDef[2]),(*m_piperIdToIndex).at(elemDef[3])));
        break;
    }               
    case ElementType::ELT_HEXA:{
        addHexahedron(m_editHexa, Hexahedron((*m_piperIdToIndex).at(elemDef[0]),(*m_piperIdToIndex).at(elemDef[1]),(*m_piperIdToIndex).at(elemDef[2]),(*m_piperIdToIndex).at(elemDef[3]),(*m_piperIdToIndex).at(elemDef[4]),(*m_piperIdToIndex).at(elemDef[5]),(*m_piperIdToIndex).at(elemDef[6]),(*m_piperIdToIndex).at(elemDef[7])));
        break;
    }
    case ElementType::ELT_PENTA:{
        addPentahedron(m_editPenta, Pentahedron((*m_piperIdToIndex).at(elemDef[0]),(*m_piperIdToIndex).at(elemDef[1]),(*m_piperIdToIndex).at(elemDef[2]),(*m_piperIdToIndex).at(elemDef[3]),(*m_piperIdToIndex).at(elemDef[4]),(*m_piperIdToIndex).at(elemDef[5])));
        break;
    }
    case ElementType::ELT_PYRA:{
        addPyramid(m_editPyramids, Pyramid((*m_piperIdToIndex).at(elemDef[0]),(*m_piperIdToIndex).at(elemDef[1]),(*m_piperIdToIndex).at(elemDef[2]),(*m_piperIdToIndex).at(elemDef[3]),(*m_piperIdToIndex).at(elemDef[4])));
        break;
    }
    default:
        serr << "ElementType not handled: " << (int)elem.getType() << sendl;
        break;
    }
}

void PiperMeshLoader::loadEntity(std::string const& entityName, bool envelopOnly)
{
    sout << "loadEntity(): " << entityName << sendl;
    FEModel const& fem = piper::Context::instance().project().model().fem();
    Entity const& entity = piper::Context::instance().project().model().metadata().entity(entityName);

    // group of nodes
//    for (auto it = entity.groupNode.begin(); it != entity.groupNode.end(); ++it) {
//        SId sid = fem.getGroupNode(*it).get();
//        for(auto it=sid.begin(); it!=sid.end(); ++it) {
//            addNode(myPosition, fem.getNode(*it));
//        }
//    }

    if (!envelopOnly) {
		// group element 2D
		for (auto it = entity.groupElement2D.begin(); it != entity.groupElement2D.end(); ++it) {
			SId sid = fem.getGroupElements2D().getEntity(*it)->get();
			for(auto it=sid.begin(); it!=sid.end(); ++it) {
				Element2D const& elem = fem.getElement2D(*it);
                addElement2D(elem, fem);
			}
		}


		// group element 3D
		for (auto it = entity.groupElement3D.begin(); it != entity.groupElement3D.end(); ++it) {
			SId sid = fem.getGroupElements3D().getEntity(*it)->get();
			for(auto it=sid.begin(); it!=sid.end(); ++it) {
				Element3D const& elem = fem.getElement3D(*it);
				addElement3D(elem);
			}
		}

		//group element 1D
		for (auto it = entity.groupElement1D.begin(); it != entity.groupElement1D.end(); ++it) {
			SId sid = fem.getGroupElements1D().getEntity(*it)->get();
			for(auto it=sid.begin(); it!=sid.end(); ++it) {
				Element1D const& elem = fem.getElement1D(*it);
				addElement1D(elem);
			}
		}
	}
	else {
        // for the envelop, make sure we use the same nodes indices as the one defined in the piper entity
        piper::hbm::VId const& nodes = entity.getEnvelopNodes(fem);
        for (auto it=nodes.begin(); it!=nodes.end(); ++it)
            addNode(fem.getNode(*it));

        std::vector<ElemDef> const& env2d = entity.getEnvelopElements(fem);

		// add element 2D
		for (auto it=env2d.begin(); it!=env2d.end(); ++it) {
			Element2D elem;
			elem.set( *it);
            addElement2D(elem, fem, false);
		}
	}
}

void PiperMeshLoader::loadEnvironment(std::string const& environmentName)
{
    piper::hbm::FEModel const& envModel = piper::Context::instance().project().environment().getEnvironmentModel(environmentName).envmodel();
    for (auto const& idElem : envModel.getElements2D().getContainer())
        addElement2D(*(idElem.second), envModel, true);
}

void PiperMeshLoader::loadCtrlPt(piper::hbm::Id ctrlPtSetId){
    sout << "loadCtrlPt(): " << ctrlPtSetId << sendl;
    FEModel const& fem = piper::Context::instance().project().model().fem();
    if(piper::Context::instance().project().model().metadata().hasInteractionControlPoint(ctrlPtSetId)){
        InteractionControlPoint const& ctrlPt = piper::Context::instance().project().model().metadata().getInteractionControlPoint(ctrlPtSetId);

        for (auto it = ctrlPt.getGroupNodeId().begin(); it!=ctrlPt.getGroupNodeId().end(); ++it)
            addNode(fem.getNode(*it));
    }
}

void PiperMeshLoader::loadLandmark(std::string const& landMarkName){
    sout << "loadLandmark(): " << landMarkName << sendl;
    FEModel const& fem = piper::Context::instance().project().model().fem();
    if(piper::Context::instance().project().model().metadata().hasLandmark(landMarkName)) {
        Landmark const& landmark = piper::Context::instance().project().model().metadata().landmark(landMarkName);
        for (SId::const_iterator it=landmark.node.begin(); it!=landmark.node.end(); ++it)
            addNode(fem.getNode(*it));
        for (SId::const_iterator it1=landmark.groupNode.begin(); it1!=landmark.groupNode.end(); ++it1) {
            SId currentGroupNode = fem.getGroupNode(*it1).get();
            for (SId::const_iterator it2=currentGroupNode.begin(); it2!=currentGroupNode.end(); ++it2)
                addNode(fem.getNode(*it2));
        }
    }
}

void PiperMeshLoader::loadModel()
{
    sout << "loadModel()" << sendl;
    FEModel const& fem = piper::Context::instance().project().model().fem();

    Elements2D const& elements = fem.getElements2D();
    for (auto it=elements.getContainer().begin(); it!=elements.getContainer().end(); ++it)
        addElement2D(*(it->second), fem);

    Elements3D const& elements3 = fem.getElements3D();
    for (auto it=elements3.getContainer().begin(); it!=elements3.getContainer().end(); ++it)
        addElement3D(*(it->second));

    Elements1D const& elements1 = fem.getElements1D();
    for (auto it=elements1.getContainer().begin(); it!=elements1.getContainer().end(); ++it)
        addElement1D(*(it->second));
  
}

void PiperMeshLoader::loadAllNodes()
{
    sout << "loadAllNodes()" << sendl;
    FEModel const& fem = piper::Context::instance().project().model().fem();

    if (m_editPosition!=nullptr && m_editPositionsId!=nullptr){
        for (auto it = fem.getNodes().begin(); it!=fem.getNodes().end(); ++it)
            addNode(*(*it).second);
    }

}


bool PiperMeshLoader::load()
{
        if(!_topologyFromData){
            m_editTriangles = triangles.beginEdit();
            m_editQuads = quads.beginEdit();
            m_editTetra = tetrahedra.beginEdit();
            m_editHexa = hexahedra.beginEdit();
            m_editPenta = pentahedra.beginEdit();
            m_editPyramids = pyramids.beginEdit();
            m_editBar = edges.beginEdit();
    
            m_editTriangles->clear();
            m_editQuads->clear();
            m_editHexa->clear();
            m_editTetra->clear();
            m_editPenta->clear();
            m_editPyramids->clear();
            m_editBar->clear();
        }

        if(_extPiperMeshLoaderPtr==nullptr ){
            m_piperIdToIndex = m_piperIdToIndex2.beginEdit();
            m_editPosition =  positions.beginEdit();
            m_editPositionsId =  d_positionsId.beginEdit();

            m_piperIdToIndex->clear();
            m_editPosition->clear();
            m_editPositionsId->clear();
        }
        else  {
            m_piperIdToIndex = _extPiperMeshLoaderPtr->getPiperIdToIndex(); //m_piperIdToIndex2.beginEdit();
            m_lastNodeIndex = m_piperIdToIndex->size(); //TODOThomas : reverifier que c'est bien ca ce qu'il faut faire ?
        }

        if (d_entityName.isSet())
            loadEntity(d_entityName.getValue(), d_envelopOnly.getValue());
        else if (d_environmentName.isSet())
            loadEnvironment(d_environmentName.getValue());
        else if (d_controlPointId.isSet())
            loadCtrlPt(d_controlPointId.getValue());
        else if (d_landmarkName.isSet())
            loadLandmark(d_landmarkName.getValue());
        else if (d_loadModel.getValue())
            loadModel();
        else if (d_loadAllNodes.getValue())
            loadAllNodes();
        else if(_extPiperMeshLoaderPtr==nullptr && !_topologyFromData)
            serr << "load(): nothing to load" << sendl;

        triangles.endEdit();
        quads.endEdit();
        tetrahedra.endEdit();
        hexahedra.endEdit();
        pentahedra.endEdit();
        pyramids.endEdit();
        edges.endEdit();

        m_piperIdToIndex2.endEdit();
        positions.endEdit();
        d_positionsId.endEdit();
  
        if(positions.isSet())
            positions.endEdit();
        if(triangles.isSet())
            triangles.endEdit();
        if(quads.isSet())
            quads.endEdit();
        if(tetrahedra.isSet())
            tetrahedra.endEdit();
        if(hexahedra.isSet())
            hexahedra.endEdit();
        if(pentahedra.isSet())
            pentahedra.endEdit();
        if(pyramids.isSet())
            pyramids.endEdit();
        if(edges.isSet())
            edges.endEdit();
        if(m_piperIdToIndex2.isSet())
            m_piperIdToIndex2.endEdit();

        return true;
}

const sofa::defaulttype::ResizableExtVector<sofa::defaulttype::ExtVec3fTypes::Coord>& PiperMeshLoader::getExtVertices() const
{
    if(_extPiperMeshLoaderPtr!=nullptr)
        return _extPiperMeshLoaderPtr->getExtVertices();
    else
        return _extPosition;
}

const sofa::defaulttype::ResizableExtVector<sofa::defaulttype::ExtVec3fTypes::Deriv>& PiperMeshLoader::getExtVnormals() const
{
    if(_extPiperMeshLoaderPtr!=nullptr && (!_topologyFromData || !createSubelements.getData() || !localNormal.getData()))
        return _extPiperMeshLoaderPtr->getExtVnormals();
    else
        return _extNormals;
}

const sofa::defaulttype::ResizableExtVector<PiperMeshLoader::Triangle>& PiperMeshLoader::getExtTriangles() const{
        if (_extPiperMeshLoaderPtr!=nullptr && !_topologyFromData)
        return _extPiperMeshLoaderPtr->getExtTriangles();
    else
        return _extTriangles;

}
const sofa::defaulttype::ResizableExtVector<PiperMeshLoader::Quad>& PiperMeshLoader::getExtQuads() const{
    if (_extPiperMeshLoaderPtr!=nullptr && !_topologyFromData)
        return _extPiperMeshLoaderPtr->getExtQuads();
    else
        return _extQuads;

}
const sofa::defaulttype::ResizableExtVector<PiperMeshLoader::Edge>& PiperMeshLoader::getExtEdges() const{
    if (_extPiperMeshLoaderPtr!=nullptr && !_topologyFromData)
        return _extPiperMeshLoaderPtr->getExtEdges();
    else
        return _extEdges;

}

const helper::vector<PiperMeshLoader::Edge>& PiperMeshLoader::getEdges() {
 if (_extPiperMeshLoaderPtr!=nullptr && !_topologyFromData)
        return _extPiperMeshLoaderPtr->getEdges();
    else
        return edges.getValue();
}

const helper::vector<PiperMeshLoader::Triangle>& PiperMeshLoader::getTriangles() {
    if (_extPiperMeshLoaderPtr!=nullptr && !_topologyFromData)
        return _extPiperMeshLoaderPtr->getTriangles();
    else
        return triangles.getValue();
}

const helper::vector<PiperMeshLoader::Quad>& PiperMeshLoader::getQuads() {
    if (_extPiperMeshLoaderPtr!=nullptr && !_topologyFromData)
        return _extPiperMeshLoaderPtr->getQuads();
    else
        return quads.getValue();
}

const helper::vector<PiperMeshLoader::Tetrahedron>& PiperMeshLoader::getTetrahedra() {
    if (_extPiperMeshLoaderPtr!=nullptr && !_topologyFromData)
        return _extPiperMeshLoaderPtr->getTetrahedra();
    else
        return tetrahedra.getValue();
}

const helper::vector<PiperMeshLoader::Hexahedron>& PiperMeshLoader::getHexahedra() {
    if (_extPiperMeshLoaderPtr!=nullptr && !_topologyFromData)
        return _extPiperMeshLoaderPtr->getHexahedra();
    else
        return hexahedra.getValue();
}

const helper::vector<PiperMeshLoader::Pentahedron>& PiperMeshLoader::getPentahedra() {
        if (_extPiperMeshLoaderPtr!=nullptr && !_topologyFromData)
        return _extPiperMeshLoaderPtr->getPentahedra();
    else
        return pentahedra.getValue();
}

const helper::vector<PiperMeshLoader::Pyramid>& PiperMeshLoader::getPyramids() {
    if (_extPiperMeshLoaderPtr!=nullptr && !_topologyFromData)
        return _extPiperMeshLoaderPtr->getPyramids();
    else
        return pyramids.getValue();
}

std::map < piper::hbm::Id, unsigned int > * PiperMeshLoader::getPiperIdToIndex() 
{
    if (_extPiperMeshLoaderPtr!=nullptr)
        return _extPiperMeshLoaderPtr->getPiperIdToIndex();
    else
        return m_piperIdToIndex;
}

const PiperMeshLoader::VecPosition* PiperMeshLoader::getPosition() const
{
    if (_extPiperMeshLoaderPtr!=nullptr)
        return _extPiperMeshLoaderPtr->getPosition();
    else
        return &positions.getValue();
        
}

const PiperMeshLoader::VecId* PiperMeshLoader::getPositionsId() const
{
    if (_extPiperMeshLoaderPtr!=nullptr)
        return _extPiperMeshLoaderPtr->getPositionsId();
    else
        return &d_positionsId.getValue();
}

Data<helper::vector<sofa::defaulttype::Vec<3,SReal> > > & PiperMeshLoader::getNormals()
{
    if(_extPiperMeshLoaderPtr!=nullptr && (!_topologyFromData || !createSubelements.getData() || !localNormal.getData()))
        return _extPiperMeshLoaderPtr->getNormals();
    else
    {
        return normals;
    }
}


void PiperMeshLoader::updateNormals()
{
    if(_extPiperMeshLoaderPtr==nullptr || (_topologyFromData && createSubelements.getData())){

    const helper::vector<sofa::defaulttype::Vector3>* raPositions = getPosition();
    const helper::vector<PiperMeshLoader::Triangle> raTriangles = getTriangles();
    const helper::vector<PiperMeshLoader::Quad> raQuads = getQuads();

    //look if we already have loaded normals
    if (normals.getValue().size() == raPositions->size())
        return;

    helper::WriteAccessor<Data<helper::vector<sofa::defaulttype::Vec<3,SReal> > > > waNormals = getNormals();

    if(waNormals.size() != raPositions->size())
        waNormals.resize(raPositions->size());

    for (size_t i = 0; i < raTriangles.size() ; i++)
    {
        const sofa::defaulttype::Vec<3,SReal>  v1 = (*raPositions)[raTriangles[i][0]];
        const sofa::defaulttype::Vec<3,SReal>  v2 = (*raPositions)[raTriangles[i][1]];
        const sofa::defaulttype::Vec<3,SReal>  v3 = (*raPositions)[raTriangles[i][2]];
        sofa::defaulttype::Vec<3,SReal> n = cross(v2-v1, v3-v1);

        n.normalize();
        waNormals[raTriangles[i][0]] += n;
        waNormals[raTriangles[i][1]] += n;
        waNormals[raTriangles[i][2]] += n;

    }
    for (size_t i = 0; i < raQuads.size() ; i++)
    {
        const sofa::defaulttype::Vec<3,SReal> & v1 = (*raPositions)[raQuads[i][0]];
        const sofa::defaulttype::Vec<3,SReal> & v2 = (*raPositions)[raQuads[i][1]];
        const sofa::defaulttype::Vec<3,SReal> & v3 = (*raPositions)[raQuads[i][2]];
        const sofa::defaulttype::Vec<3,SReal> & v4 = (*raPositions)[raQuads[i][3]];
        sofa::defaulttype::Vec<3,SReal> n1 = cross(v2-v1, v4-v1);
        sofa::defaulttype::Vec<3,SReal> n2 = cross(v3-v2, v1-v2);
        sofa::defaulttype::Vec<3,SReal> n3 = cross(v4-v3, v2-v3);
        sofa::defaulttype::Vec<3,SReal> n4 = cross(v1-v4, v3-v4);
        n1.normalize(); n2.normalize(); n3.normalize(); n4.normalize();
        waNormals[raQuads[i][0]] += n1;
        waNormals[raQuads[i][1]] += n2;
        waNormals[raQuads[i][2]] += n3;
        waNormals[raQuads[i][3]] += n4;
    }

    for (size_t i = 0; i < waNormals.size(); i++)
    {
        waNormals[i].normalize();
    }
}
}

void PiperMeshLoader::updateMesh(){

    MeshLoader::updateMesh();

    Data<helper::vector<sofa::defaulttype::Vec<3,SReal> > > & meshNormals = getNormals();
    const helper::vector<sofa::defaulttype::Vector3>& meshPositions = positions.getValue();
    const helper::vector<Triangle>& meshTriangles = triangles.getValue();
    const helper::vector<Quad>& meshQuads = quads.getValue();
    const helper::vector<Edge>& meshEdges= edges.getValue();

    _extNormals.clear();
    _extPosition.clear();
    _extTriangles.clear();
    _extQuads.clear();
    _extEdges.clear();

    if(_extPiperMeshLoaderPtr==nullptr || (_topologyFromData && createSubelements.getData() && localNormal.getData()))
    {
        _extNormals.reserve(meshNormals.getValue().size());
        for(int i=0; i<meshNormals.getValue().size();i++){
            _extNormals.push_back(Vec3f(meshNormals.getValue()[i].x(),meshNormals.getValue()[i].y(), meshNormals.getValue()[i].z()));
        }
    }

    if(_extPiperMeshLoaderPtr==nullptr){
        _extPosition.reserve(meshPositions.size());
        for(int i=0; i<meshPositions.size();++i){
            _extPosition.push_back(Vec3f(meshPositions[i].x(),meshPositions[i].y(),meshPositions[i].z()));
        }
    }

    if (_extPiperMeshLoaderPtr==nullptr || _topologyFromData){
        _extTriangles.reserve(meshTriangles.size());
        _extQuads.reserve(meshQuads.size());
        _extEdges.reserve(meshEdges.size());
        for(int i=0;i<meshTriangles.size();++i){
            _extTriangles.push_back(meshTriangles[i]);
        }

        for(int i=0;i<meshQuads.size();++i){
            _extQuads.push_back(meshQuads[i]);
        }

        for(int i=0;i<meshEdges.size();++i){
            _extEdges.push_back(meshEdges[i]);
        }
    }
}

} // namespace loader

} // namespace component

} // namespace sofa
