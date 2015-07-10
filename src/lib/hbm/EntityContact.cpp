#include "EntityContact.h"

#include "xmlTools.h"

namespace piper {
namespace hbm {

EntityContact::EntityContact(): m_keepThickness( false), m_type(Type::NOTYPE)
{}

EntityContact::EntityContact(tinyxml2::XMLElement* element)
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


void EntityContact::serializeXml(tinyxml2::XMLElement* element) const
{}

void EntityContact::parseXml(tinyxml2::XMLElement* element)
{}

}
}
