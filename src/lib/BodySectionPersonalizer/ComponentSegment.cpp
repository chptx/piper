#include "ComponentSegment.h"

#include "hbm/xmlTools.h"
#include "anatomyDB/query.h"
#include "hbm/HumanBodyModel.h"

using namespace piper::anthropometricmodel;
using namespace piper::hbm;


#pragma region AnthropoBodySegment

AnthropoBodySegment::AnthropoBodySegment()
    : AbstractAnthropoComponentNode()
{}

void AnthropoBodySegment::serializeXml(tinyxml2::XMLElement* element) const {

    AbstractAnthropoComponentNode::serializeXml(element);

    if (m_viapoint.size() > 0) {
        std::vector<bool>::const_iterator it_viapoint = m_cp_viapoint.begin();
        std::vector<bool>::const_iterator it_landmark = m_cp_landmark.begin();
        for (auto const& cur : m_viapoint) {
            tinyxml2::XMLElement* xmlseginter = element->GetDocument()->NewElement("viapoint");
            hbm::serializeValueCont(xmlseginter, cur);
            xmlseginter->SetAttribute("cp_viapoint", *it_viapoint);
            xmlseginter->SetAttribute("cp_landmark", *it_landmark);
            it_viapoint++;
            it_landmark++;
            element->InsertEndChild(xmlseginter);
        }
    }
}

void AnthropoBodySegment::parseXml(const tinyxml2::XMLElement* element, AnthropoModel& anthropomodel)
{
    AbstractAnthropoComponentNode::parseXml(element, anthropomodel);

    const tinyxml2::XMLElement* xmlInterLand = element->FirstChildElement("viapoint");
    bool boolvalue;
    while (xmlInterLand != nullptr) {
        listlandmark newinter;
        hbm::parseValueCont(newinter, xmlInterLand);
        m_viapoint.push_back(newinter);
        boolvalue = true;
        xmlInterLand->QueryBoolAttribute("cp_viapoint", &boolvalue);
        m_cp_viapoint.push_back(boolvalue);
        boolvalue = false;
        xmlInterLand->QueryBoolAttribute("cp_landmark", &boolvalue);
        m_cp_landmark.push_back(boolvalue);
        xmlInterLand = xmlInterLand->NextSiblingElement("viapoint");
    }
    setComputed(false);
}

AnthropoFrame AnthropoBodySegment::getPointatPosition(piper::hbm::HumanBodyModel *const model, double const& position) {
    AnthropoFrame frame;
    frame.setIdentity();
    if (compute(model)) {
        getPointatPosition(m_component, position, frame);
    }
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
    std::vector<listlandmark> m_viapoint_old = m_viapoint;
    m_viapoint.clear();
    for (auto const& viapoint : m_viapoint_old) {
        listlandmark checked_viapoint;
        for (auto const& landmark : viapoint) {
            std::vector<std::string> syn;
            if (anatomydb::isLandmark(landmark))
                syn = anatomydb::getSynonymList(landmark);
            else
                syn.push_back(landmark);
            for (auto const& cur : syn) {
                if (model->metadata().hasLandmark(cur)) {
                    checked_viapoint.insert(cur);
                    break;
                }
                std::stringstream str;
                str << "[FAILED] Definition of Anthropometric Body Segment: " << std::endl;
                str << "For Anthropometric Body Segment " << m_name << ": Landmark " << cur << " (or synonym) is not defined." << endl;
                throw std::runtime_error(str.str().c_str());
                return;
            }
        }
        m_viapoint.push_back(checked_viapoint);
    }
}

std::set<std::string> AnthropoBodySegment::getProxLandmarks() const {
    if (m_viapoint.size() > 0)
        return  *m_viapoint.begin();
    else
        return std::set<std::string>();
}

std::vector<std::set<std::string>> const& AnthropoBodySegment::getLandmarks() const {
    return m_viapoint;
}

std::set<std::string> AnthropoBodySegment::getDistLandmarks() const {
    if (m_viapoint.size() > 0)
        return m_viapoint.back();
    else
        return std::set<std::string>();
}

void AnthropoBodySegment::addProxLandmarks(std::string const& name) {
    m_viapoint.begin()->insert(name);
    setComputed(false);
}

void AnthropoBodySegment::removeProxLandmarks(std::string const& name) {
    m_viapoint.begin()->erase(name);
    setComputed(false);
}

void AnthropoBodySegment::addDistLandmarks(std::string const& name) {
    m_viapoint.back().insert(name);
    setComputed(false);
}

void AnthropoBodySegment::removeDistLandmarks(std::string const& name) {
    m_viapoint.back().erase(name);
    setComputed(false);
}

bool AnthropoBodySegment::isDefined() const {
    if (m_position != -1.0 || m_centerParent) {
        return (m_viapoint.size() >= 1 && parent != nullptr && parent->isDefined());
    }
    else {
        if (parent == nullptr)
            return (m_viapoint.size() >= 2);
        else
            return (m_viapoint.size() >= 2 && parent->isDefined());
    }
}

double AnthropoBodySegment::getValueTarget(piper::hbm::HumanBodyModel *const model, AnthropoDimensionType const& type) {
    double value = -1.0;
    computeTarget(model);
    if (!m_isTargetComputed)
        return value;
    if (type == AnthropoDimensionType::SEGMENT_MULTILENGTH) {
        //compute norm of inter segment
        Eigen::VectorXd normseg(m_componentTarget.cols());
        value = 0;
        for (Eigen::Matrix3Xd::Index n = 0; n < m_componentTarget.cols() - 1; n++)
            value += (m_componentTarget.col(n + 1) - m_componentTarget.col(n)).norm();
    }
    else {
        value = (m_componentTarget.col(m_componentTarget.cols() - 1) - m_componentTarget.col(0)).norm();
    }
    return value;
}

double AnthropoBodySegment::getValue(piper::hbm::HumanBodyModel *const model, AnthropoDimensionType const& type) {
    double value = -1.0;
    if (!isDefined() || !compute(model))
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
    //std::cout << "doCompute segment 0 " << m_component.cols() << std::endl;
    m_component.resize(3, 0);
    m_controlpoints.resize(3, 0);
    m_sectionentity.setIdentity();
    int number = 0;
    if (m_position != -1.0 && m_cp_onparent)
        number++;

    std::vector<bool>::const_iterator it_viapoint = m_cp_viapoint.begin();
    std::vector<bool>::const_iterator it_landmark = m_cp_landmark.begin();
    for (auto const& cur : m_viapoint) {
        if (*it_viapoint)
            number++;
        if (*it_landmark)
            number += (int)cur.size();
        it_viapoint++;
        it_landmark++;
    }
    m_controlpoints.resize(3, number);

    if (m_position != -1.0)
        m_component.resize(3, m_viapoint.size() + 1);
    else
        m_component.resize(3, m_viapoint.size());

    int count = 0;
    if (m_position != -1.0) {
        //std::cout << "doCompute segment 1 " << m_name << "get parent position " << parent->name() << std::endl;
        AnthropoFrame local = parent->getPointatPosition(model, m_position);
        m_component.col(count) = local.translation();
        if (m_cp_onparent)
            m_controlpoints.col(count) = local.translation();
        count++;
    }

    int count_cp = count;
    it_viapoint = m_cp_viapoint.begin();
    it_landmark = m_cp_landmark.begin();
    for (auto const& cur : m_viapoint) {
        Eigen::Matrix3Xd mat;
        mat.resize(3, cur.size());
        if (cur.size() > 0) {
            Eigen::Matrix3Xd::Index n = 0;
            for (auto const& curl : cur) {
                mat.col(n) = model->metadata().landmark(curl).position(model->fem());
                if (*it_landmark) {
                    m_controlpoints.col(count_cp) = mat.col(n);
                    count_cp++;
                }
                n++;
            }
            m_component.col(count) = mat.rowwise().sum().array() / cur.size();
            if (*it_viapoint) {
                m_controlpoints.col(count_cp) = mat.rowwise().sum().array() / cur.size();
                count_cp++;
            }
        }
        else
            m_component.col(count) = hbm::Coord(0.0, 0.0, 0.0);
        count++;
        it_landmark++;
        it_viapoint++;
    }

    //m_controlpoints = m_component;
    //std::cout << "doCompute segment 3 " << m_component.size() << std::endl;
    //
    hbm::Coord normalsection = m_component.col(m_component.cols() - 1) - m_component.col(0);
    normalsection.normalize();
    //std::cout << "doCompute segment 3-0 " << m_name << std::endl;
    Eigen::Vector3d axisref = normalsection.cross(m_sectionentity.linear().col(2));
    axisref.normalize();
    double angle = acos(normalsection.dot(m_sectionentity.linear().col(2)));
    //std::cout << "doCompute segment 3-1 " << m_name << std::endl;
    Eigen::AngleAxisd realign(-angle, axisref);
    Eigen::Isometry3d transformation;
    transformation.setIdentity();
    //std::cout << "doCompute segment 3-2 " << m_name << std::endl;
    transformation = realign * transformation;
    m_sectionentity = transformation * m_sectionentity;

    if (!m_centerParent)
        m_sectionentity.translation() = m_component.col(0);
    else 
        m_sectionentity.translation() = getCenterFromParentIntersection(parent, model);
    //std::cout << "doCompute segment 3-3 " << m_name << std::endl;
    setComputed(true);
    //std::cout << "doCompute segment 4 " << m_name << std::endl;
}

void AnthropoBodySegment::setControlPointViaPoint(bool const& truefalse) {
    //m_cp_viapoint = truefalse; 
    //setComputed(false);
}
 
void AnthropoBodySegment::setControlPointtLandmark(bool const& truefalse) { 
    //m_cp_landmark = truefalse; 
    //setComputed(false);
}

bool AnthropoBodySegment::checkComponentDimensions() const {
    // if only one dim, it is ok
    if (m_dim.size() > 1)
        return false;
    else
        return true;
}

bool AnthropoBodySegment::doComputeScaleValue(piper::hbm::HumanBodyModel *const model, Eigen::Vector3d & scales) {
    for (auto const& cur : m_dim) {
        if (cur->isDefined() && cur->isTargetValueDefined()) {
            double current = cur->getValue(model);
            double target = cur->getTargetValue();
            double weight = cur->getScalingWeight(this);
            double scale = weight * target / current;
            switch (cur->getType()) {
            case AnthropoDimensionType::SEGMENT_LENGTH: {
                scales[2] += scale;
                break;
            }
            case AnthropoDimensionType::SEGMENT_MULTILENGTH: {
                scales[0] += scale;
                scales[1] += scale;
                scales[2] += scale;
                break;
            }
            }
        }
        else
            return false;
    }
    return true;
}


Coord AnthropoBodySegment::getCenterFromParentIntersection(AbstractAnthropoComponentNode* parent, HumanBodyModel *const model) const {
    // from http://geomalgorithms.com/a07-_distance.html

    double const SMALL_NUM = 0.00000001;
    if (parent->type() == AnthropoComponentType::SEGMENT) {
        Eigen::Matrix3Xd const& segmentcoord = parent->getComponentCoord(model);
        Coord S1P0 = m_component.col(0);
        Coord S1P1 = m_component.col(m_component.cols() - 1);
        Coord S2P0 = segmentcoord.col(0);
        Coord S2P1 = segmentcoord.col(segmentcoord.cols() - 1);

        Coord u = S1P1 - S1P0;
        Coord v = S2P1 - S2P0;
        Coord w = S1P0 - S2P0;

        double a = u.dot(u);
        double b = u.dot(v);
        double c = v.dot(v);
        double d = u.dot(w);
        double e = v.dot(w);
        double D = a*c - b*b;
        double sc, sN, sD = D;
        double tc, tN, tD = D;;

        // compute the line parameters of the two closest points
        if (D < SMALL_NUM) { // the lines are almost parallel
            sN = 0.0;         // force using point P0 on segment S1
            sD = 1.0;         // to prevent possible division by 0.0 later
            tN = e;
            tD = c;
        }
        else {                 // get the closest points on the infinite lines
            sN = (b*e - c*d);
            tN = (a*e - b*d);
            if (sN < 0.0) {        // sc < 0 => the s=0 edge is visible
                sN = 0.0;
                tN = e;
                tD = c;
            }
            else if (sN > sD) {  // sc > 1  => the s=1 edge is visible
                sN = sD;
                tN = e + b;
                tD = c;
            }
        }

        if (tN < 0.0) {            // tc < 0 => the t=0 edge is visible
            tN = 0.0;
            // recompute sc for this edge
            if (-d < 0.0)
                sN = 0.0;
            else if (-d > a)
                sN = sD;
            else {
                sN = -d;
                sD = a;
            }
        }
        else if (tN > tD) {      // tc > 1  => the t=1 edge is visible
            tN = tD;
            // recompute sc for this edge
            if ((-d + b) < 0.0)
                sN = 0;
            else if ((-d + b) > a)
                sN = sD;
            else {
                sN = (-d + b);
                sD = a;
            }
        }
        // finally do the division to get sc and tc
        sc = (abs(sN) < SMALL_NUM ? 0.0 : sN / sD);
        tc = (abs(tN) < SMALL_NUM ? 0.0 : tN / tD);

        Coord P1inter = S1P0 + (sc * u);
        Coord P2inter = S2P0 + (tc * v);

        // get the difference of the two closest points
        double ShortDist = (w + P1inter - P2inter).norm();  // =  S1(sc) - S2(tc)
        return P1inter;
    }
    else {
        // compute insertection between xy plane parent section frame and segment
        Coord S1P0 = m_component.col(0);
        Coord S1P1 = m_component.col(m_component.cols() - 1);

        Coord PVO = parent->getLocalFrame(model).translation();
        Coord PVn = parent->getLocalFrame(model).rotation().col(2);
        
        Coord u = S1P1 - S1P0;
        Coord w = S1P0 - PVO;

        double D = PVn.dot(u);
        double N = -PVn.dot(w);

        if (fabs(D) < SMALL_NUM) {           // segment is parallel to plane
            if (N == 0)                      // segment lies in plane
                return S1P0;
            else
                return S1P0;                    // no intersection
        }
        // they are not parallel
        // compute intersect param
        float sI = N / D;
        if (sI < 0 || sI > 1)
            return S1P0;                        // no intersection

        //*I = S.P0 + sI * u;                  // compute segment intersect point
        return S1P0 + sI * u;

    }
}

bool AnthropoBodySegment::setLandmarksTarget(std::map<std::string, piper::hbm::Coord> const& landtargets) {
    // we can set landmark target for mono segment
    if ((m_position == -1 && m_viapoint.size() != 2) || (m_viapoint.size() != 1 && m_position != -1))
        return true;

    // check if all required landmarks are defined
    int nland=0;
    for (auto const& landlist : m_viapoint) {
        nland += landlist.size();
        for (auto const& land : landlist) {
            if (landtargets.find(land) != landtargets.end())
                m_landtargets[land] = landtargets.at(land);
        }
    }
    if (m_landtargets.size() == 0 || m_landtargets.size() == nland)
        return true;
    else {
        m_landtargets.clear();
        return false;
    }
}

void AnthropoBodySegment::doComputeTarget(piper::hbm::HumanBodyModel *const model) {
    m_componentTarget.resize(3, m_component.cols());
    m_controlpointsTarget.resize(3, m_controlpoints.cols());

    int count = 0;
    if (m_position != -1.0) {
        //std::cout << "doCompute segment 1 " << m_name << "get parent position " << parent->name() << std::endl;
        AnthropoFrame local = parent->getPointatPosition(model, m_position);
        m_componentTarget.col(count) = local.translation();
        if (m_cp_onparent)
            m_controlpointsTarget.col(count) = local.translation();
        count++;
    }
    int count_cp = count;
    std::vector<bool>::const_iterator it_viapoint = m_cp_viapoint.begin();
    std::vector<bool>::const_iterator it_landmark = m_cp_landmark.begin();
    for (auto const& cur : m_viapoint) {
        Eigen::Matrix3Xd mat;
        mat.resize(3, cur.size());
        if (cur.size() > 0) {
            Eigen::Matrix3Xd::Index n = 0;
            for (auto const& curl : cur) {
                mat.col(n) = m_landtargets.at(curl);
                if (*it_landmark) {
                    m_controlpointsTarget.col(count_cp) = mat.col(n);
                    count_cp++;
                }
                n++;
            }
            m_componentTarget.col(count) = mat.rowwise().sum().array() / cur.size();
            if (*it_viapoint) {
                m_controlpointsTarget.col(count_cp) = mat.rowwise().sum().array() / cur.size();
                count_cp++;
            }
        }
        else
            m_componentTarget.col(count) = hbm::Coord(0.0, 0.0, 0.0);
        count++;
        it_landmark++;
        it_viapoint++;
    }
    //std::cout << "segment target by landmark for " << m_name << std::endl;
    //for (size_t n = 0; n < m_componentTarget.cols(); ++n) {
    //    std::cout << m_componentTarget.col(n)[0] << " , " << m_componentTarget.col(n)[1] << " , " << m_componentTarget.col(n)[2] << std::endl;
    //}
    //std::cout << "segment source by landmark for " << m_name << std::endl;
    //for (size_t n = 0; n < m_componentTarget.cols(); ++n) {
    //    std::cout << m_component.col(n)[0] << " , " << m_component.col(n)[1] << " , " << m_component.col(n)[2] << std::endl;
    //}
    //coppute component target using scaling
    AnthropoFrame scaling;
    scaling.setIdentity();
    double scalefactor = (m_componentTarget.col(1) - m_componentTarget.col(0)).norm() / (m_component.col(1) - m_component.col(0)).norm();
    Eigen::Vector3d scales(1, 1, scalefactor);
    ScalingMatrix scalingmatrix = scales.asDiagonal();
    scaling = scalingmatrix * scaling;
    // compute rotation to reach target component
    Coord newZ = m_componentTarget.col(1) - m_componentTarget.col(0);
    newZ.normalize();
    Eigen::Vector3d axisref = newZ.cross(m_sectionentity.linear().col(2));
    axisref.normalize();
    double dotscalar = newZ.dot(m_sectionentity.linear().col(2));
    double angle = acos(dotscalar);

    Eigen::Isometry3d transformation;
    transformation = Eigen::Translation3d(m_componentTarget.col(0)) * Eigen::AngleAxisd(-angle, axisref) * Eigen::Translation3d(m_component.col(0)).inverse();

    m_TargetTransf = m_TargetTransf *transformation *  m_sectionentity * scaling * m_sectionentity.inverse();
    setTargetComputed(true);
}

#pragma endregion AnthropoBodySegment