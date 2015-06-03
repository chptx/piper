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
	Entity const& entity = model.metadata().entity(entityName);

	bool spy=true;
	// group element 2D
    std::vector<ElemDef> v2d;
	if (entity.groupElement2D.size() > 0 ) {
		for (auto it = entity.groupElement2D.begin(); it != entity.groupElement2D.end(); ++it) {
			SId sid = fem.getGroupElements2D(*it).get();
			for(auto it=sid.begin(); it!=sid.end(); ++it) {
				v2d.push_back( fem.getElement2D(*it).get());
				//Element const& elem = fem.getElement2D(*it);
				//addElement(elem);
			}
		}
		spy = Element2D::checkFreeEdge( v2d);
	}

	if (spy && entity.groupElement3D.size() > 0) {
        std::vector<ElemDef> v3d, v2dadd;
		for (auto it = entity.groupElement3D.begin(); it != entity.groupElement3D.end(); ++it) {
			SId sid = fem.getGroupElements3D(*it).get();
			for(auto it=sid.begin(); it!=sid.end(); ++it) {
				v3d.push_back( fem.getElement3D(*it).get());
			}
		}
		v2dadd = Element3D::extractElement2DfromElement3Ddefinition( v3d);
		v2d.insert( v2d.end(), v2dadd.begin(), v2dadd.end() );
		// remove duplicate element 2D
		//removeDuplicateElement( v2d);
	}
	// add element 2D
	//
	int count=0;
	for (auto it=v2d.begin(); it!=v2d.end(); ++it) {
		Element2D elem( count, *it);
		count++;
		addElement(elem);
	}
}

void MeshPiper::addNode(Node const& node)
{
    if (m_piperIdToIndex.count(node.getId()) == 0) {
        vertices.push_back(Vector3(node.getCoordX(), node.getCoordY(), node.getCoordZ()));
        m_piperIdToIndex.insert(std::make_pair(node.getId(), m_lastNodeIndex));
        ++m_lastNodeIndex;
    }
}

void MeshPiper::addElement(Element const& elem)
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
