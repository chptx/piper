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

#include <vector>

#include <tinyxml/tinyxml2.h>

#include "types.h"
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
	const VId& get_groupGroup() const {return groupGroup;}

    VId& get_groupNode() { return groupNode; }
    VId& get_groupElement1D() { return groupElement1D; }
    VId& get_groupElement2D() { return groupElement2D; }
    VId& get_groupElement3D() { return groupElement3D; }
    VId& get_groupGroup() { return groupGroup; }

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