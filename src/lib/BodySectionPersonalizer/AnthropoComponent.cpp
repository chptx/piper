#include "AnthropoComponent.h"
#include "AnthropoModel.h"

#include "hbm/xmlTools.h"
#include "anatomyDB/query.h"
#include "hbm/HumanBodyModel.h"

#include <vtkAppendFilter.h>
#include <vtkPlane.h>
#include <vtkCutter.h>


using namespace piper::anthropometricmodel;


AbstractAnthropoComponent::AbstractAnthropoComponent()
 {}

void AbstractAnthropoComponent::parseXml(const tinyxml2::XMLElement* element, AnthropoModel& anthropomodel)
{
    auto name = element->FirstChildElement("name");
    if (name)
        m_name = name->GetText();
}

void AbstractAnthropoComponent::serializeXml(tinyxml2::XMLElement* element) const
{
    tinyxml2::XMLElement* xmlName = element->GetDocument()->NewElement("name");
    xmlName->SetText(name().c_str());
    element->InsertEndChild(xmlName);
}

AnthropoComponentType AbstractAnthropoComponent::AnthropoComponentTypefromString(std::string const& typestr) {
    AnthropoComponentType type;
    std::string typestrcopy(typestr);
    std::transform(typestrcopy.begin(), typestrcopy.end(), typestrcopy.begin(), ::tolower);
    if (!typestrcopy.compare("section")){
        type = AnthropoComponentType::SECTION;
    }
    else if (!typestrcopy.compare("segment")){
        type = AnthropoComponentType::SEGMENT;
    }
    else if (!typestrcopy.compare("dimension")){
        type = AnthropoComponentType::DIMENSION;
    }
    else
        throw std::runtime_error("Unknown dimensions type");
    return type;

}

AbstractAnthropoComponentNode::AbstractAnthropoComponentNode()
    : AbstractAnthropoComponent()
    , m_isComputed(false)
    , m_isTargetComputed(false)
    , parent(nullptr)
    , m_position(0.0) {
    m_sectionentity.setIdentity();
}

void AbstractAnthropoComponentNode::parseXml(const tinyxml2::XMLElement* element, AnthropoModel& anthropomodel)
{
    AbstractAnthropoComponent::parseXml(element, anthropomodel);
    //position on parent
    if (element->FirstChildElement("parentPosition") != nullptr) {
        std::stringstream elemValue(element->FirstChildElement("parentPosition")->GetText());
        elemValue >> m_position;
    }
}

void AbstractAnthropoComponentNode::serializeXml(tinyxml2::XMLElement* element) const
{
    AbstractAnthropoComponent::serializeXml(element);
    //position on parent
    if (m_position != -1.0) {
        tinyxml2::XMLElement* xmlseg = element->GetDocument()->NewElement("parentPosition");
        xmlseg->SetText(m_position);
        element->InsertEndChild(xmlseg);
    }
}

void AbstractAnthropoComponentNode::parseXmlNode(const tinyxml2::XMLElement* element, AnthropoModel& anthropomodel, std::string const& parentstr) {
    if (parentstr == "none") {
        parent = nullptr;
    }
    else {
        parent = anthropomodel.getAnthropoComponent(parentstr);
    }
    //
    const tinyxml2::XMLElement* xmlNode = element->FirstChildElement("node");
    while (xmlNode != nullptr) {
        children.insert(anthropomodel.getAnthropoComponent(xmlNode->FirstChildElement("name")->GetText()));
        anthropomodel.getAnthropoComponent(xmlNode->FirstChildElement("name")->GetText())->parseXmlNode(xmlNode, anthropomodel, m_name);
        xmlNode = xmlNode->NextSiblingElement("node");
    }
}

void AbstractAnthropoComponentNode::serializeXmlNode(tinyxml2::XMLElement* element) const {
    tinyxml2::XMLElement* xmlNode = element->GetDocument()->NewElement("node");
    element->InsertEndChild(xmlNode);

    tinyxml2::XMLElement* xmlName = element->GetDocument()->NewElement("name");
    xmlName->SetText(name().c_str());
    xmlNode->InsertEndChild(xmlName);
    for (auto const& child : children) {
        child->serializeXmlNode(xmlNode);
    }
}


double AbstractAnthropoComponentNode::getPosition() const { return m_position; }

void AbstractAnthropoComponentNode::setPosition(double const& value) {
    m_position = value;
    setComputed(false);
}

void AbstractAnthropoComponentNode::setParent(AbstractAnthropoComponentNode * component) {
    parent = component;
    component->addChild(this);
    setComputed(false);
}

AbstractAnthropoComponentNode* AbstractAnthropoComponentNode::getParent() {
    return parent;
}

void AbstractAnthropoComponentNode::removeParent() {
    parent->removeChild(this);
    parent = nullptr;
    setComputed(false);
}

void AbstractAnthropoComponentNode::addChild(AbstractAnthropoComponentNode * component) {
    children.insert(component);
}

void AbstractAnthropoComponentNode::removeChild(AbstractAnthropoComponentNode * component) {
    children.erase(component);
}

std::set<AbstractAnthropoComponentNode*>&  AbstractAnthropoComponentNode::getChildren() {
    return children;
}

bool const& AbstractAnthropoComponentNode::isComputed() const {
    return m_isComputed;
}

bool const& AbstractAnthropoComponentNode::isTargetComputed() const {
    return m_isTargetComputed;
}

void AbstractAnthropoComponentNode::setComputed(bool const& truefalse) {
    m_isComputed = truefalse;
    if (!truefalse) //need to set childre not computed 
    for (auto & child : children)
        setComputed(truefalse);
    if (!m_isComputed)
        m_isTargetComputed = false;
}

void AbstractAnthropoComponentNode::setTargetComputed(bool const& truefalse) {
    m_isTargetComputed = truefalse;
    for (auto & cur : children)
        cur->setTargetComputed(truefalse);
}


void AbstractAnthropoComponentNode::setAnthropoBodyDimension(AnthropoBodyDimension* dim) {
    m_dim.insert(dim);
}

void AbstractAnthropoComponentNode::removeAnthropoBodyDimension(std::string const& dimname) {
    for (auto & cur : m_dim) {
        if (cur->name()==dimname)
            m_dim.erase(cur);
        break;
    }
    //m_dim.erase(dim);
}

Eigen::Matrix3Xd const& AbstractAnthropoComponentNode::getComponentControlPoints(piper::hbm::HumanBodyModel *const model) {
    compute(model);
    return m_controlpoints;
}

Eigen::Matrix3Xd const& AbstractAnthropoComponentNode::getComponentCoord(piper::hbm::HumanBodyModel *const model) {
    compute(model);
    return m_component;
}

Eigen::Matrix3Xd const& AbstractAnthropoComponentNode::getComponentControlPointsTarget(piper::hbm::HumanBodyModel *const model) {
    computeTarget(model);
    return m_controlpointsTarget;
}

Eigen::Matrix3Xd const& AbstractAnthropoComponentNode::getComponentCoordTarget(piper::hbm::HumanBodyModel *const model) {
    computeTarget(model);
    return m_componentTarget;
}

bool AbstractAnthropoComponentNode::compute(piper::hbm::HumanBodyModel *const model) {
    std::cout << "comppute call " << m_name << std::endl;
    if (isDefined() && !isComputed()) {
        std::cout << "comppute 0 " << m_name << std::endl;
        doCompute(model);
        std::cout << "comppute 1 " << m_name << std::endl;
    }
    if (!isDefined() || !isComputed()) {
        m_component.resize(0, 0);
        m_controlpoints.resize(0, 0);
        m_sectionentity.setIdentity();
        return false;
    }
    return true;
}

AnthropoFrame AbstractAnthropoComponentNode::getTransformationTarget(piper::hbm::HumanBodyModel *const model) {
    computeTarget(model);
    return m_TargetTransf;
}

void AbstractAnthropoComponentNode::computeTarget(piper::hbm::HumanBodyModel *const model) {
    if (compute(model) && !m_isTargetComputed) {
        m_isTargetComputed = false;
        // re init target
        m_TargetTransf.setIdentity();
        m_componentTarget = m_component;
        m_controlpointsTarget = m_controlpoints;
        //apply parent transformation
        if (parent != nullptr)
            m_TargetTransf = parent->getTransformationTarget(model);
        //coppute component target using scaling
        AnthropoFrame scaling;
        scaling.setIdentity();
        doComputeScaleTransformation(model, scaling);
        //determine transformation
        m_TargetTransf = m_TargetTransf * m_sectionentity * scaling * (m_TargetTransf * m_sectionentity).inverse() * m_TargetTransf;
        //apply transformaion
        m_componentTarget = m_TargetTransf * m_componentTarget;
        m_controlpointsTarget = m_TargetTransf * m_controlpointsTarget;
        m_isTargetComputed = true;
    }
}

bool AbstractAnthropoComponentNode::doComputeScaleTransformation(piper::hbm::HumanBodyModel *const model, AnthropoFrame& scaling) {
    if (m_dim.size() == 0)
        return false;
    // get weighted scaled factor for each dimension associate with the segment
    Eigen::Vector3d scales(0,0,0);

    bool spy = true;
    for (auto const& cur : m_dim) {
        if (cur->isDefined() && cur->isTargetValueDefined()) {
            double current = cur->getValue(model);
            double target = cur->getTargetValue();
            double weight = cur->getScalingWeight(this);
            double scale = weight * target / current;
            switch (cur->getType()) {
            case AnthropoDimensionType::SECTION_CIRC: {
                scales[0] += scale;
                scales[1] += scale;
                break;
            }
            case AnthropoDimensionType::SECTION_DEPTH: {
                scales[0] += scale;
                break;
            }
            case AnthropoDimensionType::SECTION_WIDTH: {
                scales[1] += scale;
                break;
            }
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
            spy = false;
    }
    //
    scales[0] = ((scales[0] == 0.0) ? 1.0 : scales[0]);
    scales[1] = ((scales[1] == 0.0) ? 1.0 : scales[1]);
    scales[2] = ((scales[2] == 0.0) ? 1.0 : scales[2]);
    ScalingMatrix scalingmatrix = scales.asDiagonal();
    scaling = scalingmatrix * scaling;
    return spy;
 }

double const* AbstractAnthropoComponentNode::getLocalFrameMatrix(piper::hbm::HumanBodyModel *const model) {
    compute(model);
    return &(m_sectionentity.matrix()(0));
}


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

    if (element->FirstChildElement("proximalLandmark")!=nullptr)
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
    m_component.resize(3,  n + m_interlandmark.size());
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
                m_component.col(count) = hbm::Coord(0.0,0.0,0.0);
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
    hbm::Coord normalsection = m_component.col(m_component.cols()-1) - m_component.col(0);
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

#pragma region AnthropoBodySection

AnthropoBodySection::AnthropoBodySection()
    : AbstractAnthropoComponentNode()
    , m_minmaxWidth(false)
    , m_minmaxDepth(false)
    , m_center(false)
    , m_rotY(0.0)
    , m_rotaxis(0.0)
{
}

void AnthropoBodySection::serializeXml(tinyxml2::XMLElement* element) const {

    AbstractAnthropoComponentNode::serializeXml(element);

    // skin region
    tinyxml2::XMLElement* xmlSkin = element->GetDocument()->NewElement("skinRegion");
    hbm::serializeValueCont(xmlSkin, m_skinregion);
    element->InsertEndChild(xmlSkin);
    // control points
    tinyxml2::XMLElement* xmlCp = element->GetDocument()->NewElement("controlPoint");
    xmlCp->SetAttribute("center", m_center);
    xmlCp->SetAttribute("minmaxWidth", m_minmaxWidth);
    xmlCp->SetAttribute("minmaxDepth", m_minmaxDepth);
    hbm::serializeValueCont(xmlCp, m_pos_controlpoints);
    element->InsertEndChild(xmlCp);
    //oreint
    tinyxml2::XMLElement* xmlroty = element->GetDocument()->NewElement("orient");
    xmlroty->SetText(m_rotY);
    element->InsertEndChild(xmlroty);
    tinyxml2::XMLElement* xmlrotaxis = element->GetDocument()->NewElement("rotaxis");
    xmlrotaxis->SetText(m_rotaxis);
    element->InsertEndChild(xmlrotaxis);
}

void AnthropoBodySection::parseXml(const tinyxml2::XMLElement* element, AnthropoModel& anthropomodel)
{
    AbstractAnthropoComponentNode::parseXml(element, anthropomodel);
    hbm::parseValueCont(m_skinregion, element->FirstChildElement("skinRegion"));
    //
    if (element->FirstChildElement("orient") != nullptr) {
        std::stringstream elemValue(element->FirstChildElement("orient")->GetText());
        elemValue >> m_rotY;
    }
    if (element->FirstChildElement("rotaxis") != nullptr) {
        std::stringstream elemValue(element->FirstChildElement("rotaxis")->GetText());
        elemValue >> m_rotaxis;
    }
    //
    element->FirstChildElement("controlPoint")->QueryBoolAttribute("center", &m_center);
    element->FirstChildElement("controlPoint")->QueryBoolAttribute("minmaxWidth", &m_minmaxWidth);
    element->FirstChildElement("controlPoint")->QueryBoolAttribute("minmaxDepth", &m_minmaxDepth);
    hbm::parseValueCont(m_pos_controlpoints, element->FirstChildElement("controlPoint")); //todo, have a unit for angle
    for (auto & cur : m_pos_controlpoints) {
        if (cur > 180)
            cur -= 360;
    }
    setComputed(false);
}

void AnthropoBodySection::checkmetadata(piper::hbm::HumanBodyModel const * const model) {
    // skin entity
    if (m_skinregion.size() > 0) {
        for (auto const& cur : m_skinregion) {
            if (!model->metadata().hasEntity(cur)) {
                std::stringstream str;
                str << "[FAILED] Definition of Body section section: " << std::endl;
                str << "For Body section " << m_name << ": Entity " << cur << " is not defined." << endl;
                throw std::runtime_error(str.str().c_str());
                return;
            }
        }
    }
}

bool AnthropoBodySection::hasControlPointatCenter() const { return m_center; }

void AnthropoBodySection::setControlPointatCenter(bool const& truefalse) {
    m_center = truefalse;
    setComputed(false);
}

bool AnthropoBodySection::hasControlPointatMinMaxWidth() const { return m_minmaxWidth; }

void AnthropoBodySection::setControlPointatMinMaxWidth(bool const& truefalse) {
    m_minmaxWidth = truefalse; 
    setComputed(false);
}

bool AnthropoBodySection::hasControlPointatMinMaxDepth() const { return m_minmaxDepth; }

void AnthropoBodySection::setControlPointatMinMaxDepth(bool const& truefalse) {
    m_minmaxDepth = truefalse; 
    setComputed(false);
}

std::vector<double> const& AnthropoBodySection::getcontrolPointsPosition() const { return m_pos_controlpoints; }

void AnthropoBodySection::setcontrolPointsPosition(std::vector<double> const& values) { 
    m_pos_controlpoints = values; 
    setComputed(false);
}

std::set<std::string> const& AnthropoBodySection::getSkinEntity() const {
    return m_skinregion;
}

void AnthropoBodySection::setSkinEntity(std::vector<std::string> const& entitiesname) {
    for (auto const& cur : entitiesname)
        m_skinregion.insert(cur);
    setComputed(false);
}

void AnthropoBodySection::setSkinEntity(std::string const& entityname) {
    m_skinregion.insert(entityname);
    setComputed(false);
}

void AnthropoBodySection::removeSkinEntity(std::string const& entityname) {
    m_skinregion.erase(entityname);
    setComputed(false);
}

double AnthropoBodySection::getRotationAngleAxial() const { return m_rotaxis; }

void AnthropoBodySection::setRotationAngleAxial(double const& value) {
    m_rotaxis = value;
    setComputed(false);
}

double AnthropoBodySection::getTiltangle() const { return m_rotY; }

void AnthropoBodySection::setTiltangle(double const& value) {
    m_rotY = value;
    setComputed(false);
}


AnthropoFrame AnthropoBodySection::getPointatPosition(piper::hbm::HumanBodyModel *const model, double const& position) {
    AnthropoFrame local;
    local.setIdentity();
    if (position >= 0 && position<=360) {
        m_component = m_sectionentity.inverse() * m_component;
        Eigen::VectorXd angle, radius;
        radius.resize(m_component.cols());
        angle.resize(m_component.cols());
        for (int n = 0; n < m_component.cols(); ++n) {
            angle(n) = std::atan2(m_component.col(n)(1), m_component.col(n)(0)) * 180 / M_PI;
            if (angle(n) < 0)
                angle(n) += 360;
            radius(n) = std::sqrt((std::pow(m_component.col(n)(1), 2) + std::pow(m_component.col(n)(0), 2)));
        }
        double weight, weight2;
        int index, index2, index_first, index_second;
        (angle.array() - position).abs().matrix().minCoeff(&index);
        if (index == 0) {
            index_first = angle.size() - 1;
            index_second = 1;
        }
        else if (index == angle.size() - 1) {
            index_first = angle.size() - 2;;
            index_second = 0;
        }
        else {
            index_first = index - 1;
            index_second = index + 1;
        }
        index2 = (angulardistance(angle(index_first), position) >= 0 && angulardistance(angle(index), position) <= 0) ? index_first : index_second;
        weight = fabs(angulardistance(angle(index2), position) / angulardistance(angle(index), angle(index2)));
        weight2 = fabs(angulardistance(angle(index), position) / angulardistance(angle(index), angle(index2)));
        local.translation() = m_component.col(index) * weight + m_component.col(index2) * weight2;
        m_component = m_sectionentity * m_component;
    }
}

double AnthropoBodySection::getValue(piper::hbm::HumanBodyModel *const model, AnthropoDimensionType const& type) {
    double value = -1.0;
    if (!compute(model))
        return value;
    if (m_component.cols() > 0) //a bodysection contour really exists 
    {
        m_component = m_sectionentity.inverse() * m_component;
        switch (type) {
        case AnthropoDimensionType::SECTION_CIRC: {
            for (int n = 0; n < m_component.cols() - 1; ++n)
                value += (m_component.col(n) - m_component.col(n + 1)).norm();
            break;
        }
        case AnthropoDimensionType::SECTION_DEPTH: {
            value = m_component.row(0).maxCoeff() - m_component.row(0).minCoeff();
            break;
        }
        case AnthropoDimensionType::SECTION_WIDTH: {
            value = m_component.row(1).maxCoeff() - m_component.row(1).minCoeff();
            break;
        }
        default:
            throw std::runtime_error("Unknown dimensions type for a body section");

        }
        m_component = m_sectionentity * m_component;
    }
    return value;
}

void AnthropoBodySection::doCompute(piper::hbm::HumanBodyModel *const model) {
    setComputed(false);
    m_sectionentity = parent->getPointatPosition(model, m_position);
    // position of center and axis of the section
    if (m_rotaxis != 0.0) {
        double m_rotaxis_rad = m_rotaxis * M_PI / 180;
        Eigen::AngleAxisd rotation(m_rotaxis_rad, m_sectionentity.linear().col(2));
        Eigen::Isometry3d transformation;
        transformation.setIdentity();
        transformation = rotation * transformation;
        hbm::Coord origin = m_sectionentity.translation();
        m_sectionentity.translation() = hbm::Coord(0, 0, 0);
        m_sectionentity = rotation * m_sectionentity;
        m_sectionentity.translation() = origin;
    }
    if (m_rotY != 0.0) {
        double m_rotY_rad = m_rotY * M_PI / 180;
        Eigen::AngleAxisd rotation(m_rotY_rad, m_sectionentity.linear().col(1));
        Eigen::Isometry3d transformation;
        transformation.setIdentity();
        transformation = rotation * transformation;
        hbm::Coord origin = m_sectionentity.translation();
        m_sectionentity.translation() = hbm::Coord(0, 0, 0);
        m_sectionentity = transformation * m_sectionentity;
        m_sectionentity.translation() = origin;
    }
    //define vtk object that gather all skin entities
    vtkSmartPointer<vtkUnstructuredGrid> skinregionVTK = vtkSmartPointer<vtkUnstructuredGrid>::New();
    // combine skin regions entioty meshes
    vtkSmartPointer<vtkAppendFilter> appendFilter = vtkSmartPointer<vtkAppendFilter>::New();
    for (auto const& cur : m_skinregion)
        appendFilter->AddInputData(model->fem().getFEModelVTK()->getVTKEntityMesh()->at(cur));
    appendFilter->Update();
    if (appendFilter->GetOutput()->GetNumberOfPoints() > 0) {
        skinregionVTK->ShallowCopy(appendFilter->GetOutput());
    }
    // compute intersection between skin entities entity and plan section
    vtkSmartPointer<vtkPlane> plane = vtkSmartPointer<vtkPlane>::New();
    plane->SetOrigin(&m_sectionentity.translation()[0]);
    plane->SetNormal(&m_sectionentity.linear().col(2)[0]);
    vtkSmartPointer<vtkCutter> bodycutter = vtkSmartPointer<vtkCutter>::New();
    bodycutter->SetCutFunction(plane);
    bodycutter->SetInputData(skinregionVTK);
    bodycutter->Update();
    // define contour
    //AnthropoFrame sectionentityInv = m_sectionentity.inverse();
    // get points from cutter
    if (bodycutter->GetOutput()->GetPoints()->GetNumberOfPoints() > 0) {
        vtkSmartPointer<vtkPoints> points = bodycutter->GetOutput()->GetPoints();
        int nb = points->GetNumberOfPoints();
        m_component.resize(3, nb);
        for (int i = 0; i < nb; ++i) {
            double coord[3];
            points->GetPoint(i, coord);
            m_component.col(i)[0] = coord[0];
            m_component.col(i)[1] = coord[1];
            m_component.col(i)[2] = coord[2];
            //m_component.col(i) = sectionentityInv * m_component.col(i);
        }
        m_sectionentity.translation() = m_component.rowwise().mean();
        AnthropoFrame sectionentityInv = m_sectionentity.inverse();
        m_component = sectionentityInv * m_component;
        // order Pt_inter
        std::vector<std::pair<size_t, double>> orderpair;
        for (int n = 0; n < m_component.cols(); ++n) {
            std::pair<size_t, double> curpair = std::make_pair(n, std::atan2(m_component.col(n)(1), m_component.col(n)(0)));
            orderpair.push_back(curpair);
        }
        Eigen::Matrix3Xd tmp(m_component);
        std::sort(orderpair.begin(), orderpair.end(), sort_pred());
        int countorder = 0;
        for (auto const& cur : orderpair) {
            m_component.col(countorder) = tmp.col(cur.first);
            countorder++;
        }
    }
    //compute control points
    int n = 0;
    if (m_center)
        n++;
    if (m_minmaxWidth) {
        n++;
        n++;
    }
    if (m_minmaxDepth) {
        n++;
        n++;
    }
    n += (int)m_pos_controlpoints.size();
    if (n > 0) {
        m_controlpoints.resize(3, n);
        int count = 0;
        if (m_center) {
            m_controlpoints.col(count) = m_sectionentity * hbm::Coord(0.0, 0.0, 0.0);
            count++;
        }
        if (m_minmaxWidth) {
            int index;
            m_component.row(1).maxCoeff(&index); // max 
            m_controlpoints.col(count) = m_sectionentity*m_component.col(index);
            count++;
            m_component.row(1).minCoeff(&index); // min 
            m_controlpoints.col(count) = m_sectionentity*m_component.col(index);
            count++;
        }

        if (m_minmaxDepth) {
            int index;
            m_component.row(0).maxCoeff(&index); // max X
            m_controlpoints.col(count) = m_sectionentity*m_component.col(index);
            count++;
            m_component.row(0).minCoeff(&index); // min X
            m_controlpoints.col(count) = m_sectionentity*m_component.col(index);
            count++;
        }

        if (m_pos_controlpoints.size() > 0) {
            Eigen::VectorXd angle, radius;
            radius.resize(m_component.cols());
            angle.resize(m_component.cols());
            for (int n = 0; n < m_component.cols(); ++n) {
                angle(n) = std::atan2(m_component.col(n)(1), m_component.col(n)(0)) * 180 / M_PI;
                radius(n) = std::sqrt((std::pow(m_component.col(n)(1), 2) + std::pow(m_component.col(n)(0), 2)));
            }
            for (auto const& cur : m_pos_controlpoints) {
                double curangle = cur;
                double weight, weight2;
                int index, index2, index_first, index_second;
                (angle.array() - curangle).abs().matrix().minCoeff(&index);
                if (index == 0) {
                    index_first = angle.size() - 1;
                    index_second = 1;
                }
                else if (index == angle.size() - 1) {
                    index_first = angle.size() - 2;;
                    index_second = 0;
                }
                else {
                    index_first = index - 1;
                    index_second = index + 1;
                }
                index2 = (angulardistance(angle(index_first), curangle) >= 0 && angulardistance(angle(index), curangle) <= 0) ? index_first : index_second;
                weight = fabs(angulardistance(angle(index2), curangle) / angulardistance(angle(index), angle(index2)));
                weight2 = fabs(angulardistance(angle(index), curangle) / angulardistance(angle(index), angle(index2)));
                hbm::Coord new_pos1, new_pos2;
                new_pos1(0) = radius(index) * std::cos(angle(index) * M_PI / 180.0);
                new_pos1(1) = radius(index) * std::sin(angle(index) * M_PI / 180.0);
                new_pos1(2) = 0.0;
                new_pos2(0) = radius(index2) * std::cos(angle(index2) * M_PI / 180.0);
                new_pos2(1) = radius(index2) * std::sin(angle(index2) * M_PI / 180.0);
                new_pos2(2) = 0.0;

                hbm::Coord new_pos = new_pos1 * weight + new_pos2 * weight2;
                m_controlpoints.col(count) = m_sectionentity * new_pos;
                count++;
            }
        }
    }
    else
        m_controlpoints.resize(0, 0);
    m_component = m_sectionentity * m_component;
    setComputed(true);
}

double AnthropoBodySection::angulardistance(double const& v1, double const& v2) {
    double dist = v2 - v1;
    dist += (dist > 180) ? -360 : (dist < -180) ? 360 : 0;
    return dist;
}

bool AnthropoBodySection::isDefined() const {
    return (parent != nullptr && m_skinregion.size() > 0 && parent->isDefined());

}

#pragma endregion AnthropoBodySection

#pragma region AnthropoBodyDimension

AnthropoBodyDimension::AnthropoBodyDimension()
    : AbstractAnthropoComponent()
    , m_targetvalue(-1.0)
    , m_componentReference(nullptr) {}

void AnthropoBodyDimension::serializeXml(tinyxml2::XMLElement* element) const {

    AbstractAnthropoComponent::serializeXml(element);

    //type
    tinyxml2::XMLElement* xmltype = element->GetDocument()->NewElement("type");
    std::string lowertype(AnthropoDimensionType_str[(unsigned int)m_type]);
    std::transform(lowertype.begin(), lowertype.end(), lowertype.begin(), ::tolower);
    xmltype->SetText(lowertype.c_str());
    element->InsertEndChild(xmltype);
    //component ref
    tinyxml2::XMLElement* xmlcompref = element->GetDocument()->NewElement("componentReference");
    xmlcompref->SetAttribute("name", m_componentReference->name().c_str());
    element->InsertEndChild(xmlcompref);
    // component & weight
    if (m_component.size() > 0) {
        for (auto const& comp : m_component) {
            tinyxml2::XMLElement* xmlcomp = element->GetDocument()->NewElement("component");
            tinyxml2::XMLElement* xmlcompname = element->GetDocument()->NewElement("name");
            xmlcompname->SetText(comp.first->name().c_str());
            xmlcomp->InsertEndChild(xmlcompname);
            tinyxml2::XMLElement* xmlcompweight = element->GetDocument()->NewElement("weight");
            xmlcompweight->SetText(comp.second);
            xmlcomp->InsertEndChild(xmlcompweight);
            element->InsertEndChild(xmlcomp);
        }
    }
}

void AnthropoBodyDimension::parseXml(const tinyxml2::XMLElement* element, AnthropoModel& anthropomodel) {
    AbstractAnthropoComponent::parseXml(element, anthropomodel);

    setType(element->FirstChildElement("type")->GetText());
    std::string componentname = element->FirstChildElement("componentReference")->Attribute("name");
    if ((anthropomodel.hasAnthropoBodySegment(componentname) && isSegmentDimensionType(m_type)) || 
        (anthropomodel.hasAnthropoBodySection(componentname) && !isSegmentDimensionType(m_type)))
        m_componentReference = anthropomodel.getAnthropoComponent(componentname);
    else {
        std::stringstream str;
        str << "[FAILED] Definition of Body dimension: " << std::endl;
        str << "For Body dimension " << m_name << ": component " << componentname << " is not defined or is not of the right type (segment vs section)." << endl;
        throw std::runtime_error(str.str().c_str());
        return;
    }
    const tinyxml2::XMLElement* xmlComp = element->FirstChildElement("component");
    while (xmlComp != nullptr) {
        componentname = xmlComp->FirstChildElement("name")->GetText();
        std::stringstream elemValue(xmlComp->FirstChildElement("weight")->GetText());
        double weight;
        elemValue >> weight;
        if ((anthropomodel.hasAnthropoBodySegment(componentname) && isSegmentDimensionType(m_type)) ||
            (anthropomodel.hasAnthropoBodySection(componentname) && !isSegmentDimensionType(m_type))) {
            m_component[anthropomodel.getAnthropoComponent(componentname)] = weight;
            anthropomodel.getAnthropoComponent(componentname)->setAnthropoBodyDimension(this);
        }
        else {
            std::stringstream str;
            str << "[FAILED] Definition of Body dimension: " << std::endl;
            str << "For Body dimension " << m_name << ": component " << componentname << " is not defined or is not of the right type (segment vs section)." << endl;
            throw std::runtime_error(str.str().c_str());
            return;
        }
        xmlComp = xmlComp->NextSiblingElement("component");
    }
}

double const& AnthropoBodyDimension::getTargetValue() const {
    return m_targetvalue;
}

std::map<AbstractAnthropoComponentNode*, double> const& AnthropoBodyDimension::getAnthropoComponent() const {
    return m_component;
}

void AnthropoBodyDimension::setType(std::string const& type) {
    m_type = AnthropoBodyDimensionTypefromString(type);
    for (auto & cur : m_component)
        cur.first->setTargetComputed(false);
}

void AnthropoBodyDimension::setType(AnthropoDimensionType const& type) {
    m_type = type;
    for (auto & cur : m_component)
        cur.first->setTargetComputed(false);
}

AnthropoDimensionType const& AnthropoBodyDimension::getType() const {
    return m_type;
}

void AnthropoBodyDimension::setAnthropoComponent(AbstractAnthropoComponentNode* component, double const& weight) {
    m_component[component] = weight;
    component->setTargetComputed(false);
}

void AnthropoBodyDimension::removeAnthropoComponent(std::string const& name) {
    for (auto cur : m_component) {
        if (cur.first->name() == name) {
            cur.first->setTargetComputed(false);
            m_component.erase(cur.first);
            break;
        }
    }
}

void AnthropoBodyDimension::setReferenceAnthropoComponent(AbstractAnthropoComponentNode* component) {
    m_componentReference = component;
    setAnthropoComponent(m_componentReference);
    for (auto & cur : m_component)
        cur.first->setTargetComputed(false);
}

std::string AnthropoBodyDimension::getReferenceAnthropoComponent() const {
    if (m_componentReference != nullptr)
        return m_componentReference->name();
    else
        return "";
}

void AnthropoBodyDimension::removeReferenceAnthropoComponent() {
    m_componentReference = nullptr;
    for (auto & cur : m_component)
        cur.first->setTargetComputed(false);
    m_component.clear();
}

void AnthropoBodyDimension::setTargetValue(double const& value) {
    m_targetvalue = value;
    for (auto & cur : m_component)
        cur.first->setTargetComputed(false);
}

bool AnthropoBodyDimension::isTargetValueDefined() const {
    return m_targetvalue != -1.0;
}

AnthropoDimensionType AnthropoBodyDimension::AnthropoBodyDimensionTypefromString(std::string const& typestr) {
    AnthropoDimensionType type;
    std::string typestrcopy(typestr);
    std::transform(typestrcopy.begin(), typestrcopy.end(), typestrcopy.begin(), ::tolower);
    if (!typestrcopy.compare("section_circ")){
        type = AnthropoDimensionType::SECTION_CIRC;
    }
    else if (!typestrcopy.compare("section_width")){
        type = AnthropoDimensionType::SECTION_WIDTH;
    }
    else if (!typestrcopy.compare("section_depth")){
        type = AnthropoDimensionType::SECTION_DEPTH;
    }
    else if (!typestrcopy.compare("segment_length")){
        type = AnthropoDimensionType::SEGMENT_LENGTH;
    }
    else if (!typestrcopy.compare("segment_multilength")){
        type = AnthropoDimensionType::SEGMENT_MULTILENGTH;
    }
    else
        throw std::runtime_error("Unknown dimensions type");
    return type;
}

bool AnthropoBodyDimension::isDefined() const {
    return (m_componentReference != nullptr && m_componentReference->isDefined());
}

double AnthropoBodyDimension::getScalingWeight(AbstractAnthropoComponentNode* comp) const {
    double value = -1.0;
    for (auto const& cur : m_component) {
        std::cout << cur.first << " , " << cur.second << std::endl;
    }

    if ((m_component.find(comp) != m_component.end()) && isTargetValueDefined()) {
        value = m_component.at(comp);
    }
    return value;
}

bool AnthropoBodyDimension::isSegmentDimensionType(AnthropoDimensionType const& type) {
    std::string type_str = AnthropoDimensionType_str[(unsigned int)type];
    if (type_str.substr(0, 7) == "SECTION")
        return false;
    return true;
}

double AnthropoBodyDimension::getValue(piper::hbm::HumanBodyModel *const model) {
    double value = -1.0;
    if (isDefined()) {
        value = m_componentReference->getValue(model, m_type);
    }
    return value;
}

#pragma endregion AnthropoBodyDimension
