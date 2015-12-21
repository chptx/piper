#include "Group.h"

#include "FEModel.h"

#include <iostream>

using namespace std;
namespace piper { 
	namespace hbm {

		GroupNode::GroupNode(): Group<Node, GroupId>() {}

		GroupNode::GroupNode(tinyxml2::XMLElement* element): Group<Node, GroupId>( element) {}

		GroupNode::GroupNode(const Id& nid): Group< Node, GroupId>( nid) {};

		GroupElements1D::GroupElements1D(): Group<Element1D, GroupId>() {}

		GroupElements1D::GroupElements1D(tinyxml2::XMLElement* element): Group<Element1D, GroupId>( element) {}

		GroupElements1D::GroupElements1D(const Id& nid): Group< Element1D, GroupId>( nid) {};

		GroupElements2D::GroupElements2D(): Group<Element2D, GroupId>() {}

		GroupElements2D::GroupElements2D(tinyxml2::XMLElement* element): Group<Element2D, GroupId>( element) {}

		GroupElements2D::GroupElements2D(const Id& nid): Group< Element2D, GroupId>( nid) {};	
		
		GroupElements3D::GroupElements3D(): Group<Element3D, GroupId>() {}

		GroupElements3D::GroupElements3D(tinyxml2::XMLElement* element): Group<Element3D, GroupId>( element) {}

		GroupElements3D::GroupElements3D(const Id& nid): Group< Element3D, GroupId>( nid) {};	

		GroupGroups::GroupGroups(): MeshComponentIdName<SId, GroupId>() {}

		GroupGroups::GroupGroups(tinyxml2::XMLElement* element): MeshComponentIdName<SId, GroupId>( true) {parseXml( element);}

		GroupGroups::GroupGroups(const Id& nid): MeshComponentIdName<SId, GroupId>( nid) {};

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
