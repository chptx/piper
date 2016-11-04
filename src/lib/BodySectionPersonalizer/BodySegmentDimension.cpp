#include "BodySegmentDimension.h"

#include "anatomyDB/query.h"
#include "anatomyDB/types.h"


using namespace piper::bodypersonalizer;

BodySegment::BodySegment(std::string const& name)
    : m_name(name)
    , m_targetvalue(-1) {}

BodySegment::BodySegment(tinyxml2::XMLElement* element)
    : m_name("undefined")
    , m_targetvalue(-1)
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
    m_proxlandmark.push_back(name);
    std::sort(m_proxlandmark.begin(), m_proxlandmark.end());
    auto it = std::unique(m_proxlandmark.begin(), m_proxlandmark.end());
    m_proxlandmark.erase(it, m_proxlandmark.end());
}

void BodySegment::removeProxLandmarks(std::string const& name) {
    m_proxlandmark.erase(std::remove(m_proxlandmark.begin(), m_proxlandmark.end(), name), m_proxlandmark.end());
}

void BodySegment::addDistLandmarks(std::string const& name) {
    m_distlandmark.push_back(name);
    std::sort(m_distlandmark.begin(), m_distlandmark.end());
    auto it = std::unique(m_distlandmark.begin(), m_distlandmark.end());
    m_distlandmark.erase(it, m_distlandmark.end());
}

void BodySegment::removeDistLandmarks(std::string const& name) {
    m_distlandmark.erase(std::remove(m_distlandmark.begin(), m_distlandmark.end(), name), m_distlandmark.end());
}

piper::hbm::Coord BodySegment::getDistCenterCoord(piper::hbm::HumanBodyModel const*const model) const {
    hbm::Coord center;
    Eigen::Matrix3Xd mat;
    mat.resize(3, m_distlandmark.size());
    if (m_distlandmark.size() > 0) {
        for (size_t n = 0; n < m_distlandmark.size(); ++n)
            mat.col(n) = model->metadata().landmark(m_distlandmark[n]).position(model->fem());
        center = mat.rowwise().sum().array() / m_distlandmark.size();
        return center;
    }
    else
        return hbm::Coord(0, 0, 0);
}

piper::hbm::Coord BodySegment::getProxCenterCoord(piper::hbm::HumanBodyModel const*const model) const {
    hbm::Coord center;
    Eigen::Matrix3Xd mat;
    mat.resize(3, m_proxlandmark.size());
    if (m_distlandmark.size() > 0) {
        for (size_t n = 0; n < m_proxlandmark.size(); ++n)
            mat.col(n) = model->metadata().landmark(m_proxlandmark[n]).position(model->fem());
        center = mat.rowwise().sum().array() / m_proxlandmark.size();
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
    if (!m_proxlandmark.empty() || !m_distlandmark.empty()){
        tinyxml2::XMLElement* xmlsegprox = parentElement->GetDocument()->NewElement("proximalLandmark");
        hbm::serializeValueCont(xmlsegprox, m_proxlandmark);
        xmlSeg->InsertEndChild(xmlsegprox);
        if (m_interlandmark.size() > 0) {
            for (auto const& cur : m_interlandmark) {
                tinyxml2::XMLElement* xmlseginter = parentElement->GetDocument()->NewElement("interLandmark");
                hbm::serializeValueCont(xmlseginter, cur);
                xmlSeg->InsertEndChild(xmlseginter);
            }
        }
        tinyxml2::XMLElement* xmlsegdixt = parentElement->GetDocument()->NewElement("distalLandmark");
        hbm::serializeValueCont(xmlsegdixt, m_distlandmark);
        xmlSeg->InsertEndChild(xmlsegdixt);
    }
}


void BodySegment::parseXml(tinyxml2::XMLElement* element)
{
    m_name = element->Attribute("name");
    hbm::parseValueCont(m_proxlandmark, element->FirstChildElement("proximalLandmark"));
    const tinyxml2::XMLElement* xmlInterLand = element->FirstChildElement("interLandmark");
    while (xmlInterLand != nullptr) {
        listlandmark newinter;
        hbm::parseValueCont(newinter, xmlInterLand);
        m_interlandmark.push_back(newinter);
        xmlInterLand = xmlInterLand->NextSiblingElement("interLandmark");
    }
    hbm::parseValueCont(m_distlandmark, element->FirstChildElement("distalLandmark"));
}

void BodySegment::checkmetadata(piper::hbm::HumanBodyModel const * const model) {
    // landmarks
    std::vector<std::string> m_dist_axis_old = m_distlandmark;
    m_distlandmark.clear();
    for (auto const& landmark : m_dist_axis_old) {
        std::vector<std::string> syn;
        if (anatomydb::isLandmark(landmark))
            syn = anatomydb::getSynonymList(landmark);
        else
            syn.push_back(landmark);
        for (auto const& cur : syn) {
            if (model->metadata().hasLandmark(cur)) {
                m_distlandmark.push_back(cur);
                break;
            }
            std::stringstream str;
            str << "[FAILED] Definition of Body section: " << std::endl;
            str << "For Body section " << m_name << ": Landmark " << cur << " or synonym is not defined." << endl;
            throw std::runtime_error(str.str().c_str());
            return;
        }
    }
    std::vector<std::string> m_prox_axis_old = m_proxlandmark;
    m_proxlandmark.clear();
    for (auto const& landmark : m_prox_axis_old) {
        std::vector<std::string> syn;
        if (anatomydb::isLandmark(landmark))
            syn = anatomydb::getSynonymList(landmark);
        else
            syn.push_back(landmark);
        for (auto const& cur : syn) {
            if (model->metadata().hasLandmark(cur)) {
                m_proxlandmark.push_back(cur);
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

std::vector<std::string> BodySegment::getListLandmarks() const {
    std::vector<std::string> list = m_proxlandmark;
    list.insert(list.end(), m_distlandmark.begin(), m_distlandmark.end());
    for (auto const& cur : m_interlandmark)
        list.insert(list.end(), cur.begin(), cur.end());
    return list;
}

std::vector<piper::hbm::Coord> BodySegment::getSegment(piper::hbm::HumanBodyModel const*const model) const {
    std::vector<hbm::Coord> seg;
    seg.push_back(getProxCenterCoord(model));
    if (m_interlandmark.size()>0) {
        for (auto const& cur : m_interlandmark) {
            hbm::Coord center;
            Eigen::Matrix3Xd mat;
            mat.resize(3, cur.size());
            if (cur.size() > 0) {
                for (size_t n = 0; n < cur.size(); ++n)
                    mat.col(n) = model->metadata().landmark(cur[n]).position(model->fem());
                center = mat.rowwise().sum().array() / cur.size();
                seg.push_back(center);
            }
        }
    }
    seg.push_back(getDistCenterCoord(model));
    return seg;
}

SectionFrame BodySegment::getPointatPosition(piper::hbm::HumanBodyModel const*const model, double const& position) const {
    SectionFrame frame;
    frame.setIdentity();
    if (position < 0 || position >1)
        return frame;
    //compute norm of inter segment
    std::vector<hbm::Coord> seg = getSegment(model);
    Eigen::VectorXd normseg(seg.size());
    normseg[0] = 0;
    for (size_t n = 0; n < seg.size() - 1; n++)
        normseg[n + 1] = (seg[n + 1] - seg[n]).norm() + normseg[n];
    normseg = normseg / normseg[seg.size()-1];
    //
    for (int n = 0; n < normseg.size()-1; n++) {
        if (position >= normseg[n] && position <= normseg[n + 1])  {
            hbm::Coord normalsection = seg.at(n+1) - seg.at(n);
            normalsection.normalize();
            Eigen::Vector3d axisref = normalsection.cross(frame.linear().col(2));
            axisref.normalize();
            double angle = acos(normalsection.dot(frame.linear().col(2)));
            Eigen::AngleAxisd realign(-angle, axisref);
            Eigen::Isometry3d transformation;
            transformation.setIdentity();
            transformation = realign * transformation;
            frame = transformation * frame;
            //
            double pos = (position - normseg[n]) / (normseg[n + 1] - normseg[n]);
            double axisnorm = normalsection.norm();
            normalsection.normalize();
            // Define position along axis to define section
            frame.translation() = seg.at(n) + (seg.at(n + 1) - seg.at(n)) * axisnorm * pos;
            break;
        }
    }
    return frame;
}

double BodySegment::getValue(piper::hbm::HumanBodyModel const*const model) const {
    std::vector<hbm::Coord> seg = getSegment(model);
    Eigen::VectorXd normseg(seg.size());
    normseg[0] = 0;
    for (size_t n = 0; n < seg.size() - 1; n++)
        normseg[n + 1] = (seg[n + 1] - seg[n]).norm() + normseg[n];
    return normseg[seg.size() - 1];
}

void BodySegment::setTargetValue(double const& value) {
    m_targetvalue = value;
}

bool BodySegment::isTargetValueDefined() const {
    return m_targetvalue != -1.0;
}

double const& BodySegment::getTargetValue() const {
    return m_targetvalue;
}