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
	
	const VId& get_groupNode() const {return groupNode;}
	const VId& get_groupElement1D() const {return groupElement1D;}
	const VId& get_groupElement2D() const {return groupElement2D;}
	const VId& get_groupElement3D() const {return groupElement3D;}
	//const VId& get_groupGroup() const {return groupGroup;}

    VId& get_groupNode() { return groupNode; }
    VId& get_groupElement1D() { return groupElement1D; }
    VId& get_groupElement2D() { return groupElement2D; }
    VId& get_groupElement3D() { return groupElement3D; }
    //VId& get_groupGroup() { return groupGroup; }

	/// <param name="femodel">The femodel.</param>
	/// <param name="skip1D">If true, nodes belonging to 1D elements will not be added to the output list.</param>
	/// <param name="skip2D">If true, nodes belonging to 2D elements will not be added to the output list.</param>
	/// <param name="skip3D">If true, nodes belonging to 3D elements will not be added to the output list.</param>
	/// <PARAM NAME="skip nodes">If true, nodes will not be added to the output list.</parma>
	void getGMNodesIds(const FEModel& femodel, VId & vecNodeId, bool skip1D = false, bool skip2D = false, bool skip3D = false, bool skipnodes = false) const;

    /// \returns vector of all nodes id of this generic metadata
    VId getNodeIdVec(const FEModel& fem) const;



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
