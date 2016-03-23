#include "EntityJoint.h"

#include "xmlTools.h"

#include <sstream>

namespace piper {
	namespace hbm {

        EntityJoint::EntityJoint() : BaseMetadata()
		{}

        EntityJoint::EntityJoint(std::string const& name) : BaseMetadata(name)
		{}

        EntityJoint::EntityJoint(tinyxml2::XMLElement* element)
		{
			parseXml(element);
		}

		void EntityJoint::setDof( const std::array<bool,6> dof) {
			m_dof=dof;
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

		const std::array<bool,6>& EntityJoint::getDof() const {
			return m_dof;
		}

			
        void EntityJoint::parseXml(tinyxml2::XMLElement* element)
		{
            BaseMetadata::parseXml(element);

            tinyxml2::XMLElement* jointEntity = element->FirstChildElement("jointEntity");
            m_entity1Name = jointEntity->FirstChildElement("name")->GetText();
            jointEntity->FirstChildElement("FrameId")->QueryUnsignedText(&m_entity1FrameId);

            jointEntity = jointEntity->NextSiblingElement("jointEntity");
            m_entity2Name = jointEntity->FirstChildElement("name")->GetText();
            jointEntity->FirstChildElement("FrameId")->QueryUnsignedText(&m_entity2FrameId);

			if (element->FirstChildElement("Dof")) {
				std::vector<bool> vdof;
				parseValue(vdof, element->FirstChildElement("Dof"));
				int n=0;
				for (std::vector<bool>::const_iterator it=vdof.begin(); it!=vdof.end(); ++it) {
					m_dof[n] = *it;
					n++;
				}
			}
		}

		void EntityJoint::serializeXml(tinyxml2::XMLElement* element) const
		{
            // name
            BaseMetadata::serializeXml(element);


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

            // dof
            tinyxml2::XMLElement* xmlDof;
            xmlDof = element->GetDocument()->NewElement("Dof");
            std::vector<bool> vdof;
            for (size_t n=0; n<6; n++)
                vdof.push_back( m_dof.at(n));
            serializeValueCont(xmlDof, vdof);
            element->InsertEndChild(xmlDof);
		}


	}
}
