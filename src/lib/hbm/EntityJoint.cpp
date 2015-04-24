#include "EntityJoint.h"

#include <sstream>

namespace piper {
	namespace hbm {

		EntityJoint::EntityJoint(): m_name("undefined"), m_hasFEjoint(false) 
		{}

		EntityJoint::EntityJoint(std::string const& name)
			: m_name(name), m_hasFEjoint(false) 
		{}

		EntityJoint::EntityJoint(tinyxml2::XMLElement* element): m_name("undefined"), m_hasFEjoint(false) 
		{
			parseXml(element);
		}

		std::string const& EntityJoint::name() const {
			return m_name;
		}

		void EntityJoint::setFEJointId( const Id& id) {
			m_hasFEjoint=true;
			m_idjoint=id;
		}

		void EntityJoint::setEntity1( const std::string& name) {
			m_entity_name1=name;
		}

		void EntityJoint::setEntity2( const std::string& name) {
			m_entity_name2=name;
		}

		void EntityJoint::parseXml(tinyxml2::XMLElement* element)
		{
			m_name = element->FirstChildElement("name")->GetText();
			m_entity_name1 = element->FirstChildElement("entityA")->GetText();
			m_entity_name2 = element->FirstChildElement("entityB")->GetText();
			if (element->FirstChildElement("jointId")) {
				m_hasFEjoint=true;
				std::stringstream id(element->FirstChildElement("jointId")->GetText());
				id >> m_idjoint;	
			}
		}

		void EntityJoint::serializeXml(tinyxml2::XMLElement* element) const
		{
			tinyxml2::XMLElement* xmlName = element->GetDocument()->NewElement("name");
			xmlName->SetText(name().c_str());
			element->InsertEndChild(xmlName);
			tinyxml2::XMLElement* xmlEntA = element->GetDocument()->NewElement("entityA");
			xmlEntA->SetText(m_entity_name1.c_str());
			element->InsertEndChild(xmlEntA);
			tinyxml2::XMLElement* xmlEntB = element->GetDocument()->NewElement("entityB");
			xmlEntB->SetText(m_entity_name2.c_str());
			element->InsertEndChild(xmlEntB);
			if (m_hasFEjoint) {
				tinyxml2::XMLElement* xmlJtId;
				xmlJtId = element->GetDocument()->NewElement("jointId");
				xmlJtId->SetText( m_idjoint);
				element->InsertEndChild(xmlJtId);
			}
		}


	}
}