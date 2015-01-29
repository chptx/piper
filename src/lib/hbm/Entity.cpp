#include "Entity.h"

namespace piper {
namespace hbm {

Entity::Entity() {}

std::string const& Entity::name() const
{
    return m_name;
}

void Entity::parseXml(tinyxml2::XMLElement* element)
{
    m_name = element->FirstChildElement("name")->GetText();
}

}
}

