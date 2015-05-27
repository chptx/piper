#include "Group.h"

#include "FEModel.h"

#include <iostream>

using namespace std;
namespace piper { 
	namespace hbm {

		void GroupGroups::serializeXml(tinyxml2::XMLElement* element) const {
			tinyxml2::XMLElement* xmlName = element->GetDocument()->NewElement("name");
			xmlName->SetText(m_name.c_str());
			element->InsertEndChild(xmlName);
			tinyxml2::XMLElement* xmlGroupId;
			xmlGroupId = element->GetDocument()->NewElement("Id");
			xmlGroupId->SetText( m_id);
			element->InsertEndChild(xmlGroupId);
			tinyxml2::XMLElement* xmlIds;
			xmlIds = element->GetDocument()->NewElement("Content");
			serializeIds(xmlIds, m_def);
			element->InsertEndChild(xmlIds);
		}

		void GroupGroups::parseXml(tinyxml2::XMLElement* element) {
			parseIds(m_def, element->FirstChildElement("Content"));
			std::stringstream ids(element->FirstChildElement("Id")->GetText());
			ids >> m_id;
			m_name = element->FirstChildElement("name")->GetText();
		}

	}
}
