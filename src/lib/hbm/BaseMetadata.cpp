#include "BaseMetadata.h"

#include <vector>

#include "xmlTools.h"

namespace piper {
    namespace hbm {

    BaseMetadata::BaseMetadata() 
    {
    }

    BaseMetadata::BaseMetadata(std::string const& name) : m_name(name)
    {
    }

    BaseMetadata::~BaseMetadata()
    {
    }

    std::string const& BaseMetadata::name() const
    {
        return m_name;
    }


    void BaseMetadata::setName( const std::string& name) {
        m_name = name;
    }

    void BaseMetadata::parseXml(tinyxml2::XMLElement* element)
    {
        m_name = element->FirstChildElement("name")->GetText();
    }

    void BaseMetadata::serializeXml(tinyxml2::XMLElement* element) const
    {
        tinyxml2::XMLElement* xmlName = element->GetDocument()->NewElement("name");
        xmlName->SetText(name().c_str());
        element->InsertEndChild(xmlName);
    }


    void BaseMetadataGroup::parseXml(tinyxml2::XMLElement* element)
    {
        BaseMetadata::parseXml(element);

	    if (has_groupNode())
		    parseValueCont(this->groupNode, element->FirstChildElement("groupNode"));
	    if (has_groupElement1D())
		    parseValueCont(this->groupElement1D, element->FirstChildElement("groupElement1D"));
	    if (has_groupElement2D())
		    parseValueCont(this->groupElement2D, element->FirstChildElement("groupElement2D"));
	    if (has_groupElement3D())
		    parseValueCont(this->groupElement3D, element->FirstChildElement("groupElement3D"));
	    if (has_groupGroup())
		    parseValueCont(this->groupGroup, element->FirstChildElement("groupGroup"));

    }

    void BaseMetadataGroup::serializeXml(tinyxml2::XMLElement* element) const
    {
        BaseMetadata::serializeXml(element);

        tinyxml2::XMLElement* xmlIds;
        if (has_groupNode() && !this->groupNode.empty()) {
            xmlIds = element->GetDocument()->NewElement("groupNode");
            serializeValueCont(xmlIds, this->groupNode);
            element->InsertEndChild(xmlIds);
        }
        if (has_groupElement1D() && !this->groupElement1D.empty()) {
            xmlIds = element->GetDocument()->NewElement("groupElement1D");
            serializeValueCont(xmlIds, this->groupElement1D);
            element->InsertEndChild(xmlIds);
        }
        if (has_groupElement2D() && !this->groupElement2D.empty()) {
            xmlIds = element->GetDocument()->NewElement("groupElement2D");
            serializeValueCont(xmlIds, this->groupElement2D);
            element->InsertEndChild(xmlIds);
        }
        if (has_groupElement3D() && !this->groupElement3D.empty()) {
            xmlIds = element->GetDocument()->NewElement("groupElement3D");
            serializeValueCont(xmlIds, this->groupElement3D);
            element->InsertEndChild(xmlIds);
        }
        if (has_groupGroup() && !this->groupGroup.empty()) {
            xmlIds = element->GetDocument()->NewElement("groupGroup");
            serializeValueCont(xmlIds, this->groupGroup);
            element->InsertEndChild(xmlIds);
        }
    }

    BaseMetadataGroup::BaseMetadataGroup() : BaseMetadata()
    {
    }

    BaseMetadataGroup::BaseMetadataGroup(std::string const& name): BaseMetadata(name)
    {
    }

    BaseMetadataGroup::~BaseMetadataGroup()
    {
    }

    }
}


