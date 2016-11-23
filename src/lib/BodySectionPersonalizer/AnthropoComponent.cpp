#include "AnthropoComponent.h"

#include "hbm/xmlTools.h"
#include "anatomyDB/query.h"
#include "hbm/HumanBodyModel.h"

#include <vtkAppendFilter.h>
#include <vtkPlane.h>


using namespace piper::anthropometricmodel;

void AbstractAnthropoComponent::parseXml(const tinyxml2::XMLElement* element)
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

#pragma region AnthropoBodySegment

void AnthropoBodySegment::serializeXml(tinyxml2::XMLElement* element) const {

    AbstractAnthropoComponent::serializeXml(element);

    tinyxml2::XMLElement* xmlsegprox = element->GetDocument()->NewElement("proximalLandmark");
    hbm::serializeValueCont(xmlsegprox, m_proxlandmark);
    element->InsertEndChild(xmlsegprox);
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

void AnthropoBodySegment::parseXml(const tinyxml2::XMLElement* element)
{
    AbstractAnthropoComponent::parseXml(element);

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

std::vector<piper::hbm::Coord> AnthropoBodySegment::getSegmentCoord(piper::hbm::HumanBodyModel const*const model) const {
    std::vector<hbm::Coord> seg;
    // prox extremity
    hbm::Coord proxcenter = hbm::Coord(0, 0, 0);
    Eigen::Matrix3Xd mat;
    mat.resize(3, m_proxlandmark.size());
    if (m_distlandmark.size() > 0) {
        for (size_t n = 0; n < m_proxlandmark.size(); ++n)
            mat.col(n) = model->metadata().landmark(m_proxlandmark[n]).position(model->fem());
        proxcenter = mat.rowwise().sum().array() / m_proxlandmark.size();
    }
    seg.push_back(proxcenter);
    // intermediate coord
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
    // dist extremity
    hbm::Coord distcenter = hbm::Coord(0, 0, 0);
    mat.resize(3, m_distlandmark.size());
    if (m_distlandmark.size() > 0) {
        for (size_t n = 0; n < m_distlandmark.size(); ++n)
            mat.col(n) = model->metadata().landmark(m_distlandmark[n]).position(model->fem());
        distcenter = mat.rowwise().sum().array() / m_distlandmark.size();
    }
    seg.push_back(distcenter);
    return seg;
}

SectionFrame AnthropoBodySegment::getPointatPosition(piper::hbm::HumanBodyModel const*const model, double const& position) const {
    SectionFrame frame;
    frame.setIdentity();
    if (position < 0 || position >1)
        return frame;
    //compute norm of inter segment
    std::vector<hbm::Coord> seg = getSegmentCoord(model);
    Eigen::VectorXd normseg(seg.size());
    normseg[0] = 0;
    for (size_t n = 0; n < seg.size() - 1; n++)
        normseg[n + 1] = (seg[n + 1] - seg[n]).norm() + normseg[n];
    normseg = normseg / normseg[seg.size() - 1];
    //
    for (int n = 0; n < normseg.size() - 1; n++) {
        if (position >= normseg[n] && position <= normseg[n + 1])  {
            hbm::Coord normalsection = seg.at(n + 1) - seg.at(n);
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


void AnthropoBodySegment::checkmetadata(piper::hbm::HumanBodyModel const * const model) {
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
            str << "[FAILED] Definition of Anthropometric Body Segment: " << std::endl;
            str << "For Anthropometric Body Segment " << m_name << ": Landmark " << cur << " or synonym is not defined." << endl;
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
            str << "[FAILED] Definition of Anthropometric Body Segment: " << std::endl;
            str << "For Anthropometric Body Segment " << m_name << ": Landmark " << cur << " or synonym is not defined." << endl;
            throw std::runtime_error(str.str().c_str());
            return;
        }
    }
}

void AnthropoBodySegment::addProxLandmarks(std::string const& name) {
    m_proxlandmark.push_back(name);
    std::sort(m_proxlandmark.begin(), m_proxlandmark.end());
    auto it = std::unique(m_proxlandmark.begin(), m_proxlandmark.end());
    m_proxlandmark.erase(it, m_proxlandmark.end());
}

void AnthropoBodySegment::removeProxLandmarks(std::string const& name) {
    m_proxlandmark.erase(std::remove(m_proxlandmark.begin(), m_proxlandmark.end(), name), m_proxlandmark.end());
}

void AnthropoBodySegment::addDistLandmarks(std::string const& name) {
    m_distlandmark.push_back(name);
    std::sort(m_distlandmark.begin(), m_distlandmark.end());
    auto it = std::unique(m_distlandmark.begin(), m_distlandmark.end());
    m_distlandmark.erase(it, m_distlandmark.end());
}

void AnthropoBodySegment::removeDistLandmarks(std::string const& name) {
    m_distlandmark.erase(std::remove(m_distlandmark.begin(), m_distlandmark.end(), name), m_distlandmark.end());
}

bool AnthropoBodySegment::isDefined() const {
    return (m_proxlandmark.size() > 0 || m_distlandmark.size() > 0);
}

#pragma endregion AnthropoBodySegment

#pragma region AnthropoBodySection

AnthropoBodySection::AnthropoBodySection()
    : AbstractAnthropoComponent()
    , m_position(0.0)
    , m_minmaxWidth(false)
    , m_minmaxDepth(false)
    , m_center(false)
    , m_rotY(0.0)
    , m_rotaxis(0.0)
    , m_isComputed(false)
    , m_cutter(vtkSmartPointer<vtkCutter>::New())
{
    m_sectionentity.setIdentity();
}

void AnthropoBodySection::serializeXml(tinyxml2::XMLElement* element) const {

    AbstractAnthropoComponent::serializeXml(element);

    //segment
    tinyxml2::XMLElement* xmlseg = element->GetDocument()->NewElement("AnthropoBodySegment");
    xmlseg->SetAttribute("name", m_segment.c_str());
    xmlseg->SetText(m_position);
    element->InsertEndChild(xmlseg);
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

void AnthropoBodySection::parseXml(const tinyxml2::XMLElement* element)
{
    AbstractAnthropoComponent::parseXml(element);

    m_segment = element->FirstChildElement("AnthropoBodySegment")->Attribute("name");
    std::stringstream elemValue(element->FirstChildElement("AnthropoBodySegment")->GetText());
    elemValue >> m_position;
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

void AnthropoBodySection::setBodySegment(std::string const& bodysegmentname) {
    m_segment = bodysegmentname; 
    m_isComputed = false;
}

bool AnthropoBodySection::hasControlPointatCenter() const { return m_center; }

void AnthropoBodySection::setControlPointatCenter(bool const& truefalse) {
    m_center = truefalse;
    m_isComputed = false;
}

bool AnthropoBodySection::hasControlPointatMinMaxWidth() const { return m_minmaxWidth; }

void AnthropoBodySection::setControlPointatMinMaxWidth(bool const& truefalse) {
    m_minmaxWidth = truefalse; 
    m_isComputed = false;
}

bool AnthropoBodySection::hasControlPointatMinMaxDepth() const { return m_minmaxDepth; }

void AnthropoBodySection::setControlPointatMinMaxDepth(bool const& truefalse) {
    m_minmaxDepth = truefalse; 
    m_isComputed = false;
}

std::vector<double> const& AnthropoBodySection::getcontrolPointsPosition() const { return m_pos_controlpoints; }

void AnthropoBodySection::setcontrolPointsPosition(std::vector<double> const& values) { 
    m_pos_controlpoints = values; 
    m_isComputed = false;
}

std::vector<std::string> const& AnthropoBodySection::getSkinEntity() const {
    return m_skinregion;
}

void AnthropoBodySection::setSkinEntity(std::vector<std::string> const& entitiesname) {
    m_skinregion = entitiesname;
    m_isComputed = false;
}

void AnthropoBodySection::setSkinEntity(std::string const& entityname) {
    m_skinregion.push_back(entityname);
    std::sort(m_skinregion.begin(), m_skinregion.end());
    auto it = std::unique(m_skinregion.begin(), m_skinregion.end());
    m_skinregion.erase(it, m_skinregion.end());
    m_isComputed = false;
}

void AnthropoBodySection::removeSkinEntity(std::string const& entityname) {
    m_skinregion.erase(std::remove(m_skinregion.begin(), m_skinregion.end(), entityname), m_skinregion.end());
    m_isComputed = false;
}

double AnthropoBodySection::getRotationAngleAxial() const { return m_rotaxis; }

void AnthropoBodySection::setRotationAngleAxial(double const& value) {
    m_rotaxis = value;
    m_isComputed = false;
}

double AnthropoBodySection::getTiltangle() const { return m_rotY; }

void AnthropoBodySection::setTiltangle(double const& value) {
    m_rotY = value;
    m_isComputed = false;
}

double AnthropoBodySection::getPosition() const { return m_position; }

void AnthropoBodySection::setPosition(double const& value) {
    m_position = value;
    m_isComputed = false;
}

double AnthropoBodySection::getValue(piper::hbm::HumanBodyModel *const model, AnthropoDimensionType const& type, AnthropoBodySegment const& segment) {
    if (!m_isComputed)
        compute(model, segment);
    double value = 0;
    if (m_contour.cols() > 0) //a bodysection contour really exists 
    {
        switch (type) {
        case AnthropoDimensionType::SECTION_CIRC: {
            for (int n = 0; n < m_contour.cols() - 1; ++n)
                value += (m_contour.col(n) - m_contour.col(n + 1)).norm();
            break;
        }
        case AnthropoDimensionType::SECTION_DEPTH: {
            value = m_contour.row(0).maxCoeff() - m_contour.row(0).minCoeff();
            break;
        }
        case AnthropoDimensionType::SECTION_WIDTH: {
            value = m_contour.row(1).maxCoeff() - m_contour.row(1).minCoeff();
            break;
        }
        default:
            throw std::runtime_error("Unknown dimensions type for a body section");

        }
    }
    return value;
}

void AnthropoBodySection::compute(piper::hbm::HumanBodyModel *const model, AnthropoBodySegment const& segment) {
    m_isComputed = false;
    m_sectionentity.setIdentity();
    if (m_skinregion.size() == 0)
        return;
    m_sectionentity = segment.getPointatPosition(model, m_position);
    // position of center and axis of the section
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
    m_cutter->SetCutFunction(plane);
    m_cutter->SetInputData(skinregionVTK);
    m_cutter->Update();
    // define contour
    SectionFrame sectionentityInv = m_sectionentity.inverse();
    m_contour.resize(3, 0);
    int nbcols = 0;
    // get points from cutter
    if (m_cutter->GetOutput()->GetPoints()->GetNumberOfPoints() > 0) {
        vtkSmartPointer<vtkPoints> points = m_cutter->GetOutput()->GetPoints();
        int nb = points->GetNumberOfPoints();
        m_contour.conservativeResize(3, nbcols + nb);
        for (int i = 0; i < nb; ++i) {
            double coord[3];
            points->GetPoint(i, coord);
            m_contour.col(nbcols + i)[0] = coord[0];
            m_contour.col(nbcols + i)[1] = coord[1];
            m_contour.col(nbcols + i)[2] = coord[2];
            m_contour.col(nbcols + i) = sectionentityInv * m_contour.col(nbcols + i);
        }
        nbcols = m_contour.cols();
        // order Pt_inter
        std::vector<std::pair<size_t, double>> orderpair;
        for (int n = 0; n < m_contour.cols(); ++n) {
            std::pair<size_t, double> curpair = std::make_pair(n, std::atan2(m_contour.col(n)(1), m_contour.col(n)(0)));
            orderpair.push_back(curpair);
        }
        Eigen::Matrix3Xd tmp(m_contour);
        std::sort(orderpair.begin(), orderpair.end(), sort_pred());
        int countorder = 0;
        for (auto const& cur : orderpair) {
            m_contour.col(countorder) = tmp.col(cur.first);
            countorder++;
        }
    }
    //compute control points
    m_controlpoints.clear();
    if (m_center) {
        hbm::Coord center = hbm::Coord(0.0, 0.0, 0.0);
        m_controlpoints.push_back(m_sectionentity * center);
    }
    if (m_minmaxWidth) {
        int index;
        m_contour.row(1).maxCoeff(&index); // max 
        m_controlpoints.push_back(m_sectionentity*m_contour.col(index));
        m_contour.row(1).minCoeff(&index); // min 
        m_controlpoints.push_back(m_sectionentity*m_contour.col(index));
    }

    if (m_minmaxDepth) {
        int index;
        m_contour.row(0).maxCoeff(&index); // max X
        m_controlpoints.push_back(m_sectionentity*m_contour.col(index));
        m_contour.row(0).minCoeff(&index); // min X
        m_controlpoints.push_back(m_sectionentity*m_contour.col(index));
    }

    if (m_pos_controlpoints.size() > 0) {
        Eigen::VectorXd angle, radius;
        radius.resize(m_contour.cols());
        angle.resize(m_contour.cols());
        for (int n = 0; n < m_contour.cols(); ++n) {
            angle(n) = std::atan2(m_contour.col(n)(1), m_contour.col(n)(0)) * 180 / M_PI;
            radius(n) = std::sqrt((std::pow(m_contour.col(n)(1), 2) + std::pow(m_contour.col(n)(0), 2)));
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
            m_controlpoints.push_back(m_sectionentity * new_pos);
        }
    }
    m_isComputed = true;
}

std::vector<piper::hbm::Coord> const& AnthropoBodySection::getControlPoints() const {
    return m_controlpoints;
}

double const* AnthropoBodySection::getLocalFrameMatrix() const {
    return &(m_sectionentity.matrix()(0));
}

vtkSmartPointer<vtkCutter>& AnthropoBodySection::getVTKsection(piper::hbm::HumanBodyModel *const model, AnthropoBodySegment const& segment) {
    if (!m_isComputed)
        compute(model, segment);
    return m_cutter;
}

double AnthropoBodySection::angulardistance(double const& v1, double const& v2) {
    double dist = v2 - v1;
    dist += (dist > 180) ? -360 : (dist < -180) ? 360 : 0;
    return dist;
}

bool AnthropoBodySection::isDefined() const {
    return (m_segment.size() > 0 && m_skinregion.size() > 0);

}

#pragma endregion AnthropoBodySection

#pragma region AnthropoBodyDimension

AnthropoBodyDimension::AnthropoBodyDimension()
    : AbstractAnthropoComponent()
    , m_targetvalue(-1.0) {}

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
    xmlcompref->SetAttribute("name", m_componentReference.c_str());
    element->InsertEndChild(xmlcompref);
    // component & weight
    if (m_component.size() > 0) {
        for (auto const& comp : m_component) {
            tinyxml2::XMLElement* xmlcomp = element->GetDocument()->NewElement("component");
            tinyxml2::XMLElement* xmlcompname = element->GetDocument()->NewElement("name");
            xmlcompname->SetText(comp.first.c_str());
            xmlcomp->InsertEndChild(xmlcompname);
            tinyxml2::XMLElement* xmlcompweight = element->GetDocument()->NewElement("weight");
            xmlcompweight->SetText(comp.second);
            xmlcomp->InsertEndChild(xmlcompweight);
            element->InsertEndChild(xmlcomp);
        }
    }
}

void AnthropoBodyDimension::parseXml(const tinyxml2::XMLElement* element) {
    AbstractAnthropoComponent::parseXml(element);

    setType(element->FirstChildElement("type")->GetText());
    m_componentReference = element->FirstChildElement("componentReference")->Attribute("name");
    const tinyxml2::XMLElement* xmlComp = element->FirstChildElement("component");
    while (xmlComp != nullptr) {
        std::string comp = xmlComp->FirstChildElement("name")->GetText();
        std::stringstream elemValue(xmlComp->FirstChildElement("weight")->GetText());
        double weight;
        elemValue >> weight;
        m_component[comp] = weight;
        xmlComp = xmlComp->NextSiblingElement("component");
    }
}

double const& AnthropoBodyDimension::getTargetValue() const {
    return m_targetvalue;
}

std::map<std::string, double> const& AnthropoBodyDimension::getAnthropoComponent() const {
    return m_component;
}

void AnthropoBodyDimension::setType(std::string const& type) {
    m_type = AnthropoBodyDimensionTypefromString(type);
}

void AnthropoBodyDimension::setType(AnthropoDimensionType const& type) {
    m_type = type;
}

AnthropoDimensionType const& AnthropoBodyDimension::getType() const {
    return m_type;
}

void AnthropoBodyDimension::setAnthropoComponent(std::string const& name, double const& weight) {
    m_component[name] = weight;
}

void AnthropoBodyDimension::removeAnthropoComponent(std::string const& name) {
    if (m_component.find(name) != m_component.end())
        m_component.erase(name);
}

void AnthropoBodyDimension::setReferenceAnthropoComponent(std::string const& name) {
    m_componentReference = name;
    setAnthropoComponent(name);
}

std::string const& AnthropoBodyDimension::getReferenceAnthropoComponent() const {
    return m_componentReference;
}

void AnthropoBodyDimension::removeReferenceAnthropoComponent() {
    m_componentReference = "";
    m_component.clear();
}

bool AnthropoBodyDimension::isReferenceAnthropoComponentDefined() const {
    return m_componentReference.size() > 0;
}

void AnthropoBodyDimension::setTargetValue(double const& value) {
    m_targetvalue = value;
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
    else if (!typestrcopy.compare("segment_lengthmulti")){
        type = AnthropoDimensionType::SEGMENT_LENGTHMULTI;
    }
    else
        throw std::runtime_error("Unknown dimensions type");
    return type;
}

bool AnthropoBodyDimension::isDefined() const {
    return (m_componentReference.size() > 0);
}

#pragma endregion AnthropoBodyDimension
