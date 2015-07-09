#include "EntityContact.h"

#include "xmlTools.h"

namespace piper {
namespace hbm {

void EntityContact::addEntity(std::string const& name)
{
    m_entities.insert(m_entities.end(), name);
}

void EntityContact::serializeXml(tinyxml2::XMLElement* element) const
{}

void EntityContact::parseXml(tinyxml2::XMLElement* element)
{}

}
}
