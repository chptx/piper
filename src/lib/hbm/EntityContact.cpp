#include "EntityContact.h"

#include <iostream>

#include "xmlTools.h"

namespace piper {
namespace hbm {

EntityContact::EntityContact()
    : BaseMetadata()
    , m_keepThickness(false)
    , m_type(Type::NOTYPE)
    , m_group1(hbm::ID_UNDEFINED)
    , m_group2(hbm::ID_UNDEFINED)
{}

EntityContact::EntityContact(std::string const& name)
    : BaseMetadata(name)
    , m_keepThickness(false)
    , m_type(Type::NOTYPE)
    , m_group1(hbm::ID_UNDEFINED)
    , m_group2(hbm::ID_UNDEFINED)
{}

EntityContact::EntityContact(tinyxml2::XMLElement* element)
    : BaseMetadata()
    , m_keepThickness(false)
    , m_type(Type::NOTYPE)
    , m_group1(hbm::ID_UNDEFINED)
    , m_group2(hbm::ID_UNDEFINED)
{
parseXml(element);
}

void EntityContact::setEntity2(std::string const& name, const Id& id) {
	m_entity2=name;
	m_group2=id;
}

void EntityContact::setEntity1(std::string const& name, const Id& id) {
	m_entity1=name;
	m_group1=id;
}

void EntityContact::setType(const std::string& type) {
	std::string typelower( type);
	std::transform(typelower.begin(), typelower.end(), typelower.begin(), ::tolower);
	if(!typelower.compare("notype")){
		m_type=Type::NOTYPE;
	}
	else if(!typelower.compare("attached")){
		m_type=Type::ATTACHED;
	}
	else if(!typelower.compare("sliding")){
		m_type=Type::SLIDING;
	}
}

void EntityContact::serializeXml(tinyxml2::XMLElement* element) const
{
    BaseMetadata::serializeXml(element);
	tinyxml2::XMLElement* xmlType;
	xmlType = element->GetDocument()->NewElement("type");
	std::string typstr  =  EntityContactType_str[(unsigned int) type()] ;
	xmlType->SetText( typstr.c_str());
	element->InsertEndChild(xmlType);
	tinyxml2::XMLElement* xmlEntity1 = element->GetDocument()->NewElement("entity1");
	xmlEntity1->SetText(m_entity1.c_str());
	element->InsertEndChild(xmlEntity1);
	tinyxml2::XMLElement* xmlEntity2 = element->GetDocument()->NewElement("entity2");
	xmlEntity2->SetText(m_entity2.c_str());
	element->InsertEndChild(xmlEntity2);
    if (hbm::ID_UNDEFINED != m_group1) {
        tinyxml2::XMLElement* xmlId1;
        xmlId1 = element->GetDocument()->NewElement("groupId1");
        xmlId1->SetText( m_group1);
        element->InsertEndChild(xmlId1);
    }
    if (hbm::ID_UNDEFINED != m_group2) {
        tinyxml2::XMLElement* xmlId2;
        xmlId2 = element->GetDocument()->NewElement("groupId2");
        xmlId2->SetText( m_group2);
        element->InsertEndChild(xmlId2);
    }
	tinyxml2::XMLElement* xmlkt;
	xmlkt = element->GetDocument()->NewElement("keepThickness");
	xmlkt->SetText( m_keepThickness);
	element->InsertEndChild(xmlkt);
	if (!m_keepThickness) {
		tinyxml2::XMLElement* xmlthick;
		xmlthick = element->GetDocument()->NewElement("thickness");
		xmlthick->SetText( m_thickness);
		element->InsertEndChild(xmlthick);
	}
}

void EntityContact::parseXml(tinyxml2::XMLElement* element)
{
    BaseMetadata::parseXml(element);

    setType( element->FirstChildElement("type")->GetText());
	m_entity1 = element->FirstChildElement("entity1")->GetText();
	m_entity2 = element->FirstChildElement("entity2")->GetText();
    if (element->FirstChildElement("groupId1"))
        element->FirstChildElement("groupId1")->QueryUnsignedText(&m_group1);
    if (element->FirstChildElement("groupId2"))
        element->FirstChildElement("groupId2")->QueryUnsignedText(&m_group2);

	if (element->FirstChildElement("thickness"))
		element->FirstChildElement("thickness")->QueryDoubleText(&m_thickness);
    if (element->FirstChildElement("keepThickness"))
        element->FirstChildElement("keepThickness")->QueryBoolText(&m_keepThickness);
}

}
}
