#include "EntityJoint.h"

#include "xmlTools.h"

#include <sstream>

namespace piper {
	namespace hbm {

		EntityJoint::EntityJoint(): m_name("undefined")
		{}

		EntityJoint::EntityJoint(std::string const& name): m_name(name)
		{}

		EntityJoint::EntityJoint(tinyxml2::XMLElement* element): m_name("undefined")
		{
			parseXml(element);
		}

		std::string const& EntityJoint::name() const {
			return m_name;
		}



		void EntityJoint::setIdFrameMaster( const Id& id) {
			m_frame_master = id;
		}

		void EntityJoint::setIdFrameSlave( const Id& id) {
			m_frame_slave = id;
		}


		void EntityJoint::setDof( const std::array<bool,6> dof) {
			m_dof=dof;
		}

		void EntityJoint::setEntityMaster( const std::string& name) {
			m_entity_master=name;
		}

		void EntityJoint::setEntitySlave( const std::string& name) {
			m_entity_slave=name;
		}


		const Id& EntityJoint::getIdFrameMaster() const {
			return m_frame_master;
		}

		const Id& EntityJoint::getIdFrameSlave() const {
			return m_frame_slave;
		}

		const std::array<bool,6>& EntityJoint::getDof() const {
			return m_dof;
		}
			
		void EntityJoint::parseXml(tinyxml2::XMLElement* element)
		{
			m_name = element->FirstChildElement("name")->GetText();
			m_entity_master = element->FirstChildElement("entityMaster")->GetText();
			m_entity_slave = element->FirstChildElement("entitySlave")->GetText();
			std::stringstream idmaster(element->FirstChildElement("frameMaster")->GetText());
			idmaster >> m_frame_master;
			std::stringstream idslave(element->FirstChildElement("frameSlave")->GetText());
			idslave >> m_frame_slave;
			std::vector<bool> vdof;
			parseValue(vdof, element->FirstChildElement("Dof"));
			int n=0;
			for (std::vector<bool>::const_iterator it=vdof.begin(); it!=vdof.end(); ++it) {
				m_dof[n] = *it;
				n++;
			}
		}

		void EntityJoint::serializeXml(tinyxml2::XMLElement* element) const
		{
			tinyxml2::XMLElement* xmlName = element->GetDocument()->NewElement("name");
			xmlName->SetText(name().c_str());
			element->InsertEndChild(xmlName);
			tinyxml2::XMLElement* xmlEntA = element->GetDocument()->NewElement("entityMaster");
			xmlEntA->SetText(m_entity_master.c_str());
			element->InsertEndChild(xmlEntA);
			tinyxml2::XMLElement* xmlEntB = element->GetDocument()->NewElement("entitySlave");
			xmlEntB->SetText(m_entity_slave.c_str());
			element->InsertEndChild(xmlEntB);
			tinyxml2::XMLElement* xmlIdframeMaster;
			xmlIdframeMaster = element->GetDocument()->NewElement("frameMaster");
			xmlIdframeMaster->SetText( m_frame_master);
			element->InsertEndChild(xmlIdframeMaster);
			tinyxml2::XMLElement* xmlIdframeSlave;
			xmlIdframeSlave = element->GetDocument()->NewElement("frameSlave");
			xmlIdframeSlave->SetText( m_frame_slave);
			element->InsertEndChild(xmlIdframeSlave);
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