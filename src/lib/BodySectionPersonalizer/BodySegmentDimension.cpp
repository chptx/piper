#include "BodySegmentDimension.h"

#include "anatomyDB/query.h"


using namespace piper;

BodySegment::BodySegment(std::string const& name)
    : m_name(name) {}

BodySegment::BodySegment(tinyxml2::XMLElement* element)
{
    parseXml(element);
}

BodySegment::~BodySegment() {}


std::string const& BodySegment::name() const
{
    return m_name;
}

void BodySegment::setName(std::string const& newname) {
    m_name = newname;
}

void BodySegment::addProxLandmarks(std::string const& name) {
    m_prox_axis.push_back(name);
    std::sort(m_prox_axis.begin(), m_prox_axis.end());
    auto it = std::unique(m_prox_axis.begin(), m_prox_axis.end());
    m_prox_axis.erase(it, m_prox_axis.end());
}

void BodySegment::removeProxLandmarks(std::string const& name) {
    m_prox_axis.erase(std::remove(m_prox_axis.begin(), m_prox_axis.end(), name), m_prox_axis.end());
}

void BodySegment::addDistLandmarks(std::string const& name) {
    m_dist_axis.push_back(name);
    std::sort(m_dist_axis.begin(), m_dist_axis.end());
    auto it = std::unique(m_dist_axis.begin(), m_dist_axis.end());
    m_dist_axis.erase(it, m_dist_axis.end());
}

void BodySegment::removeDistLandmarks(std::string const& name) {
    m_dist_axis.erase(std::remove(m_dist_axis.begin(), m_dist_axis.end(), name), m_dist_axis.end());
}

hbm::Coord BodySegment::getDistCenterCoord(piper::hbm::HumanBodyModel* model) const {
    hbm::Coord center;
    Eigen::Matrix3Xd mat;
    mat.resize(3, m_dist_axis.size());
    if (m_dist_axis.size() > 0) {
        for (size_t n = 0; n < m_dist_axis.size(); ++n)
            mat.col(n) = model->metadata().landmark(m_dist_axis[n]).position(model->fem());
        center = mat.rowwise().sum().array() / m_dist_axis.size();
        return center;
    }
    else
        return hbm::Coord(0, 0, 0);
}

hbm::Coord BodySegment::getProxCenterCoord(piper::hbm::HumanBodyModel* model) const {
    hbm::Coord center;
    Eigen::Matrix3Xd mat;
    mat.resize(3, m_prox_axis.size());
    if (m_dist_axis.size() > 0) {
        for (size_t n = 0; n < m_prox_axis.size(); ++n)
            mat.col(n) = model->metadata().landmark(m_prox_axis[n]).position(model->fem());
        center = mat.rowwise().sum().array() / m_prox_axis.size();
        return center;
    }
    else
        return hbm::Coord(0, 0, 0);
}

void BodySegment::serialize(tinyxml2::XMLElement* parentElement) const {
    tinyxml2::XMLElement* xmlSeg = parentElement->GetDocument()->NewElement("segment");
    xmlSeg->SetAttribute("name", m_name.c_str());
    parentElement->InsertEndChild(xmlSeg);
    //segment
    if (!m_prox_axis.empty() || !m_dist_axis.empty()){
        tinyxml2::XMLElement* xmlsegprox = parentElement->GetDocument()->NewElement("proximalLandmark");
        hbm::serializeValueCont(xmlsegprox, m_prox_axis);
        xmlSeg->InsertEndChild(xmlsegprox);
        tinyxml2::XMLElement* xmlsegdixt = parentElement->GetDocument()->NewElement("distalLandmark");
        hbm::serializeValueCont(xmlsegdixt, m_dist_axis);
        xmlSeg->InsertEndChild(xmlsegdixt);
    }
}


void BodySegment::parseXml(tinyxml2::XMLElement* element)
{
    m_name = element->Attribute("name");
    hbm::parseValueCont(m_prox_axis, element->FirstChildElement("proximalLandmark"));
    hbm::parseValueCont(m_dist_axis, element->FirstChildElement("distalLandmark"));
}

void BodySegment::checkmetadata(piper::hbm::HumanBodyModel const * const model) {
    // landmarks
    std::vector<std::string> m_dist_axis_old = m_dist_axis;
    m_dist_axis.clear();
    for (auto const& landmark : m_dist_axis_old) {
        std::vector<std::string> syn;
        if (anatomydb::isLandmark(landmark))
            syn = anatomydb::getSynonymList(landmark);
        else
            syn.push_back(landmark);
        for (auto const& cur : syn) {
            if (model->metadata().hasLandmark(cur)) {
                m_dist_axis.push_back(cur);
                break;
            }
            std::stringstream str;
            str << "[FAILED] Definition of Body section: " << std::endl;
            str << "For Body section " << m_name << ": Landmark " << cur << " or synonym is not defined." << endl;
            throw std::runtime_error(str.str().c_str());
            return;
        }
    }
    std::vector<std::string> m_prox_axis_old = m_prox_axis;
    m_prox_axis.clear();
    for (auto const& landmark : m_prox_axis_old) {
        std::vector<std::string> syn;
        if (anatomydb::isLandmark(landmark))
            syn = anatomydb::getSynonymList(landmark);
        else
            syn.push_back(landmark);
        for (auto const& cur : syn) {
            if (model->metadata().hasLandmark(cur)) {
                m_prox_axis.push_back(cur);
                break;
            }
            std::stringstream str;
            str << "[FAILED] Definition of Body section: " << std::endl;
            str << "For Body section " << m_name << ": Landmark " << cur << " or synonym is not defined." << endl;
            throw std::runtime_error(str.str().c_str());
            return;
        }
    }
}