#ifndef PIPER_HBM_GENMETADATA_H
#define PIPER_HBM_GENMETADATA_H

#ifdef WIN32
#	ifdef hbm_EXPORTS
#		define HBM_EXPORT __declspec( dllexport )
#	else
#		define HBM_EXPORT __declspec( dllimport )
#	endif
#else
#	define HBM_EXPORT
#endif

#include "BaseMetadata.h"


namespace piper {
namespace hbm {

class FEModel;

 
 /**
 * @brief Generic Metadata.
 *
 * @author Erwan JOLIVET @date 2016
 */
 class HBM_EXPORT GenericMetadata : public BaseMetadataGroup {
public:

    GenericMetadata();
    GenericMetadata(std::string const& name);
    GenericMetadata(tinyxml2::XMLElement* element);

	/// <param name="femodel">The femodel.</param>
	/// <param name="skip1D">If true, nodes belonging to 1D elements will not be added to the output list.</param>
	/// <param name="skip2D">If true, nodes belonging to 2D elements will not be added to the output list.</param>
	/// <param name="skip3D">If true, nodes belonging to 3D elements will not be added to the output list.</param>
	/// <PARAM NAME="skip nodes">If true, nodes will not be added to the output list.</parma>
	void getGMNodesIds(const FEModel& femodel, VId & vecNodeId, bool skip1D = false, bool skip2D = false, bool skip3D = false, bool skipnodes = false) const;

    /// \returns vector of all nodes id of this generic metadata
    VId getNodeIdVec(const FEModel& fem) const;

    // substring at the end of generic metadata used to denote list of nodes that are the boundary between HBM's domains (for decomposition for kriging)
    static std::string const domainDecompositionBoundary;

protected:

	virtual bool has_groupNode() const {return true;}
	virtual bool has_groupElement1D() const {return true;}
	virtual bool has_groupElement2D() const {return true;}
	virtual bool has_groupElement3D() const {return true;}
	virtual bool has_groupGroup() const {return true;}
};

}
}

#endif // PIPER_HBM_GENMETADATA_H
