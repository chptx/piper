#include "AnthropoModel.h"

#include "version.h"
#include "hbm/HumanBodyModel.h"

using namespace piper::anthropometricmodel;

AnthropoModel::AnthropoModel(piper::hbm::HumanBodyModel* hbmref)
    : m_hbm(hbmref)
    , m_optionscaling(OptionScaleSkeleton::NONE)
    , m_targetHeight(0.0)
    , m_controlpointset("")
{}

void AnthropoModel::setModel(piper::hbm::HumanBodyModel* hbmref) {
    m_hbm = hbmref;
    //init();
}

void AnthropoModel::serialize(tinyxml2::XMLElement* element) const {
    tinyxml2::XMLElement* xmlAnthropoModel = element->GetDocument()->NewElement("anthropometricModel");
    element->InsertEndChild(xmlAnthropoModel);

    for (auto const& component : m_bodysegment)
        AnthropoComponentSerializeXml(component.second, xmlAnthropoModel);
    for (auto const& component : m_bodysection)
        AnthropoComponentSerializeXml(component.second, xmlAnthropoModel);
    for (auto const& component : m_bodydimension)
        AnthropoComponentSerializeXml(component.second, xmlAnthropoModel);
}

void AnthropoModel::parseXml(tinyxml2::XMLElement* parentElement, AnthropoModel& anthropomodel) {
    clearAnthropoModel();
    if (parentElement->FirstChildElement("anthropometricModel")==nullptr)
        return;

    const tinyxml2::XMLElement* xmlAnthropoComponent = parentElement->FirstChildElement("anthropometricModel")->FirstChildElement("anthropoComponent");
    while (xmlAnthropoComponent != nullptr) {
        std::string type = xmlAnthropoComponent->Attribute("type");
        std::string name = xmlAnthropoComponent->FirstChildElement("name")->GetText();
        AbstractAnthropoComponent *component = addAnthropoComponent(type, name);
        component->parseXml(xmlAnthropoComponent, anthropomodel);
        xmlAnthropoComponent = xmlAnthropoComponent->NextSiblingElement("anthropoComponent");
    }
    std::stringstream ss;
    ss << "Error while importing Anthropometric Model file: " << std::endl;
    bool spyerror = false;
    //check if segment n bodysection are really defined
    if (m_bodysection.size() > 0) {
        std::map<std::string, std::string> errorsegment;
        for (auto const& cur : m_bodysection) {
            if (m_bodysegment.find(cur.second.bodySegment()) == m_bodysegment.end())
                errorsegment[cur.first] = cur.second.bodySegment();
        }
        if (errorsegment.size() > 0) {
            spyerror = true;
            for (auto const& cur : errorsegment) {
                ss << "Body Segment " << cur.second << "in Body Section " << cur.first << " is not defined." << std::endl;
            }
        }
    }

    // check if body dimensions refer to existing anthropo component 
    if (m_bodydimension.size() > 0) {
        std::map<std::string, std::vector<std::string>> missingcomp;
        std::map<std::string, std::vector<std::string>> wrongtype;
        std::map<std::string, std::string> missingrefcomp;
        for (auto const& cur : m_bodydimension) {
            std::map<std::string, double> const& comp = cur.second.getAnthropoComponent();
            std::string compref = cur.second.getReferenceAnthropoComponent();
            AnthropoDimensionType type = cur.second.getType();
            if (m_bodysection.find(compref) == m_bodysection.end() &&
                m_bodysegment.find(compref) == m_bodysegment.end())
                missingrefcomp[cur.first] = compref;
            if ((type == AnthropoDimensionType::SEGMENT_LENGTH || type == AnthropoDimensionType::SEGMENT_LENGTHMULTI)
                && m_bodysection.find(compref) != m_bodysection.end())
                wrongtype[cur.first].push_back(compref);
            else if ((type != AnthropoDimensionType::SEGMENT_LENGTH && type != AnthropoDimensionType::SEGMENT_LENGTHMULTI)
                && m_bodysegment.find(compref) != m_bodysegment.end())
                wrongtype[cur.first].push_back(compref);
            if (comp.size() > 0) {
                for (auto const& curcomp : comp) {
                    if (m_bodysection.find(curcomp.first) == m_bodysection.end() &&
                        m_bodysegment.find(curcomp.first) == m_bodysegment.end())
                        missingcomp[cur.first].push_back(curcomp.first);
                    if ((type == AnthropoDimensionType::SEGMENT_LENGTH || type == AnthropoDimensionType::SEGMENT_LENGTHMULTI) && 
                        m_bodysection.find(compref) != m_bodysection.end())
                        wrongtype[cur.first].push_back(curcomp.first);
                    else if ((type != AnthropoDimensionType::SEGMENT_LENGTH && type != AnthropoDimensionType::SEGMENT_LENGTHMULTI) && 
                        m_bodysegment.find(compref) != m_bodysegment.end())
                        wrongtype[cur.first].push_back(curcomp.first);
                }
            }
        }
        if (wrongtype.size() > 0) {
            spyerror = true;
            for (auto const& cur : wrongtype) {
                for (auto const& curcomp : cur.second)
                    ss << "Type of Anthropometric component " << curcomp << "is not compatible with type of " << cur.first << " body dimensions." << std::endl;
            }
        }
        if (missingrefcomp.size() > 0) {
            spyerror = true;
            for (auto const& cur : missingrefcomp) {
                ss << "Anthropometric component " << cur.second  << "is body dimension " << cur.first << " is not defined" << std::endl;
            }
        }
        if (missingcomp.size() > 0) {
            spyerror = true;
            for (auto const& cur : missingcomp) {
                for (auto const& curcomp : cur.second)
                    ss << "Anthropometric component " << curcomp << "is body dimension " << cur.first << " is not defined" << std::endl;
            }
        }
    }
    if (spyerror) {
        clearAnthropoModel();
        throw std::runtime_error(ss.str());
    }
}

void AnthropoModel::write(std::string const& file) {
    // build tinyxml document
    tinyxml2::XMLDocument xmlDocument;

    xmlDocument.InsertEndChild(xmlDocument.NewDeclaration());
    //    model.InsertEndChild(model.NewUnknown("DOCTYPE piper SYSTEM \"target.dtd\""));

    tinyxml2::XMLElement* xmlTarget = xmlDocument.NewElement("piper-anthropometricModel");
    std::ostringstream version;
    version << PIPER_VERSION_MAJOR << "." << PIPER_VERSION_MINOR << "." << PIPER_VERSION_PATCH;
    xmlTarget->SetAttribute("version", version.str().c_str());
    xmlDocument.InsertEndChild(xmlTarget);

    serialize(xmlDocument.RootElement());

    // write tinyxml document
    xmlDocument.SaveFile(file.c_str());
    if (xmlDocument.Error()) {
        std::stringstream ss;
        ss << "Error while saving Anthropometric Model file: " << file << std::endl;
        if (xmlDocument.ErrorName())    ss << xmlDocument.ErrorName() << std::endl;
        if (xmlDocument.GetErrorStr1()) ss << xmlDocument.GetErrorStr1() << std::endl;
        if (xmlDocument.GetErrorStr2()) ss << xmlDocument.GetErrorStr2() << std::endl;
        throw std::runtime_error(ss.str());
    }
}

void AnthropoModel::read(std::string const& file) {
    clearAnthropoModel();
    tinyxml2::XMLDocument model;
    model.LoadFile(file.c_str());
    if (model.Error()) {
        std::stringstream str;
        str << "Failed to load Anthropometric Model file: " << file << std::endl;
        if (model.ErrorName())	    str << model.ErrorName() << std::endl;
        if (model.GetErrorStr1())	str << model.GetErrorStr1() << std::endl;
        if (model.GetErrorStr2())	str << model.GetErrorStr2() << std::endl;
        throw std::runtime_error(str.str().c_str());
    }
    parseXml(model.RootElement(), *this);


}

void AnthropoModel::check() {
    if (m_hbm != nullptr) {
        // for each section & segment, check metadata
        for (auto & cur : m_bodysection)
            cur.second.checkmetadata(m_hbm);
        for (auto & cur : m_bodysegment)
            cur.second.checkmetadata(m_hbm);
        for (auto & cur : m_bodydimension)
            cur.second.checkmetadata(m_hbm);
    }
}

AbstractAnthropoComponent * AnthropoModel::addAnthropoComponent(std::string const& type, std::string const& name) {
    if (0 == type.compare(AnthropoBodySegment::type())) {
        m_bodysegment.insert(std::pair<std::string, AnthropoBodySegment>(name, AnthropoBodySegment()));
        return &m_bodysegment[name];
    }
    else if (0 == type.compare(AnthropoBodySection::type())) {
        m_bodysection.insert(std::pair<std::string, AnthropoBodySection>(name, AnthropoBodySection()));
        return &m_bodysection[name];
    }
    else if (0 == type.compare(AnthropoBodyDimension::type())) {
        m_bodydimension.insert(std::pair<std::string, AnthropoBodyDimension>(name, AnthropoBodyDimension()));
        return &m_bodydimension[name];
    }
    else
        return nullptr;
}

void AnthropoModel::clearAnthropoModel() {
    m_bodysection.clear();
    m_bodysegment.clear();
    m_bodydimension.clear();
}

std::vector<std::string> AnthropoModel::listAnthropoBodySegment() const {
    std::vector<std::string> list;
    for (auto const& cur : m_bodysegment)
        list.push_back(cur.first);
    return list;
}

bool AnthropoModel::hasAnthropoBodySegment(std::string const& name) const {
    return (m_bodysegment.find(name) != m_bodysegment.end());
}

AnthropoBodySegment& AnthropoModel::getAnthropoBodySegment(std::string const& name) {
    if (m_bodysegment.find(name) != m_bodysegment.end())
        return m_bodysegment.at(name);
    else
        throw std::runtime_error("Unknown body segment: " + name);
}

AnthropoBodySegment const& AnthropoModel::getAnthropoBodySegment(std::string const& name) const {
    if (m_bodysegment.find(name) != m_bodysegment.end())
        return m_bodysegment.at(name);
    else
        throw std::runtime_error("Unknown body segment: " + name);
}


std::vector<std::string> AnthropoModel::listAnthropoBodySection() const {
    std::vector<std::string> list;
    for (auto const& cur : m_bodysection)
        list.push_back(cur.first);
    return list;
}

bool AnthropoModel::hasAnthropoBodySection(std::string const& name) const {
    return (m_bodysection.find(name) != m_bodysection.end());
}


AnthropoBodySection& AnthropoModel::getAnthropoBodySection(std::string const& name) {
    if (m_bodysection.find(name) != m_bodysection.end())
        return m_bodysection.at(name);
    else
        throw std::runtime_error("Unknown body section: " + name);
}


AnthropoBodySection const& AnthropoModel::getAnthropoBodySection(std::string const& name) const {
    if (m_bodysection.find(name) != m_bodysection.end())
        return m_bodysection.at(name);
    else
        throw std::runtime_error("Unknown body section: " + name);
}


std::vector<std::string> AnthropoModel::listAnthropoBodyDimension() const {
    std::vector<std::string> list;
    for (auto const& cur : m_bodydimension)
        list.push_back(cur.first);
    return list;
}
bool AnthropoModel::hasAnthropoBodyDimension(std::string const& name) const {
    return (m_bodydimension.find(name) != m_bodydimension.end());
}


AnthropoBodyDimension& AnthropoModel::getAnthropoBodyDimension(std::string const& name) {
    if (m_bodydimension.find(name) != m_bodydimension.end())
        return m_bodydimension.at(name);
    else
        throw std::runtime_error("Unknown body section: " + name);
}


AnthropoBodyDimension const& AnthropoModel::getAnthropoBodyDimension(std::string const& name) const {
    if (m_bodydimension.find(name) != m_bodydimension.end())
        return m_bodydimension.at(name);
    else
        throw std::runtime_error("Unknown body section: " + name);
}

bool AnthropoModel::isSegmentDimensionType(AnthropoDimensionType const& type) {
    std::string type_str = AnthropoDimensionType_str[(unsigned int)type];
    if (type_str.substr(0, 7) == "SECTION")
        return false;
    return true;
}


double AnthropoModel::getDimensionValue( std::string const& dimname) {
    std::string const& refcomp = getAnthropoBodyDimension(dimname).getReferenceAnthropoComponent();
    if (isSegmentDimensionType(getAnthropoBodyDimension(dimname).getType()))
        return getAnthropoBodySegment(refcomp).getValue(m_hbm, getAnthropoBodyDimension(dimname).getType());
    else {
        return getAnthropoBodySection(refcomp).getValue(m_hbm, getAnthropoBodyDimension(dimname).getType());
    }
}

vtkSmartPointer<vtkCutter>& AnthropoModel::getBodySectioncontour( std::string const& sectname) {
    return getAnthropoBodySection(sectname).getVTKsection(m_hbm);
}

void AnthropoModel::setOptionScaleSkeleton(OptionScaleSkeleton const& option) {
    m_optionscaling = option;
    //check again to see if height metadata is defined
    if (m_optionscaling != OptionScaleSkeleton::NONE)
        if (m_hbm->metadata().anthropometry().height.value() == 0.0)
            m_optionscaling = OptionScaleSkeleton::NONE;
    computeTargetsComponent();
}

OptionScaleSkeleton const& AnthropoModel::getOptionScaleSkeleton() const {
    return m_optionscaling;
}

void AnthropoModel::setTargetHeight(double const& value) {
    m_targetHeight = value;
}
 
double const& AnthropoModel::getTargetHeight() const {
    return m_targetHeight;
}

void AnthropoModel::newAnthropoComponent(AnthropoComponentType const& comptype, std::string const& compname) {
    switch (comptype) {
    case AnthropoComponentType::SEGMENT: {
        m_bodysegment[compname] = AnthropoBodySegment();
        m_bodysegment[compname].setName(compname);
        break;
    }
    case AnthropoComponentType::SECTION: {
        m_bodysection[compname] = AnthropoBodySection();
        m_bodysection[compname].setName(compname);
        break;
    }
    default: { //AnthropoComponentType::DIMENSION
        m_bodydimension[compname] = AnthropoBodyDimension();
        m_bodydimension[compname].setName(compname);
        break;
    }
    }
}

void AnthropoModel::deleteAnthropoComponent(AnthropoComponentType const& comptype, std::string const& compname) {
    switch (comptype) {
    case AnthropoComponentType::SEGMENT: {
        if (m_bodysegment.find(compname) != m_bodysegment.end()) {
            // update body section
            for (auto & cur : m_bodysection) {
                if (cur.second.bodySegment() == compname) {
                    cur.second.setBodySegment(nullptr);
                }
            }
            m_bodysegment.erase(compname);
        }
        break;
    }
    case AnthropoComponentType::SECTION: {
        if (m_bodysection.find(compname) != m_bodysection.end()) {
            m_bodysection.erase(compname);
        }
        for (auto & cur : m_bodydimension)
            cur.second.removeAnthropoComponent(compname);
        break;
    }
    default: { //AnthropoComponentType::DIMENSION
        if (m_bodydimension.find(compname) != m_bodydimension.end()) {
            m_bodydimension.erase(compname);
        }
        break;
    }

    }
}

void AnthropoModel::renameAnthropoComponent(AnthropoComponentType const& comptype, std::string const& oldname, std::string const& newname) {
    switch (comptype) {
    case AnthropoComponentType::SEGMENT: {
        if (m_bodysegment.find(newname) != m_bodysegment.end())
            break;
        if (m_bodysegment.find(oldname) == m_bodysegment.end())
            break;
        else {
            // rename body segment
            newAnthropoComponent(AnthropoComponentType::SEGMENT, newname);
            m_bodysegment.at(newname) = m_bodysegment.at(oldname);
            m_bodysegment.at(newname).setName(newname);
            // update body section
            for (auto & cur : m_bodysection)
                if (cur.second.bodySegment() == oldname)
                    cur.second.setBodySegment(&m_bodysegment.at(newname));
            //update bodydim
            for (auto & cur : m_bodydimension) {
                if (cur.second.getReferenceAnthropoComponent() == oldname) {
                    if (isSegmentDimensionType(cur.second.getType()))
                        cur.second.setReferenceAnthropoComponent(&m_bodysegment.at(newname));
                    else
                        cur.second.setReferenceAnthropoComponent(&m_bodysection.at(newname));
                }
                std::map<std::string, double> cursections = cur.second.getAnthropoComponent();
                if (cursections.find(oldname) != cursections.end()) {
                    cur.second.removeAnthropoComponent(oldname);
                    cur.second.setAnthropoComponent(newname, cursections[oldname]);
                }
            }
            //erase old one
            m_bodysegment.erase(oldname);
        }
        break;
    }
    case AnthropoComponentType::SECTION: {
        if (m_bodysection.find(newname) != m_bodysection.end())
            break;
        if (m_bodysection.find(oldname) == m_bodysection.end())
            break;
        else {
            // rename body section
            newAnthropoComponent(AnthropoComponentType::SECTION, newname);
            m_bodysection.at(newname) = m_bodysection.at(oldname);
            m_bodysection.at(newname).setName(newname);
            // update body section dim
            for (auto & cur : m_bodydimension) {
                if (cur.second.getReferenceAnthropoComponent() == oldname) {
                    if (isSegmentDimensionType(cur.second.getType()))
                        cur.second.setReferenceAnthropoComponent(&m_bodysegment.at(newname));
                    else
                        cur.second.setReferenceAnthropoComponent(&m_bodysection.at(newname));
                }
                std::map<std::string, double> cursections = cur.second.getAnthropoComponent();
                if (cursections.find(oldname) != cursections.end()) {
                    cur.second.removeAnthropoComponent(oldname);
                    cur.second.setAnthropoComponent(newname, cursections[oldname]);
                }
            }
            //erase old one
            m_bodysection.erase(oldname);
        }
        break;
    }
    default: { //AnthropoComponentType::DIMENSION
        if (m_bodydimension.find(newname) != m_bodydimension.end())
             break;
        if (m_bodydimension.find(oldname) == m_bodydimension.end())
            break;
        else {
            newAnthropoComponent(AnthropoComponentType::SECTION, newname);
            m_bodydimension[newname] = m_bodydimension[oldname];
            m_bodydimension[newname].setName(newname);
            m_bodydimension.erase(oldname);
        }
        break;
    }

    }
}

std::string const& AnthropoModel::getHeightcontrolPointSet() const {
    return m_controlpointset;
}

void AnthropoModel::setHeightcontrolPoints(std::string const& name) {
    if (m_hbm->metadata().hasInteractionControlPoint(name))
        m_controlpointset = name;
    else
        m_controlpointset = "";
    defineHeightcontrolPoints();
}

void AnthropoModel::defineHeightcontrolPoints() {
    m_controlpointsHeight_source.clear();
    if (m_hbm->metadata().hasInteractionControlPoint(m_controlpointset)) {
        m_hbm->metadata().interactionControlPoint(m_controlpointset).getCoordControlPoint(m_hbm->fem(), m_controlpointsHeight_source);
        m_controlpointsHeight_target = m_controlpointsHeight_source;
    }
    else {
        m_controlpointsHeight_source.clear();
        m_controlpointsHeight_target.clear();
    }
}
