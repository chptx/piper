#include "Metadata.h"

#include <iostream>
#include <utility>

#include <tinyxml/tinyxml2.h>
#include <boost/filesystem.hpp>

namespace piper {
namespace hbm {

Metadata::Metadata() : m_sourceFormat(FE_FORMAT::UNDEFINED)
{}

std::string const& Metadata::modelPath() const
{
    return m_modelPath;
}

std::string Metadata::sourcePath() const
{
    return m_modelPath + "/" + m_source;
}

FE_FORMAT Metadata::sourceFormat() const
{
    return m_sourceFormat;
}

std::string Metadata::meshPath() const
{
    return m_modelPath + "/" + m_mesh;
}

bool Metadata::addEntity(Entity const& entity)
{
    std::pair<EntityCont::iterator,bool> ret = m_entities.insert(std::make_pair(entity.name(), entity));
    return ret.second;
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

void Metadata::read(std::string file)
{
    tinyxml2::XMLDocument model;
    model.LoadFile(file.c_str());
    if (model.Error()) {
        std::cerr << "[FAILED] Load model file: " << file << std::endl;
        if(model.ErrorName())    std::cerr << model.ErrorName() << std::endl;
        if(model.GetErrorStr1()) std::cerr << model.GetErrorStr1() << std::endl;
        if(model.GetErrorStr2()) std::cerr << model.GetErrorStr2() << std::endl;
        return;
    }


    tinyxml2::XMLElement* element;

    boost::filesystem::path modelFilePath(file);
    m_modelPath = modelFilePath.parent_path().string();

    // source
    element = model.FirstChildElement("piper")->FirstChildElement("source");
    m_source = element->GetText();
    m_sourceFormat = FE_FORMAT::UNDEFINED;
    for (size_t i = 0 ; i < size_t(FE_FORMAT::SIZE) ; ++i) {
        if (0 == FE_FORMAT_str[i].compare(element->Attribute("format"))) {
            m_sourceFormat = (FE_FORMAT)i;
            break;
        }
    }
    if (m_sourceFormat==FE_FORMAT::UNDEFINED) {
        std::cerr << "hbm::Metadata: unknown source format: " << element->Attribute("format") << std::endl;
        exit(EXIT_FAILURE);
    }

    // mesh
    element = model.FirstChildElement("piper")->FirstChildElement("mesh");
    m_mesh = element->GetText();

    // Landmarks
    m_landmarks.clear();
    element = model.FirstChildElement("piper")->FirstChildElement("landmark");
    while(element!=nullptr) {
        Landmark l;
        l.parseXml(element);
        std::pair<LandmarkCont::iterator,bool> ret = m_landmarks.insert(std::make_pair(l.name(),l));
        if (!ret.second)
            std::cerr << "[WARNING] Duplicated landmark ignored: " << l.name() << std::endl;
        element = element->NextSiblingElement("landmark");
    }

    // ControlPoints
    m_controlPoints.clear();
    element = model.FirstChildElement("piper")->FirstChildElement("controlPoint");
    while(element!=nullptr) {
        InteractionControlPoint c;
        c.parseXml(element);
        Id id;
        if(!c.id(id))
            std::cerr << "[ERROR] ControlPoint without id: " << std::endl; //TODO : generate ids for controlpoint with no ids
        else{
            std::pair<InteractionControlPointCont::iterator,bool> ret = m_controlPoints.insert(std::make_pair(id,c));
            if (!ret.second)
                std::cerr << "[WARNING] Duplicated controlPoints ignored: " << id << std::endl;
        }
        element = element->NextSiblingElement("controlPoint");

    }

    // Entities
    m_entities.clear();
    element = model.FirstChildElement("piper")->FirstChildElement("entity");
    while(element!=nullptr) {
        Entity e(element);
        if (!addEntity(e))
            std::cerr << "[WARNING] Duplicated entity ignored: " << e.name() << std::endl;
        element = element->NextSiblingElement("entity");
    }

}

void Metadata::write(std::string file)
{
    tinyxml2::XMLDocument model;
    tinyxml2::XMLElement* element;

    model.InsertEndChild(model.NewDeclaration());
    model.InsertEndChild(model.NewUnknown("DOCTYPE piper SYSTEM \"piper.dtd\""));

    tinyxml2::XMLElement* xmlPiper = model.NewElement("piper");
    model.InsertEndChild(xmlPiper);

    // source
    element = model.NewElement("source");
    element->SetAttribute("format", FE_FORMAT_str[(size_t)sourceFormat()].c_str());
    element->SetText(m_source.c_str());
    xmlPiper->InsertEndChild(element);

    //mesh
    element = model.NewElement("mesh");
    element->SetText(m_mesh.c_str());
    xmlPiper->InsertEndChild(element);

    // entities
    for (EntityCont::const_iterator it = m_entities.begin(); it!=m_entities.end(); ++it) {
        element = model.NewElement("entity");
        it->second.serializeXml(element);
        xmlPiper->InsertEndChild(element);
    }

     // landmarks
    for (LandmarkCont::const_iterator it = m_landmarks.begin(); it!=m_landmarks.end(); ++it) {
        element = model.NewElement("landmark");
        it->second.serializeXml(element);
        xmlPiper->InsertEndChild(element);
    }

    // controlpoints
    for (InteractionControlPointCont::const_iterator it = m_controlPoints.begin(); it!=m_controlPoints.end(); ++it) {
        element = model.NewElement("controlPoint");
        it->second.serializeXml(element);
        xmlPiper->InsertEndChild(element);
    }


    model.SaveFile(file.c_str());
    if (model.Error()) {
        std::cerr << "[FAILED] Save model file: " << file << std::endl;
        if(model.ErrorName())    std::cerr << model.ErrorName() << std::endl;
        if(model.GetErrorStr1()) std::cerr << model.GetErrorStr1() << std::endl;
        if(model.GetErrorStr2()) std::cerr << model.GetErrorStr2() << std::endl;
    }
}

}
}
