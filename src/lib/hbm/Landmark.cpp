#include "Landmark.h"

namespace piper {
namespace hbm {

Landmark::Landmark() {}

std::string const& Landmark::name() const
{
    return m_name;
}

void Landmark::parseXml(tinyxml2::XMLElement* landmark)
{
    m_name = landmark->FirstChildElement("name")->GetText();
}

}
}

