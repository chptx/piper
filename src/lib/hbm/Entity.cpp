#include "Entity.h"

#include "xmlTools.h"

namespace piper {
namespace hbm {

Entity::Entity(std::string const& name)
    : m_name(name)
{}

Entity::Entity(tinyxml2::XMLElement* element)
{
    parseXml(element);
}

std::string const& Entity::name() const
{
    return m_name;
}

void Entity::parseXml(tinyxml2::XMLElement* element)
{
    m_name = element->FirstChildElement("name")->GetText();

    parseIds(this->groupElement1D, element->FirstChildElement("groupElement1D"));
    parseIds(this->groupElement2D, element->FirstChildElement("groupElement2D"));
    parseIds(this->groupElement3D, element->FirstChildElement("groupElement3D"));

}

}
}

