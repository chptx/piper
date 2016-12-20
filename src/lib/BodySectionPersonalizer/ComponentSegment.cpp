#include "ComponentSegment.h"

#include "hbm/xmlTools.h"
#include "anatomyDB/query.h"
#include "hbm/HumanBodyModel.h"

using namespace piper::anthropometricmodel;


#pragma region AnthropoBodySegment

AnthropoBodySegment::AnthropoBodySegment()
    : AbstractAnthropoComponentNode()
{}

void AnthropoBodySegment::serializeXml(tinyxml2::XMLElement* element) const {

    AbstractAnthropoComponentNode::serializeXml(element);

    if (m_proxlandmark.size() > 0) {
        tinyxml2::XMLElement* xmlsegprox = element->GetDocument()->NewElement("proximalLandmark");
        hbm::serializeValueCont(xmlsegprox, m_proxlandmark);
        element->InsertEndChild(xmlsegprox);
    }
    if (m_interlandmark.size() > 0) {
        for (auto const& cur : m_interlandmark) {
            tinyxml2::XMLElement* xmlseginter = element->GetDocument()->NewElement("interLandmark");
            hbm::serializeValueCont(xmlseginter, cur);
            element->InsertEndChild(xmlseginter);
        }
    }
    tinyxml2::XMLElement* xmlsegdixt = element->GetDocument()->NewElement("distalLandmark");
    hbm::serializeValueCont(xmlsegdixt, m_distlandmark);
    element->InsertEndChild(xmlsegdixt);
}

void AnthropoBodySegment::parseXml(const tinyxml2::XMLElement* element, AnthropoModel& anthropomodel)
{
    AbstractAnthropoComponentNode::parseXml(element, anthropomodel);

    if (element->FirstChildElement("proximalLandmark") != nullptr)
        hbm::parseValueCont(m_proxlandmark, element->FirstChildElement("proximalLandmark"));
    const tinyxml2::XMLElement* xmlInterLand = element->FirstChildElement("interLandmark");
    while (xmlInterLand != nullptr) {
        listlandmark newinter;
        hbm::parseValueCont(newinter, xmlInterLand);
        m_interlandmark.push_back(newinter);
        xmlInterLand = xmlInterLand->NextSiblingElement("interLandmark");
    }
    hbm::parseValueCont(m_distlandmark, element->FirstChildElement("distalLandmark"));
    setComputed(false);
}

AnthropoFrame AnthropoBodySegment::getPointatPosition(piper::hbm::HumanBodyModel *const model, double const& position) {
    AnthropoFrame frame;
    frame.setIdentity();
    if (!compute(model))
        return frame;
    std::cout << "getPointatPosition 0 " << m_name << std::endl;
    getPointatPosition(m_component, position, frame);
    std::cout << "getPointatPosition 1 " << m_name << std::endl;
    return frame;
}

void AnthropoBodySegment::getPointatPosition(Eigen::Matrix3Xd& segmentcoord, double const& position, AnthropoFrame& frame) {
    //compute norm of inter segment
    Eigen::VectorXd normseg(segmentcoord.size());
    normseg[0] = 0;
    for (Eigen::Matrix3Xd::Index n = 0; n < segmentcoord.cols() - 1; n++)
        normseg[n + 1] = (segmentcoord.col(n + 1) - segmentcoord.col(n)).norm() + normseg[n];
    normseg = normseg / normseg[segmentcoord.cols() - 1];
    //
    for (int n = 0; n < normseg.size() - 1; n++) {
        if (position >= normseg[n] && position <= normseg[n + 1])  {
            hbm::Coord normalsection = segmentcoord.col(n + 1) - segmentcoord.col(n);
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
            frame.translation() = segmentcoord.col(n) + (segmentcoord.col(n + 1) - segmentcoord.col(n)) * axisnorm * pos;
            break;
        }
    }
}

void AnthropoBodySegment::checkmetadata(piper::hbm::HumanBodyModel const * const model) {
    // landmarks
    std::set<std::string> m_dist_axis_old = m_distlandmark;
    m_distlandmark.clear();
    for (auto const& landmark : m_dist_axis_old) {
        std::vector<std::string> syn;
        if (anatomydb::isLandmark(landmark))
            syn = anatomydb::getSynonymList(landmark);
        else
            syn.push_back(landmark);
        for (auto const& cur : syn) {
            if (model->metadata().hasLandmark(cur)) {
                m_distlandmark.insert(cur);
                break;
            }
            std::stringstream str;
            str << "[FAILED] Definition of Anthropometric Body Segment: " << std::endl;
            str << "For Anthropometric Body Segment " << m_name << ": Landmark " << cur << " or synonym is not defined." << endl;
            throw std::runtime_error(str.str().c_str());
            return;
        }
    }
    std::set<std::string> m_prox_axis_old = m_proxlandmark;
    m_proxlandmark.clear();
    for (auto const& landmark : m_prox_axis_old) {
        std::vector<std::string> syn;
        if (anatomydb::isLandmark(landmark))
            syn = anatomydb::getSynonymList(landmark);
        else
            syn.push_back(landmark);
        for (auto const& cur : syn) {
            if (model->metadata().hasLandmark(cur)) {
                m_proxlandmark.insert(cur);
                break;
            }
            std::stringstream str;
            str << "[FAILED] Definition of Anthropometric Body Segment: " << std::endl;
            str << "For Anthropometric Body Segment " << m_name << ": Landmark " << cur << " or synonym is not defined." << endl;
            throw std::runtime_error(str.str().c_str());
            return;
        }
    }
}

std::set<std::string> const& AnthropoBodySegment::getProxLandmarks() const {
    return  m_proxlandmark;
}

std::set<std::string> const& AnthropoBodySegment::getDistLandmarks() const {
    return m_distlandmark;
}

void AnthropoBodySegment::addProxLandmarks(std::string const& name) {
    m_proxlandmark.insert(name);
    setComputed(false);
}

void AnthropoBodySegment::removeProxLandmarks(std::string const& name) {
    m_proxlandmark.erase(name);
    setComputed(false);
}

void AnthropoBodySegment::addDistLandmarks(std::string const& name) {
    m_distlandmark.insert(name);
    setComputed(false);
}

void AnthropoBodySegment::removeDistLandmarks(std::string const& name) {
    m_distlandmark.erase(name);
    setComputed(false);
}

bool AnthropoBodySegment::isDefined() const {
    return (m_distlandmark.size() > 0 && (m_proxlandmark.size() > 0 || (m_position != -1.0 && parent != nullptr)));
}

double AnthropoBodySegment::getValue(piper::hbm::HumanBodyModel *const model, AnthropoDimensionType const& type) {
    double value = -1.0;
    if (!compute(model))
        return value;
    if (type == AnthropoDimensionType::SEGMENT_MULTILENGTH) {
        //compute norm of inter segment
        Eigen::VectorXd normseg(m_component.cols());
        value = 0;
        for (Eigen::Matrix3Xd::Index n = 0; n < m_component.cols() - 1; n++)
            value += (m_component.col(n + 1) - m_component.col(n)).norm();
    }
    else {
        value = (m_component.col(m_component.cols() - 1) - m_component.col(0)).norm();
    }
    return value;

}

void AnthropoBodySegment::doCompute(piper::hbm::HumanBodyModel *const model) {
    std::cout << "doCompute segment 0 " << m_name << std::endl;
    m_component.resize(0, 0);
    m_controlpoints.resize(0, 0);
    m_sectionentity.setIdentity();

    int n = 0;
    if (m_proxlandmark.size() > 0 || m_position != -1.0)
        n++;
    if (m_distlandmark.size() > 0)
        n++;
    m_component.resize(3, n + m_interlandmark.size());
    int count = 0;
    // prox extremity
    Eigen::Matrix3Xd mat;
    if (m_proxlandmark.size() > 0) {
        mat.resize(3, m_proxlandmark.size());
        Eigen::Matrix3Xd::Index n = 0;
        for (auto const& cur : m_proxlandmark) {
            mat.col(n) = model->metadata().landmark(cur).position(model->fem());
            n++;
        }
        m_component.col(count) = mat.rowwise().sum().array() / m_proxlandmark.size();
        count++;
    }
    else if (m_position != -1.0) {
        std::cout << "doCompute segment 1 " << m_name << "get parent position " << parent->name() << std::endl;

        AnthropoFrame local = parent->getPointatPosition(model, m_position);
        m_component.col(count) = local.translation();
        count++;

    }
    std::cout << "doCompute segment 1 " << m_name << std::endl;
    // intermediate coord
    if (m_interlandmark.size()>0) {
        for (auto const& cur : m_interlandmark) {
            hbm::Coord center;
            Eigen::Matrix3Xd mat;
            mat.resize(3, cur.size());
            if (cur.size() > 0) {
                Eigen::Matrix3Xd::Index n = 0;
                for (auto const& curl : cur) {
                    mat.col(n) = model->metadata().landmark(curl).position(model->fem());
                    n++;
                }
                center = mat.rowwise().sum().array() / cur.size();
                m_component.col(count) = center;
            }
            else
                m_component.col(count) = hbm::Coord(0.0, 0.0, 0.0);
            count++;
        }
    }
    std::cout << "doCompute segment 2 " << m_name << std::endl;
    // dist extremity
    if (m_distlandmark.size() > 0) {
        mat.resize(3, m_distlandmark.size());
        Eigen::Matrix3Xd::Index n = 0;
        for (auto const& cur : m_distlandmark) {
            mat.col(n) = model->metadata().landmark(cur).position(model->fem());
            n++;
        }
        m_component.col(count) = mat.rowwise().sum().array() / m_distlandmark.size();
    }
    m_controlpoints = m_component;
    std::cout << "doCompute segment 3 " << m_component.size() << std::endl;
    //
    hbm::Coord normalsection = m_component.col(m_component.cols() - 1) - m_component.col(0);
    normalsection.normalize();
    std::cout << "doCompute segment 3-0 " << m_name << std::endl;
    Eigen::Vector3d axisref = normalsection.cross(m_sectionentity.linear().col(2));
    axisref.normalize();
    double angle = acos(normalsection.dot(m_sectionentity.linear().col(2)));
    std::cout << "doCompute segment 3-1 " << m_name << std::endl;
    Eigen::AngleAxisd realign(-angle, axisref);
    Eigen::Isometry3d transformation;
    transformation.setIdentity();
    std::cout << "doCompute segment 3-2 " << m_name << std::endl;
    transformation = realign * transformation;
    m_sectionentity = transformation * m_sectionentity;
    m_sectionentity.translation() = m_component.col(0);
    std::cout << "doCompute segment 3-3 " << m_name << std::endl;
    setComputed(true);
    std::cout << "doCompute segment 4 " << m_name << std::endl;
}

#pragma endregion AnthropoBodySegment