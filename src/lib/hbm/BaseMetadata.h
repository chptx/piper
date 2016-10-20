#ifndef PIPER_HBM_BASEMETADATA_H
#define PIPER_HBM_BASEMETADATA_H

#pragma warning(disable:4251) // this should eventually be removed and dealt with properly through pImpl or other means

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

    /**
     * @brief Base class for Metadata.
     *
     * @author Erwan JOLIVET @date 2016
     */
    class HBM_EXPORT BaseMetadata {
    public:
        BaseMetadata();
        BaseMetadata(std::string const& name);

        ~BaseMetadata();

        void setName(const std::string& name);
        std::string const& name() const;

        virtual void serializeXml(tinyxml2::XMLElement* element) const;

    protected:
        std::string m_name;
	    virtual void parseXml(tinyxml2::XMLElement* element);
    };


    /**
     * @brief base Metadata defined as group of FE components.
     *
     * @author Erwan JOLIVET @date 2016
     */
     class HBM_EXPORT BaseMetadataGroup : public BaseMetadata {
     public:
        BaseMetadataGroup();
        BaseMetadataGroup(std::string const& name);
        ~BaseMetadataGroup();

        virtual void serializeXml(tinyxml2::XMLElement* element) const;

        const VId& get_groupNode() const { return groupNode; }
        const VId& get_groupElement1D() const { return groupElement1D; }
        const VId& get_groupElement2D() const { return groupElement2D; }
        const VId& get_groupElement3D() const { return groupElement3D; }
        const VId& get_groupGroup() const { return groupGroup; }

        VId& get_groupNode() { return groupNode; }
        VId& get_groupElement1D() { return groupElement1D; }
        VId& get_groupElement2D() { return groupElement2D; }
        VId& get_groupElement3D() { return groupElement3D; }
        VId& get_groupGroup() { return groupGroup; }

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
