#include "Metadata.h"

#include <iostream>
#include <utility>

#include <tinyxml/tinyxml2.h>

namespace piper {
namespace hbm {

Metadata::Metadata() {}

Metadata::LandmarkCont const& Metadata::landmarks() const
{
    return m_landmarks;
}

Landmark& Metadata::getLandmark(std::string const& name)
{
    // TODO check existence
    return m_landmarks[name];
}

Metadata::EntityCont const& Metadata::entities() const
{
    return m_entities;
}

Entity& Metadata::getEntity(std::string const& name)
{
    return m_entities[name];
}

void Metadata::read(std::string file)
{
    tinyxml2::XMLDocument model;
    model.LoadFile(file.c_str());
    if (model.Error()) {
        std::cerr << "[FAILED] Load model file" << std::endl
                  << model.ErrorName() << std::endl
                  << model.GetErrorStr1() << std::endl
                  << model.GetErrorStr2() << std::endl;
        return;
    }

    tinyxml2::XMLElement* element;

    // Landmarks
    m_landmarks.clear();
    element = model.FirstChildElement("piper")->FirstChildElement("landmark");
    while(element!=NULL) {
        Landmark l;
        l.parseXml(element);
        std::pair<LandmarkCont::iterator,bool> ret = m_landmarks.insert(std::make_pair(l.name(),l));
        if (!ret.second)
            std::cerr << "[WARNING] Duplicated landmark ignored: " << l.name() << std::endl;
        element = element->NextSiblingElement("landmark");
    }

    // Entities
    m_entities.clear();
    element = model.FirstChildElement("piper")->FirstChildElement("entity");
    while(element!=NULL) {
        Entity e;
        e.parseXml(element);
        std::pair<EntityCont::iterator,bool> ret = m_entities.insert(std::make_pair(e.name(),e));
        if (!ret.second)
            std::cerr << "[WARNING] Duplicated entity ignored: " << e.name() << std::endl;
        element = element->NextSiblingElement("entity");
    }

}
}
}
