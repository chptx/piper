#include "Metadata.h"

#include <iostream>
#include <utility>

#include <tinyxml/tinyxml2.h>
#include <boost/filesystem.hpp>

namespace piper {
namespace hbm {

Metadata::Metadata() : m_sourceFormat(FE_FORMAT::UNDEFINED)
{}

std::string const& Metadata::source() const
{
    return m_source;
}

FE_FORMAT Metadata::sourceFormat() const
{
    return m_sourceFormat;
}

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
        std::cerr << "[FAILED] Load model file" << std::endl;
        if(model.ErrorName())    std::cerr<< model.ErrorName() << std::endl;
        if(model.GetErrorStr1()) std::cerr << model.GetErrorStr1() << std::endl;
        if(model.GetErrorStr2()) std::cerr << model.GetErrorStr2() << std::endl;
        return;
    }

    tinyxml2::XMLElement* element;

    // source
    boost::filesystem::path modelFilePath(file);

    m_source = modelFilePath.parent_path().string() + "/" + model.FirstChildElement("piper")->FirstChildElement("source")->GetText();
    m_sourceFormat = FE_FORMAT::UNDEFINED;

    for (size_t i = 0 ; i < size_t(FE_FORMAT::SIZE) ; ++i) {
        if (0 == FE_FORMAT_str[i].compare(model.FirstChildElement("piper")->FirstChildElement("source")->Attribute("format"))) {
            m_sourceFormat = (FE_FORMAT)i;
            break;
        }
    }
    if (m_sourceFormat==FE_FORMAT::UNDEFINED) {
        std::cerr << "hbm::Metadata: unknown source format: " << model.FirstChildElement("piper")->FirstChildElement("source")->Attribute("format") << std::endl;
        exit(EXIT_FAILURE);
    }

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
