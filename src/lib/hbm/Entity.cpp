#include "Entity.h"

#include <set>
#include <algorithm>

#include "xmlTools.h"
#include "FEModel.h"


#include <ctime>

namespace piper {
namespace hbm {

Entity::Entity() : m_isEnvelopComputed(false)
{}

Entity::Entity(std::string const& name)
    : m_name(name)
    , m_isEnvelopComputed(false)
{}

Entity::Entity(tinyxml2::XMLElement* element)
    : m_isEnvelopComputed(false)
{
    parseXml(element);
}

std::string const& Entity::name() const
{
    return m_name;
}

std::vector<double> Entity::getOneVertex(const FEModel *fem) const
{
    Id idNode;
    if (groupElement2D.size()>0) {
        Id idElem2D = *(fem->getGroupElements2D(*(groupElement2D.begin())).get().begin());
        idNode = *(fem->getElement2D(idElem2D).get().begin());
    }
    else if (groupElement3D.size()>0) {
        Id idElem3D = *(fem->getGroupElements3D(*(groupElement3D.begin())).get().begin());
        idNode = *(fem->getElement3D(idElem3D).get().begin());
    }
    else
        throw std::runtime_error("Cannot get a vertex on Entity: "+name());
    Node const& node = fem->getNode(idNode);
    std::vector<double> vertex;
    vertex.push_back(node.getCoordX());
    vertex.push_back(node.getCoordY());
    vertex.push_back(node.getCoordZ());
    return vertex;
}

void Entity::parseXml(tinyxml2::XMLElement* element)
{
    m_name = element->FirstChildElement("name")->GetText();

    parseIds(this->groupNode, element->FirstChildElement("groupNode"));
    parseIds(this->groupElement1D, element->FirstChildElement("groupElement1D"));
    parseIds(this->groupElement2D, element->FirstChildElement("groupElement2D"));
    parseIds(this->groupElement3D, element->FirstChildElement("groupElement3D"));
    parseIds(this->groupGroup, element->FirstChildElement("groupGroup"));

}

void Entity::serializeXml(tinyxml2::XMLElement* element) const
{
    tinyxml2::XMLElement* xmlName = element->GetDocument()->NewElement("name");
    xmlName->SetText(name().c_str());
    element->InsertEndChild(xmlName);
    tinyxml2::XMLElement* xmlIds;
    if (!this->groupNode.empty()) {
        xmlIds = element->GetDocument()->NewElement("groupNode");
        serializeIds(xmlIds, this->groupNode);
        element->InsertEndChild(xmlIds);
    }
    if (!this->groupElement1D.empty()) {
        xmlIds = element->GetDocument()->NewElement("groupElement1D");
        serializeIds(xmlIds, this->groupElement1D);
        element->InsertEndChild(xmlIds);
    }
    if (!this->groupElement2D.empty()) {
        xmlIds = element->GetDocument()->NewElement("groupElement2D");
        serializeIds(xmlIds, this->groupElement2D);
        element->InsertEndChild(xmlIds);
    }
    if (!this->groupElement3D.empty()) {
        xmlIds = element->GetDocument()->NewElement("groupElement3D");
        serializeIds(xmlIds, this->groupElement3D);
        element->InsertEndChild(xmlIds);
    }
    if (!this->groupGroup.empty()) {
        xmlIds = element->GetDocument()->NewElement("groupGroup");
        serializeIds(xmlIds, this->groupGroup);
        element->InsertEndChild(xmlIds);
    }
}

void Entity::setName( const std::string& name) {
    m_name = name;
}

VId const& Entity::getEnvelopNodes(const FEModel& femodel) const
{
    if (!m_isEnvelopComputed)
        computeEntityEnvelop(femodel);
    return m_envelopNodes;
}

std::map<Id, unsigned int> const& Entity::getEnvelopNodesToIndexMap(FEModel const& femodel) const
{
    if (!m_isEnvelopComputed)
        computeEntityEnvelop(femodel);
    return m_envelopNodesToIndex;
}

std::vector<ElemDef> const& Entity::getEnvelopElements(const FEModel& femodel) const
{
    if (!m_isEnvelopComputed)
        computeEntityEnvelop(femodel);
    return m_envelopElements;
}

//void Entity::getEntityEnvelop( FEModel& femenv, const FEModel& femodel) const {
//    std::vector<ElemDef> env;
//    getEntityEnvelop( env, femodel);

//    Id offsetidnode=femodel.getNodes().getMaxId();
//    Id offsetidelement2D=femodel.getElements2D().getMaxId();
//    SId nid;

//    unsigned int count2d=1;
//    for(auto it=env.begin(); it!=env.end(); ++it) {
//        ElemDef curelem=*it;
//        for (auto itt=curelem.begin(); itt!=curelem.end(); ++itt)
//            *itt+=offsetidnode;
//        femenv.set<Element2D>( new Element2D( offsetidelement2D+count2d, curelem));
//        std::copy( femenv.get<Element2D>( offsetidelement2D+count2d)->get().begin(), femenv.get<Element2D>( offsetidelement2D+count2d)->get().end(), std::inserter( nid, nid.end() ) );
//        count2d++;
//    }
//    // add node in fementity
//    for(auto it=nid.begin(); it!=nid.end(); ++it) {
//        femenv.set<Node>( new Node( *it, femodel.getNode( (*it)-offsetidnode)->get()));
//    }
//}

void Entity::computeEntityEnvelop( const FEModel& femodel) const
{
    m_envelopElements.clear();
    m_envelopNodes.clear();
    m_envelopNodesToIndex.clear();

    bool spy=true;
    // group element 2D
    std::vector<ElemDef> v2d;

    if (groupElement2D.size() > 0 ) {
        for (auto it1 = groupElement2D.begin(); it1 != groupElement2D.end(); ++it1) {
            SId sid = femodel.getGroupElements2D(*it1).get();
            for(auto it2=sid.begin(); it2!=sid.end(); ++it2) {
                v2d.push_back( femodel.getElement2D(*it2).get());
            }
        }
        if (groupElement3D.size() > 0)
            spy = Element2D::checkFreeEdge( v2d);
    }

    //std::cout << "v2d.size() : " << v2d.size() << std::endl;

    if (spy && groupElement3D.size() > 0) {
        std::vector<ElemDef> v3d, v2dadd;
        for (auto it = groupElement3D.begin(); it != groupElement3D.end(); ++it) {
            SId sid = femodel.getGroupElements3D(*it).get();
            for(auto it=sid.begin(); it!=sid.end(); ++it) {
                v3d.push_back( femodel.getElement3D(*it).get());
            }
        }

		std::clock_t startTime = std::clock();
        v2dadd = Element3D::extractElement2DfromElement3Ddefinition( v3d);
		std::cout << double(clock() - startTime) / (double)CLOCKS_PER_SEC << " seconds." << std::endl;
		//std::cout << "v2dadd.size() : " << v2dadd.size() << std::endl;

        // sort
        if (v2d.size() > 0) {
            sort(v2d.begin(), v2d.end(), CompElem());
            sort(v2dadd.begin(), v2dadd.end(), CompElem());
            CompElem myTestElem;
            std::set_difference(v2dadd.begin(), v2dadd.end(), v2d.begin(), v2d.end(), back_inserter(m_envelopElements), myTestElem);
            m_envelopElements.insert(m_envelopElements.end(), v2d.begin(), v2d.end());
            //std::cout << "env.size() : " << env.size() << std::endl;
        }
        else
            m_envelopElements = v2dadd;
    }
    else {
        m_envelopElements = v2d;
    }
    //std::cout << "env.size() : " << env.size() << std::endl;

    // get the uniques nodes
    std::set<Id> envelopNodesUnique;
    for (auto it = m_envelopElements.begin(); it != m_envelopElements.end(); ++it)
        envelopNodesUnique.insert(it->begin(), it->end());
    std::move(envelopNodesUnique.begin(), envelopNodesUnique.end(), std::back_inserter(m_envelopNodes));
    for (std::size_t i=0; i<m_envelopNodes.size(); ++i)
        m_envelopNodesToIndex[m_envelopNodes[i]]=i;

    m_isEnvelopComputed = true;
}

VId Entity::getEntityNodesIds(const FEModel& femodel) const{
    VId nodeids;
    std::vector<const ElemDef*> vdelemdef;
    for (auto it = groupElement3D.begin(); it != groupElement3D.end(); ++it) {
        SId sid = femodel.getGroupElements3D(*it).get();
        for (auto it = sid.begin(); it != sid.end(); ++it) {
            nodeids.insert(nodeids.end(), femodel.getElement3D(*it).get().begin(), femodel.getElement3D(*it).get().end());
        }
    }
    for (auto it = groupElement2D.begin(); it != groupElement2D.end(); ++it) {
        SId sid = femodel.getGroupElements2D(*it).get();
        for (auto it = sid.begin(); it != sid.end(); ++it) {
            nodeids.insert(nodeids.end(), femodel.getElement2D(*it).get().begin(), femodel.getElement2D(*it).get().end());
        }
    }
    for (auto it = groupElement1D.begin(); it != groupElement1D.end(); ++it) {
        SId sid = femodel.getGroupElements1D(*it).get();
        for (auto it = sid.begin(); it != sid.end(); ++it) {
            nodeids.insert(nodeids.end(), femodel.getElement1D(*it).get().begin(), femodel.getElement1D(*it).get().end());
        }
    }
    std::sort(nodeids.begin(), nodeids.end());
    VId::iterator it;
    it = std::unique(nodeids.begin(), nodeids.end());
    nodeids.resize(std::distance(nodeids.begin(), it));
    return nodeids;
}


}
}


