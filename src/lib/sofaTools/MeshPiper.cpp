#include "MeshPiper.h"

#include <hbm/FEModel.h>

namespace sofa {
namespace helper {
namespace io {

using namespace sofa::defaulttype;
using namespace piper::hbm;

MeshPiper::MeshPiper(piper::hbm::HumanBodyModel const& model, std::string const& entityName)
    : m_lastNodeIndex(0)
    , m_model(model)
    , m_entityName(entityName)
{
    FEModel const& fem = model.fem();
// <<<<<<< HEAD TODO: merge 
// 	Entity const& entity = model.metadata().entity(entityName);
// 
//     std::vector<ElemDef> const& env2d = entity.getEnvelopElements(fem);
// 
// 	// add element 2D
// 	unsigned int count=0;
// 	for (auto it=env2d.begin(); it!=env2d.end(); ++it) {
// 		Element2D elem( count, *it);
// 		count++;
// 		addElement(elem);
// 	}
// =======
    Entity const& entity = model.metadata().entity(entityName);
    // group element 2D
    for (auto it = entity.groupElement2D.begin(); it != entity.groupElement2D.end(); ++it) {
        SId sid = fem.getGroupElements2D(*it).get();
        for(auto it=sid.begin(); it!=sid.end(); ++it) {
            Element2D const& elem = fem.getElement2D(*it);
            addElement(elem);
        }
    }
// >>>>>>> [fix] adapt meshpiper to new Id management
}

void MeshPiper::addNode(Node const& node)
{
    if (m_piperIdToIndex.count(node.getId()) == 0) {
        vertices.push_back(Vector3(node.getCoordX(), node.getCoordY(), node.getCoordZ()));
        m_piperIdToIndex.insert(std::make_pair(node.getId(), m_lastNodeIndex));
        ++m_lastNodeIndex;
    }
}

void MeshPiper::addElement(Element2D const& elem)
{
    vector< vector<int> > vertNormTexIndices;
    vector<int> vIndices, nIndices, tIndices;

    FEModel const& fem = m_model.fem();
    ElemDef const& elemDef = elem.get();

    // add element nodes
    for (auto it = elemDef.begin(); it!=elemDef.end(); ++it)
        addNode(fem.getNode(*it));

    // add element
    switch(elem.getType()) {
    case ElementType::ELT_TRI:
        vIndices.push_back(m_piperIdToIndex[elemDef[0]]);
        vIndices.push_back(m_piperIdToIndex[elemDef[1]]);
        vIndices.push_back(m_piperIdToIndex[elemDef[2]]);
        vertNormTexIndices.push_back(vIndices);
        vertNormTexIndices.push_back(nIndices);
        vertNormTexIndices.push_back(tIndices);
        facets.push_back(vertNormTexIndices);
        break;
	case ElementType::ELT_TRI_THICK:
        vIndices.push_back(m_piperIdToIndex[elemDef[0]]);
        vIndices.push_back(m_piperIdToIndex[elemDef[1]]);
        vIndices.push_back(m_piperIdToIndex[elemDef[2]]);
        vertNormTexIndices.push_back(vIndices);
        vertNormTexIndices.push_back(nIndices);
        vertNormTexIndices.push_back(tIndices);
        facets.push_back(vertNormTexIndices);
        break;
    case ElementType::ELT_QUAD:
        vIndices.push_back(m_piperIdToIndex[elemDef[0]]);
        vIndices.push_back(m_piperIdToIndex[elemDef[1]]);
        vIndices.push_back(m_piperIdToIndex[elemDef[2]]);
        vIndices.push_back(m_piperIdToIndex[elemDef[3]]);
        vertNormTexIndices.push_back(vIndices);
        vertNormTexIndices.push_back(nIndices);
        vertNormTexIndices.push_back(tIndices);
        facets.push_back(vertNormTexIndices);
        break;
	case ElementType::ELT_QUAD_THICK:
        vIndices.push_back(m_piperIdToIndex[elemDef[0]]);
        vIndices.push_back(m_piperIdToIndex[elemDef[1]]);
        vIndices.push_back(m_piperIdToIndex[elemDef[2]]);
        vIndices.push_back(m_piperIdToIndex[elemDef[3]]);
        vertNormTexIndices.push_back(vIndices);
        vertNormTexIndices.push_back(nIndices);
        vertNormTexIndices.push_back(tIndices);
        facets.push_back(vertNormTexIndices);
        break;
    default:
        std::cerr << "ElementType not handled: " << (int)elem.getType() << std::endl;
        break;
    }
}

}
}
}
