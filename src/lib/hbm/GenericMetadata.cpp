#include "GenericMetadata.h"

#include <vector>


#include "xmlTools.h"
#include "FEModel.h"

namespace piper {
namespace hbm {


    std::string const GenericMetadata::domainDecompositionBoundary = "_decomposition";

GenericMetadata::GenericMetadata() : BaseMetadataGroup()
{}

GenericMetadata::GenericMetadata(std::string const& name) : BaseMetadataGroup(name)
{}

GenericMetadata::GenericMetadata(tinyxml2::XMLElement* element)
{
    BaseMetadataGroup::parseXml(element);
}

void GenericMetadata::getGMNodesIds(const FEModel& femodel, VId & vecNodeId, bool skip1D, bool skip2D, bool skip3D, bool skipnodes) const
{
	vecNodeId.clear();
	if (!skip1D)
	{
		for (auto it = groupElement3D.begin(); it != groupElement3D.end(); ++it) {
			const VId& sid = femodel.getGroupElements3D(*it).get();
			for (auto it = sid.begin(); it != sid.end(); ++it) {
				vecNodeId.insert(vecNodeId.end(), femodel.getElement3D(*it).get().begin(), femodel.getElement3D(*it).get().end());
			}
		}
	}
	if (!skip2D)
	{
		for (auto it = groupElement2D.begin(); it != groupElement2D.end(); ++it) {
			const VId& sid = femodel.getGroupElements2D(*it).get();
			for (auto it = sid.begin(); it != sid.end(); ++it) {
				vecNodeId.insert(vecNodeId.end(), femodel.getElement2D(*it).get().begin(), femodel.getElement2D(*it).get().end());
			}
		}
	}
	if (!skip3D)
	{
		for (auto it = groupElement1D.begin(); it != groupElement1D.end(); ++it) {
			const VId& sid = femodel.getGroupElements1D(*it).get();
			for (auto it = sid.begin(); it != sid.end(); ++it) {
				vecNodeId.insert(vecNodeId.end(), femodel.getElement1D(*it).get().begin(), femodel.getElement1D(*it).get().end());
			}
		}
	}
	if (!skipnodes)
	{
		for (auto it = groupNode.begin(); it != groupNode.end(); ++it) {
			const VId& sid = femodel.getGroupNode(*it).get();
			for (auto it = sid.begin(); it != sid.end(); ++it) {
				vecNodeId.push_back(*it);
			}
		}
	}

	std::sort(vecNodeId.begin(), vecNodeId.end());
	VId::iterator it;
	it = std::unique(vecNodeId.begin(), vecNodeId.end());
	vecNodeId.resize(std::distance(vecNodeId.begin(), it));
}

VId GenericMetadata::getNodeIdVec(const FEModel& fem) const
{
    VId vid;
    getGMNodesIds(fem, vid);
    return vid;
}

}
}


