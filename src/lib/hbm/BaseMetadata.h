#ifndef PIPER_HBM_BASEMETADATA_H
#define PIPER_HBM_BASEMETADATA_H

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


namespace piper {
namespace hbm {

class FEModel;

/**
 * @brief Base class for Metadata.
 *
 * @author Erwan JOLIVET @date 2016
 */
class HBM_EXPORT BaseMetadata {
public:
    BaseMetadata();
    BaseMetadata(std::string const& name);
    BaseMetadata(tinyxml2::XMLElement* element);

    void setName(const std::string& name);
    std::string const& name() const;

    virtual void serializeXml(tinyxml2::XMLElement* element)const = 0;

protected:
	virtual void parseXml(tinyxml2::XMLElement* element)=0;

    std::string m_name;
};


/**
 * @brief base Metadata defined y group of FE components.
 *
 * @author Erwan JOLIVET @date 2016
 */
 class HBM_EXPORT BaseMetadataGroup: public BaseMetadata {
 public:
    BaseMetadataGroup();
    BaseMetadataGroup(std::string const& name);
    BaseMetadataGroup(tinyxml2::XMLElement* element);

    virtual void serializeXml(tinyxml2::XMLElement* element) const;

 protected:
     VId groupNode;
     VId groupElement1D;
     VId groupElement2D;
     VId groupElement3D;
     VId groupGroup;

     virtual bool has_groupNode() const=0;
     virtual bool has_groupElement1D() const=0;
     virtual bool has_groupElement2D() const=0;
     virtual bool has_groupElement3D() const=0;
     virtual bool has_groupGroup() const=0;

     virtual void parseXml(tinyxml2::XMLElement* element);
 };
 


}
}

#endif // PIPER_HBM_BASEMETADATA_H