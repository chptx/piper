#include "EntityJoint.h"

#include "xmlTools.h"

#include <sstream>

namespace piper {
	namespace hbm {

		EntityJoint::EntityJoint(): m_name("undefined"), m_hasFrame(false), m_hasDof(false)
		{}

		EntityJoint::EntityJoint(std::string const& name)
			: m_name(name), m_hasFrame(false), m_hasDof(false)
		{}

		EntityJoint::EntityJoint(tinyxml2::XMLElement* element): m_name("undefined"), m_hasFrame(false), m_hasDof(false)
		{
			parseXml(element);
		}

		std::string const& EntityJoint::name() const {
			return m_name;
		}

		//void EntityJoint::setFEJointId( const Id& id) {
		//	m_hasFEjoint=true;
		//	m_idjoint=id;
		//}

		void EntityJoint::setFrameId( const Id& id) {
			m_hasFrame=true;
			m_frame_id=id;
		}

		void EntityJoint::setCenterId( const Id& id) {
			m_center_id = id;
		}


		void EntityJoint::setDof( const std::array<bool,6> dof) {
			m_hasDof=true;
			m_dof=dof;
		}

		void EntityJoint::setEntity1( const std::string& name) {
			m_entity_name1=name;
		}

		void EntityJoint::setEntity2( const std::string& name) {
			m_entity_name2=name;
		}

		//const Id& EntityJoint::getFEJointId() const {

		//	return m_idjoint;
		//}

		const Id& EntityJoint::getFrameId() const {
			return m_frame_id;
		}

		const Id& EntityJoint::getCenterId() const {
			return m_center_id;
		}

		const std::array<bool,6>& EntityJoint::getDof() const {
			return m_dof;
		}

			
			void EntityJoint::parseXml(tinyxml2::XMLElement* element)
		{
			m_name = element->FirstChildElement("name")->GetText();
			m_entity_name1 = element->FirstChildElement("entityA")->GetText();
			m_entity_name2 = element->FirstChildElement("entityB")->GetText();
			//if (element->FirstChildElement("jointId")) {
			//	m_hasFEjoint=true;
			//	std::stringstream id(element->FirstChildElement("jointId")->GetText());
			//	id >> m_idjoint;	
			//}
			if (element->FirstChildElement("FrameId")) {
				m_hasFrame=true;
				std::stringstream id(element->FirstChildElement("FrameId")->GetText());
				id >> m_frame_id;	
			}
			if (element->FirstChildElement("CenterId")) {
				m_hasCenter=true;
				std::stringstream id(element->FirstChildElement("CenterId")->GetText());
				id >> m_center_id;	
			}
			if (element->FirstChildElement("Dof")) {
				m_hasDof=true;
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
			tinyxml2::XMLElement* xmlName = element->GetDocument()->NewElement("name");
			xmlName->SetText(name().c_str());
			element->InsertEndChild(xmlName);
			tinyxml2::XMLElement* xmlEntA = element->GetDocument()->NewElement("entityA");
			xmlEntA->SetText(m_entity_name1.c_str());
			element->InsertEndChild(xmlEntA);
			tinyxml2::XMLElement* xmlEntB = element->GetDocument()->NewElement("entityB");
			xmlEntB->SetText(m_entity_name2.c_str());
			element->InsertEndChild(xmlEntB);
			//if (m_hasFEjoint) {
			//	tinyxml2::XMLElement* xmlId;
			//	xmlId = element->GetDocument()->NewElement("jointId");
			//	xmlId->SetText( m_idjoint);
			//	element->InsertEndChild(xmlId);
			//}
			if (m_hasCenter) {
				tinyxml2::XMLElement* xmlId;
				xmlId = element->GetDocument()->NewElement("CenterId");
				xmlId->SetText( m_center_id);
				element->InsertEndChild(xmlId);
			}
			if (m_hasFrame) {
				tinyxml2::XMLElement* xmlId;
				xmlId = element->GetDocument()->NewElement("FrameId");
				xmlId->SetText( m_frame_id);
				element->InsertEndChild(xmlId);
			}
			if (m_hasDof) {
				tinyxml2::XMLElement* xmlDof;
				xmlDof = element->GetDocument()->NewElement("Dof");
				std::vector<bool> vdof;
				for (size_t n=0; n<6; n++)
					vdof.push_back( m_dof.at(n));
				serializeValue(xmlDof, vdof);
				element->InsertEndChild(xmlDof);
			}

		}


	}
}