#include "EntityJoint.h"

#include "xmlTools.h"

#include <sstream>

namespace piper {
namespace hbm {

std::map<std::string, EntityJoint::ConstrainedDofType> BaseJointMetadata::strToConstrainedDofType =
{ { "hard", EntityJoint::ConstrainedDofType::HARD },
  { "soft", EntityJoint::ConstrainedDofType::SOFT } };

std::map<EntityJoint::ConstrainedDofType, std::string> BaseJointMetadata::constrainedDofTypeToStr =
{ { EntityJoint::ConstrainedDofType::HARD, "hard" },
  { EntityJoint::ConstrainedDofType::SOFT, "soft" } };

BaseJointMetadata::BaseJointMetadata()
    : BaseMetadata()
    , m_constrainedDofType(ConstrainedDofType::HARD)
{ }

BaseJointMetadata::BaseJointMetadata(const std::string &name)
    : BaseMetadata(name)
    , m_constrainedDofType(ConstrainedDofType::HARD)
{ }

void BaseJointMetadata::parseXml(tinyxml2::XMLElement* element)
{
    BaseMetadata::parseXml(element);

    if (element->FirstChildElement("Dof")) {
        tinyxml2::XMLElement* xmlDof = element->FirstChildElement("Dof");
        if (xmlDof->Attribute("constrainedDofType"))
            m_constrainedDofType=strToConstrainedDofType[xmlDof->Attribute("constrainedDofType")];
        std::vector<bool> vdof;
        parseValueCont(vdof, xmlDof);
        int n=0;
        for (bool const& b : vdof) {
            m_dof[n] = b;
            n++;
        }
    }
}

void BaseJointMetadata::serializeXml(tinyxml2::XMLElement* element) const
{
    BaseMetadata::serializeXml(element);

    // dof
    tinyxml2::XMLElement* xmlDof;
    xmlDof = element->GetDocument()->NewElement("Dof");
    xmlDof->SetAttribute("constrainedDofType", constrainedDofTypeToStr[m_constrainedDofType].c_str());
    serializeValueCont(xmlDof, m_dof);
    element->InsertEndChild(xmlDof);
}

EntityJoint::EntityJoint()
    : BaseJointMetadata()
{ }

        EntityJoint::EntityJoint(std::string const& name)
            : BaseJointMetadata(name)
        {}

        EntityJoint::EntityJoint(tinyxml2::XMLElement* element)
		{
			parseXml(element);
		}

		void EntityJoint::setEntity1( const std::string& name) {
			m_entity1Name=name;
		}

		void EntityJoint::setEntity2( const std::string& name) {
			m_entity2Name=name;
		}

		//const Id& EntityJoint::getFEJointId() const {

		//	return m_idjoint;
		//}
			
        void EntityJoint::parseXml(tinyxml2::XMLElement* element)
		{
            BaseJointMetadata::parseXml(element);

            tinyxml2::XMLElement* jointEntity = element->FirstChildElement("jointEntity");
            m_entity1Name = jointEntity->FirstChildElement("name")->GetText();
            jointEntity->FirstChildElement("FrameId")->QueryUnsignedText(&m_entity1FrameId);

            jointEntity = jointEntity->NextSiblingElement("jointEntity");
            m_entity2Name = jointEntity->FirstChildElement("name")->GetText();
            jointEntity->FirstChildElement("FrameId")->QueryUnsignedText(&m_entity2FrameId);

		}

		void EntityJoint::serializeXml(tinyxml2::XMLElement* element) const
		{
            // name
            BaseJointMetadata::serializeXml(element);

            {
                // jointEntity 1
                tinyxml2::XMLElement* xmlJointEntity = element->GetDocument()->NewElement("jointEntity");
                tinyxml2::XMLElement* xmlJointEntityName = element->GetDocument()->NewElement("name");
                xmlJointEntityName->SetText(m_entity1Name.c_str());
                xmlJointEntity->InsertEndChild(xmlJointEntityName);
                tinyxml2::XMLElement* xmlJointEntityFrameId = element->GetDocument()->NewElement("FrameId");
                xmlJointEntityFrameId->SetText(m_entity1FrameId);
                xmlJointEntity->InsertEndChild(xmlJointEntityFrameId);
                element->InsertEndChild(xmlJointEntity);
            }

            {
                // jointEntity 2
                tinyxml2::XMLElement* xmlJointEntity = element->GetDocument()->NewElement("jointEntity");
                tinyxml2::XMLElement* xmlJointEntityName = element->GetDocument()->NewElement("name");
                xmlJointEntityName->SetText(m_entity2Name.c_str());
                xmlJointEntity->InsertEndChild(xmlJointEntityName);
                tinyxml2::XMLElement* xmlJointEntityFrameId = element->GetDocument()->NewElement("FrameId");
                xmlJointEntityFrameId->SetText(m_entity2FrameId);
                xmlJointEntity->InsertEndChild(xmlJointEntityFrameId);
                element->InsertEndChild(xmlJointEntity);
            }

		}


}
}
