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

}
}
}
