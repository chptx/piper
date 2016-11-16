#include "BodySectionDimension.h"

#include "hbm/xmlTools.h"

#define _USE_MATH_DEFINES
#include <math.h>

#include <vtkPlane.h>
#include <vtkAppendFilter.h>
#include <vtkPointData.h>

namespace piper {
    BodySectionDimension::BodySectionDimension()
        : m_name("undefined")
        , m_type(BodyDimensionType::CIRC)
        , m_targetvalue(-1.0)
        , m_refsection("")
    {}
    BodySectionDimension::~BodySectionDimension() {}


    BodySectionDimension::BodySectionDimension(std::string const& name, BodyDimensionType const& type)
        : m_name(name)
        , m_type(type)
        , m_targetvalue(-1.0)
        , m_refsection("")
    {}

    BodySectionDimension::BodySectionDimension(std::string const& name, std::string const& type)
        : m_name(name)
        , m_targetvalue(-1.0)
        , m_refsection("")
    {
        setType(type.c_str());
    }

    BodySectionDimension::BodySectionDimension(tinyxml2::XMLElement* element)
        : m_targetvalue(-1.0)
    {
        parseXml(element);
    }

    std::string const& BodySectionDimension::name() const
    {
        return m_name;
    }

    double const& BodySectionDimension::getValue() const
    {
        return m_targetvalue;
    }

    BodyDimensionType getBodyDimensionTypeFromString(std::string const& typestr) {
        BodyDimensionType type;
        std::string typestrcopy(typestr);
        std::transform(typestrcopy.begin(), typestrcopy.end(), typestrcopy.begin(), ::tolower);
        if (!typestrcopy.compare("circ")){
            type = BodyDimensionType::CIRC;
        }
        else if (!typestrcopy.compare("width")){
            type = BodyDimensionType::WIDTH;
        }
        else if (!typestrcopy.compare("depth")){
            type = BodyDimensionType::DEPTH;
        }
        else
            throw std::runtime_error("Unknown dimensions type");
        return type;
    }


    void BodySectionDimension::setType(std::string const& type) {
        m_type = getBodyDimensionTypeFromString(type);
    }

    void BodySectionDimension::setType(BodyDimensionType const& type) {
        m_type = type;
    }

    void BodySectionDimension::parseXml(tinyxml2::XMLElement* element)
    {
        m_name = element->Attribute("name");
        setType(element->Attribute("type"));
        m_refsection = element->FirstChildElement("referencesection")->Attribute("name");
        element = element->FirstChildElement("sectiondimension");
        while (element != nullptr) {
            std::string name = element->Attribute("name");
            double scalevalue;
            std::stringstream elemValue(element->GetText());
            elemValue >> scalevalue;
            m_sections.insert({ name, scalevalue });
            element = element->NextSiblingElement("sectiondimension");
        }
    }


    void BodySectionDimension::setBodysection(std::string const& nameBodysection, double const& weight) {
        //m_sections.insert({ nameBodysection, scale });
        m_sections[nameBodysection] = weight;
    }

    void BodySectionDimension::setReferenceBodysection(std::string const& nameBodysection) {
        //m_sections.insert({ nameBodysection, scale });
        m_refsection = nameBodysection;
    }

    void BodySectionDimension::removeReferenceBodysection() {
        m_refsection = "";
        m_sections.clear();
    }

    bool BodySectionDimension::isBodySectionRefDefined() const {
        return m_refsection.size() > 0;
    }

    std::string const& BodySectionDimension::getReferenceBodysection() const {
        return m_refsection;
    }

    void BodySectionDimension::removeBodysection(std::string const& nameBodysection) {
        m_sections.erase(m_sections.find(nameBodysection));
    }

    void BodySectionDimension::serialize(tinyxml2::XMLElement* parentElement) const {
        tinyxml2::XMLElement* xmlDimension = parentElement->GetDocument()->NewElement("dimension");
        xmlDimension->SetAttribute("name", m_name.c_str());
        std::string lowertype(BodyDimensionType_str[(unsigned int)m_type]);
        std::transform(lowertype.begin(), lowertype.end(), lowertype.begin(), ::tolower);
        xmlDimension->SetAttribute("type", lowertype.c_str());
        tinyxml2::XMLElement* xmlRefSection = parentElement->GetDocument()->NewElement("referencesection");
        xmlRefSection->SetAttribute("name", m_refsection.c_str());
        xmlDimension->InsertEndChild(xmlRefSection);
        for (auto const& cur : m_sections) {
            tinyxml2::XMLElement* xmlsection = parentElement->GetDocument()->NewElement("sectiondimension");
            xmlsection->SetAttribute("name", cur.first.c_str());
            std::stringstream values;
            values << cur.second;
            xmlsection->SetText(values.str().c_str());
            xmlDimension->InsertEndChild(xmlsection);
        }
        parentElement->InsertEndChild(xmlDimension);
    }

    std::vector<std::string> const BodySectionDimension::getSectionNames() const {
        std::vector<std::string> listsectionnames;
        for (auto const& cur : m_sections)
            listsectionnames.push_back(cur.first);
        return listsectionnames;
    }

    void BodySectionDimension::setTargetValue(double const& value) {
        m_targetvalue = value;
    }

    bool BodySectionDimension::isTargetValueDefined() const { 
        return m_targetvalue != -1.0; 
    }


    BodySection::~BodySection() {}


    BodySection::BodySection(std::string const& name)
        : m_name(name)
        , m_minmaxWidth(false)
        , m_minmaxDepth(false)
        , m_center(false)
        , m_isSectionDefined(false)
        , m_rotY(0.0)
        , m_rotaxis(0.0)
        , m_position(0.0)
        , m_axeWidth(getAxisName("Y"))
        , m_axeDepth(getAxisName("X"))
        , m_axisNormal(getAxisName("Z"))
        , m_skinregion(std::vector<std::string>())
        , m_nameframe("global")
        , m_cutter(vtkSmartPointer<vtkCutter>::New())
        , m_skinregionVTK(vtkSmartPointer<vtkUnstructuredGrid>::New())
    {}

    BodySection::BodySection(tinyxml2::XMLElement* element)
        : m_minmaxWidth(false)
        , m_minmaxDepth(false)
        , m_center(false)
        , m_isSectionDefined(false)
        , m_rotY(0.0)
        , m_rotaxis(0.0)
        , m_position(0.0)
        , m_axeWidth(getAxisName("Y"))
        , m_axeDepth(getAxisName("X"))
        , m_axisNormal(getAxisName("Z"))
        , m_skinregion(std::vector<std::string>())
        , m_nameframe("global")
        , m_cutter(vtkSmartPointer<vtkCutter>::New())
        , m_skinregionVTK(vtkSmartPointer<vtkUnstructuredGrid>::New())
    {
        parseXml(element);
    }

    std::string const& BodySection::name() const
    {
        return m_name;
    }

    void BodySection::setName(std::string const& newname) {
        m_name = newname;
    }


    std::vector<hbm::Coord> const& BodySection::getControlPoints() const
    {
        return m_controlpoints;
    }

    void BodySection::serialize(tinyxml2::XMLElement* parentElement) const {
        tinyxml2::XMLElement* xmlSection = parentElement->GetDocument()->NewElement("section");
        xmlSection->SetAttribute("name", m_name.c_str());
        parentElement->InsertEndChild(xmlSection);
        //segment
        if (!m_prox_axis.empty() || !m_dist_axis.empty()){
            tinyxml2::XMLElement* xmlseg = parentElement->GetDocument()->NewElement("segment");
            tinyxml2::XMLElement* xmlsegprox = parentElement->GetDocument()->NewElement("proximalLandmark");
            hbm::serializeValueCont(xmlsegprox, m_prox_axis);
            xmlseg->InsertEndChild(xmlsegprox);
            tinyxml2::XMLElement* xmlsegdixt = parentElement->GetDocument()->NewElement("distalLandmark");
            hbm::serializeValueCont(xmlsegdixt, m_dist_axis);
            xmlseg->InsertEndChild(xmlsegdixt);
            tinyxml2::XMLElement* xmlsegpos = parentElement->GetDocument()->NewElement("position");
            xmlsegpos->SetText(m_position);
            xmlseg->InsertEndChild(xmlsegpos);
            xmlSection->InsertEndChild(xmlseg);
        }
        ////frame
        //tinyxml2::XMLElement* xmlFrame = parentElement->GetDocument()->NewElement("frame");
        //xmlFrame->SetAttribute("name", m_nameframe.c_str());
        //xmlSection->InsertEndChild(xmlFrame);
        // skinregion
        tinyxml2::XMLElement* xmlSkin = parentElement->GetDocument()->NewElement("skinRegion");
        hbm::serializeValueCont(xmlSkin, m_skinregion);
        //xmlSkin->SetText(m_skinregion.c_str());
        xmlSection->InsertEndChild(xmlSkin);
        // control points
        tinyxml2::XMLElement* xmlCp = parentElement->GetDocument()->NewElement("controlPoint");
        xmlCp->SetAttribute("center", m_center);
        xmlCp->SetAttribute("minmaxWidth", m_minmaxWidth);
        xmlCp->SetAttribute("minmaxDepth", m_minmaxDepth);
        hbm::serializeValueCont(xmlCp, m_pos_controlpoints);
        xmlSection->InsertEndChild(xmlCp);
        //oreint
        tinyxml2::XMLElement* xmlroty = parentElement->GetDocument()->NewElement("orient");
        xmlroty->SetText(m_rotY);
        xmlSection->InsertEndChild(xmlroty);
        tinyxml2::XMLElement* xmlrotaxis = parentElement->GetDocument()->NewElement("rotaxis");
        xmlrotaxis->SetText(m_rotaxis);
        xmlSection->InsertEndChild(xmlrotaxis);
    }

    void BodySection::parseXml(tinyxml2::XMLElement* element)
    {
        m_name = element->Attribute("name");
        //if (element->FirstChildElement("frame") != nullptr) {
        //    m_nameframe = element->FirstChildElement("frame")->Attribute("name");
        //    //m_axeWidth = getAxisName("Y");
        //    //m_axeDepth = getAxisName("X");
        //    //m_axisNormal = getAxisName("Z");
        //}
        //else
        //    m_nameframe = "global";
        if (element->FirstChildElement("segment") != nullptr) {
            hbm::parseValueCont(m_prox_axis, element->FirstChildElement("segment")->FirstChildElement("proximalLandmark"));
            hbm::parseValueCont(m_dist_axis, element->FirstChildElement("segment")->FirstChildElement("distalLandmark"));
            std::stringstream elemValue(element->FirstChildElement("segment")->FirstChildElement("position")->GetText());
            elemValue >> m_position;
        }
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
            //cur = cur * M_PI / 180;
        }
    }


    void BodySection::setBodyDimension(std::string const& nameBodydim, double const& scale) {
        m_dimensions[nameBodydim] = scale;
    }

    void BodySection::removeBodyDimension(std::string const& nameBodydim) {
        std::map<std::string, double>::iterator it = m_dimensions.find(nameBodydim);
        if (it != m_dimensions.end())
            m_dimensions.erase(it);
    }

    double BodySection::angulardistance(double const& v1, double const& v2) {
        double dist = v2 - v1;
        dist += (dist > 180) ? -360 : (dist < -180) ? 360 : 0;
        return dist;
    }


    std::vector<hbm::Coord> BodySection::defineControlPoints(Eigen::Matrix3Xd & contour) const {
        std::vector<hbm::Coord> control_points;
        if (m_contour.cols() > 0) {
            // add center of section
            control_points.clear();
            if (m_center) {
                hbm::Coord center = hbm::Coord(0.0, 0.0, 0.0);
                control_points.push_back(m_sectionentity * center);
            }

            size_t indaxeWidth = getAxisIndex(m_axeWidth);
            size_t indaxeDepth = getAxisIndex(m_axeDepth);

            if (m_minmaxWidth) {
                int index;
                contour.row(indaxeWidth).maxCoeff(&index); // max 
                control_points.push_back(m_sectionentity*contour.col(index));
                contour.row(indaxeWidth).minCoeff(&index); // min 
                control_points.push_back(m_sectionentity*contour.col(index));
            }

            if (m_minmaxDepth) {
                int index;
                contour.row(indaxeDepth).maxCoeff(&index); // max X
                control_points.push_back(m_sectionentity*contour.col(index));
                contour.row(indaxeDepth).minCoeff(&index); // min X
                control_points.push_back(m_sectionentity*contour.col(index));
            }

            if (m_pos_controlpoints.size() > 0) {
                Eigen::VectorXd angle, radius;
                radius.resize(contour.cols());
                angle.resize(contour.cols());
                for (int n = 0; n < contour.cols(); ++n) {
                    angle(n) = std::atan2(contour.col(n)(indaxeWidth), contour.col(n)(indaxeDepth)) * 180 / M_PI;
                    radius(n) = std::sqrt((std::pow(contour.col(n)(indaxeWidth), 2) + std::pow(contour.col(n)(indaxeDepth), 2)));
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
                    index2 = (angulardistance(angle(index_first), curangle) >= 0 && angulardistance(angle(index), curangle)<=0) ? index_first : index_second;
                    weight = fabs(angulardistance(angle(index2), curangle) / angulardistance(angle(index) , angle(index2)));
                    weight2 = fabs(angulardistance(angle(index), curangle) / angulardistance(angle(index), angle(index2)));
                    hbm::Coord new_pos1, new_pos2;
                    new_pos1(indaxeDepth) = radius(index) * std::cos(angle(index) * M_PI / 180.0);
                    new_pos1(indaxeWidth) = radius(index) * std::sin(angle(index) * M_PI / 180.0);
                    new_pos1(2) = 0.0;
                    new_pos2(indaxeDepth) = radius(index2) * std::cos(angle(index2) * M_PI / 180.0);
                    new_pos2(indaxeWidth) = radius(index2) * std::sin(angle(index2) * M_PI / 180.0);
                    new_pos2(2) = 0.0;

                    hbm::Coord new_pos = new_pos1 * weight + new_pos2 * weight2;
                    control_points.push_back(m_sectionentity * new_pos);
                }
            }
        }
        return control_points;
    }

    void BodySection::defineControlPoints() {
        m_controlpoints = defineControlPoints(m_contour);

    }

    BodySection::AxisName BodySection::getAxisName(const std::string& dir) {
        std::string dirlower(dir);
        std::transform(dirlower.begin(), dirlower.end(), dirlower.begin(), ::tolower);
        AxisName axis;
        if (!dirlower.compare("x"))
            axis = AxisName::X;
        else if (!dirlower.compare("y"))
            axis = AxisName::Y;
        else if (!dirlower.compare("z"))
            axis = AxisName::Z;

        return axis;
    }

    size_t BodySection::getAxisIndex(AxisName const& axisname) {
        switch (axisname) {
        case AxisName::X: return 0;
        case AxisName::Y: return 1;
        case AxisName::Z: 
        default:
            return 2;
        }
    }

    void BodySection::ComputeFrameSection(piper::hbm::HumanBodyModel* model) {
        hbm::Coord sectioncenter;
        if (m_prox_axis.size() > 0 && m_dist_axis.size() > 0) {
            // define segment axis from landmarks
            prox.resize(3, m_prox_axis.size());
            for (size_t n = 0; n < m_prox_axis.size(); ++n)
                prox.col(n) = model->metadata().landmark(m_prox_axis[n]).position(model->fem());
            proxcenter = prox.rowwise().sum().array() / m_prox_axis.size();
            //
            dist.resize(3, m_dist_axis.size());
            for (size_t n = 0; n < m_dist_axis.size(); ++n)
                dist.col(n) = model->metadata().landmark(m_dist_axis[n]).position(model->fem());
            distcenter = dist.rowwise().sum().array() / m_dist_axis.size();
            //
            hbm::Coord normalsection = distcenter - proxcenter;
            double axisnorm = normalsection.norm();
            normalsection.normalize();
            // Define position along axis to define section
            m_sectionentity.translation() = proxcenter + normalsection * axisnorm * m_position;
            // re align
            // move entity frame to position on axis
            hbm::Coord origin = m_sectionentity.translation();
            m_sectionentity.translation() = hbm::Coord(0, 0, 0);
            // re-orient entityFrame Z with axis 
            size_t indaxeref = getAxisIndex(m_axisNormal);
            Eigen::Vector3d axisref = normalsection.cross(m_sectionentity.linear().col(indaxeref));
            axisref.normalize();
            double angle = acos(normalsection.dot(m_sectionentity.linear().col(indaxeref)));
            Eigen::AngleAxisd realign(-angle, axisref);
            Eigen::Isometry3d transformation;
            transformation.setIdentity();
            transformation = realign * transformation;
            m_sectionentity = transformation * m_sectionentity;
            m_sectionentity.translation() = origin;
        }
        else if (m_prox_axis.size() == 0 && m_dist_axis.size() > 0) {
            //
            dist.resize(3, m_dist_axis.size());
            for (size_t n = 0; n < m_dist_axis.size(); ++n)
                dist.col(n) = model->metadata().landmark(m_dist_axis[n]).position(model->fem());
            distcenter = dist.rowwise().sum().array() / m_dist_axis.size();
            m_sectionentity.translation() = distcenter;
        }
        else if (m_prox_axis.size() > 0 && m_dist_axis.size() == 0) {
            //
            prox.resize(3, m_prox_axis.size());
            for (size_t n = 0; n < m_prox_axis.size(); ++n)
                prox.col(n) = model->metadata().landmark(m_prox_axis[n]).position(model->fem());
            proxcenter = prox.rowwise().sum().array() / m_prox_axis.size();
            m_sectionentity.translation() = proxcenter;

        }
    }


    void BodySection::checkmetadata(piper::hbm::HumanBodyModel* model) {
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
        //// frame entity
        //anatomydb::FrameFactory & ff = anatomydb::FrameFactory::instance();
        //std::vector<std::string> listframeentity;
        //listframeentity.push_back(m_nameframe);
        //for (auto const& cur : listframeentity) {
        //    if (cur != "global") {
        //        if (!ff.isFrameRegistered(cur)) {
        //            std::stringstream str;
        //            str << "[FAILED] Definition of Body section: " << std::endl;
        //            str << "For Body section " << m_name << ": Entity frame " << cur << " is not defined." << endl;
        //            throw std::runtime_error(str.str().c_str());
        //            return;
        //        }
        //    }
        //}
    }

    double BodySection::getValue(BodyDimensionType const& type) const {
        double value = 0;
        if (m_contour.cols() > 0) {
            switch (type) {
            case BodyDimensionType::CIRC: {
                for (int n = 0; n < m_contour.cols() - 1; ++n)
                    value += (m_contour.col(n) - m_contour.col(n + 1)).norm();
                break;
            }

            case BodyDimensionType::DEPTH: {
                value = m_contour.row(0).maxCoeff() - m_contour.row(0).minCoeff();
                break;
            }

            case BodyDimensionType::WIDTH: {
                value = m_contour.row(1).maxCoeff() - m_contour.row(1).minCoeff();
                break;
            }
            }
        }
        return value;
    }

    vtkSmartPointer<vtkCutter>const & BodySection::getBodySectionCutters() const {
        return m_cutter;
    }

    void BodySection::defineSkinRegion(piper::hbm::HumanBodyModel* model) {
        if (m_skinregion.size() > 0) {
            // combine skin regions entioty meshes
            vtkSmartPointer<vtkAppendFilter> appendFilter = vtkSmartPointer<vtkAppendFilter>::New();
            for (auto const& cur : m_skinregion)
                appendFilter->AddInputData(model->fem().getFEModelVTK()->getVTKEntityMesh()->at(cur));
            appendFilter->Update();
            if (appendFilter->GetOutput()->GetNumberOfPoints() > 0)
                m_skinregionVTK->ShallowCopy(appendFilter->GetOutput());
        }
        else m_skinregionVTK = vtkSmartPointer<vtkUnstructuredGrid>::New();

    }

    void BodySection::defineCutter(piper::hbm::HumanBodyModel* model) {
        defineSkinRegion(model);
        // define cutter
        vtkSmartPointer<vtkPlane> plane = vtkSmartPointer<vtkPlane>::New();
        plane->SetOrigin(&m_sectionentity.translation()[0]);
        plane->SetNormal(&m_sectionentity.linear().col(2)[0]);
        m_cutter->SetCutFunction(plane);
        m_cutter->SetInputData(m_skinregionVTK);
        //m_cutter->SetInputData(model->fem().getFEModelVTK()->getVTKEntityMesh()->at(m_skinregion));
        m_cutter->Update();
    }

    void BodySection::defineBodySection(piper::hbm::HumanBodyModel* model) {
        //anatomydb::Frame sectionFrame;
        m_sectionentity.setIdentity();
        if (/*m_nameframe.size() == 0 ||*/ m_skinregion.size() == 0)
            return;
        //if (m_nameframe != "global") {
        //    //compute section frame
        //    anatomydb::FrameFactory & ff = anatomydb::FrameFactory::instance();
        //    ff.computeFrameNoThrow(m_nameframe, m_sectionentity);
        //}
        //
        ComputeFrameSection(model);
        // position of center and axis of the section
        orientFrameSection();
        // compute intersection betwee skin region entity and plan section
        defineCutter(model);
        // get contour
        defineContour(model);
    }

    void BodySection::orientFrameSection() {
        if (m_rotY != 0.0) {
            double m_rotY_rad = m_rotY * M_PI / 180;
            size_t indaxeWidth = getAxisIndex(m_axeWidth);
            Eigen::AngleAxisd rotation(m_rotY_rad, m_sectionentity.linear().col(indaxeWidth));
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
            size_t indaxeref = getAxisIndex(m_axisNormal);
            Eigen::AngleAxisd rotation(m_rotaxis_rad, m_sectionentity.linear().col(indaxeref));
            Eigen::Isometry3d transformation;
            transformation.setIdentity();
            transformation = rotation * transformation;
            hbm::Coord origin = m_sectionentity.translation();
            m_sectionentity.translation() = hbm::Coord(0, 0, 0);
            m_sectionentity = rotation * m_sectionentity;
            m_sectionentity.translation() = origin;
        }
    }

    double const* BodySection::getMatrix() const {
        return &(m_sectionentity.matrix()(0));
    }

    void BodySection::defineContour(piper::hbm::HumanBodyModel* model) {
        Eigen::Isometry3d sectionentityInv = m_sectionentity.inverse();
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
    }

    Eigen::Matrix3Xd BodySection::getContourCoord() const {
        return  m_contour;
    }

    bool BodySection::hasControlPointatCenter() const {
        return m_center;
    }
    void BodySection::setControlPointatCenter(bool const& value) {
        m_center = value;
    }

    bool BodySection::hasControlPointatMinMaxWidth() const {
        return m_minmaxWidth;
    }
    void BodySection::setControlPointatMinMaxWidth(bool const& value) {
        m_minmaxWidth = value;
    }
    bool BodySection::hasControlPointatMinMaxDepth() const {
        return m_minmaxDepth;
    }
    void BodySection::setControlPointatMinMaxDepth(bool const& value) {
        m_minmaxDepth = value;
    }

    std::vector<double> const& BodySection::getcontrolPointsPosition() const {
        return m_pos_controlpoints;
    }

    void BodySection::setcontrolPointsPosition(std::vector<double> const& values) {
        m_pos_controlpoints = values;
    }

    std::vector<std::string> const& BodySection::getSkinRegion() const {
        return m_skinregion;
    }

    void BodySection::setSkinRegion(std::vector<std::string> const& reg) {
        if (reg.size() > 0)
            m_skinregion = reg;
    }

    void BodySection::setSkinRegion(std::string const& reg) {
        m_skinregion.push_back(reg);
        std::sort(m_skinregion.begin(), m_skinregion.end());
        auto it = std::unique(m_skinregion.begin(), m_skinregion.end());
        m_skinregion.erase(it, m_skinregion.end());
    }

    void BodySection::removeSkinRegion(std::string const& reg) {
        m_skinregion.erase(std::remove(m_skinregion.begin(), m_skinregion.end(), reg), m_skinregion.end());
    }

    double BodySection::getRotationAngleAxial() const {
        return m_rotaxis;
    }

    void BodySection::setRotationAngleAxial(double const& value) {
        m_rotaxis = value;
    }

    double BodySection::getTiltangle() const {
        return m_rotY;
    }

    void BodySection::setTiltangle(double const& value) {
        m_rotY = value;
    }

    std::vector<std::string> const& BodySection::getProxLandmarks() const {
        return m_prox_axis;
    }

    Eigen::Matrix3Xd BodySection::getProxLandmarksCoord() const {
        return prox;
    }

    hbm::Coord BodySection::getProxCenterCoord() const {
        if (m_prox_axis.size() > 0)
            return proxcenter;
        else return hbm::Coord(0, 0, 0);
    }


    std::vector<std::string> const& BodySection::getDistLandmarks() const {
        return m_dist_axis;
    }

    Eigen::Matrix3Xd BodySection::getDistLandmarksCoord() const {
        return dist;
    }

    hbm::Coord BodySection::getDistCenterCoord() const {
        if (m_dist_axis.size() > 0)
            return distcenter;
        else return hbm::Coord(0, 0, 0);

    }

    double BodySection::getPosition() const {
        return m_position;
    }

    void BodySection::setPosition(double const& value) {
        m_position = value;
    }

    void BodySection::addProxLandmarks(std::string const& name) {
        m_prox_axis.push_back(name);
        std::sort(m_prox_axis.begin(), m_prox_axis.end());
        auto it = std::unique(m_prox_axis.begin(), m_prox_axis.end());
        m_prox_axis.erase(it, m_prox_axis.end());
    }

    void BodySection::removeProxLandmarks(std::string const& name) {
        m_prox_axis.erase(std::remove(m_prox_axis.begin(), m_prox_axis.end(), name), m_prox_axis.end());
    }

    void BodySection::addDistLandmarks(std::string const& name) {
        m_dist_axis.push_back(name);
        std::sort(m_dist_axis.begin(), m_dist_axis.end());
        auto it = std::unique(m_dist_axis.begin(), m_dist_axis.end());
        m_dist_axis.erase(it, m_dist_axis.end());
    }

    void BodySection::removeDistLandmarks(std::string const& name) {
        m_dist_axis.erase(std::remove(m_dist_axis.begin(), m_dist_axis.end(), name), m_dist_axis.end());
    }

    //std::string BodySection::getRefFrameName() const {
    //    return m_nameframe;
    //}
    //void BodySection::setRefFrameName(std::string const& value) {
    //    m_nameframe = value;
    //}


    void BodySectionTarget::init() {
        m_controlpointstarget.clear();
        m_nametarget.clear();
        //m_targetvalue[BodyDimensionType::CIRC] = -1.0;
        //m_targetvalue[BodyDimensionType::DEPTH] = -1.0;
        //m_targetvalue[BodyDimensionType::WIDTH] = -1.0;
    }

    BodySectionTarget::BodySectionTarget()
        : m_nametarget("undefined")
    {
        init();

    }

    BodySectionTarget::BodySectionTarget(std::string const& name)
        : m_nametarget(name)
    {
        init();

    }



    void BodySectionTarget::updateTargetBodySection(BodySection const& bodysection, std::vector<double> scalefactors, std::vector<BodyDimensionType> types, double const& globalscalefactor) {
        if (bodysection.m_contour.cols() > 0) {
            // define target contours
            m_contourtarget.resize(3, bodysection.m_contour.cols());
            m_contourtarget = bodysection.m_contour;
            m_contourtarget = m_contourtarget / globalscalefactor; //scalte for total height of the hbm
            //
            size_t n = 0;
            double scale_depth = 0;
            double scale_width = 0;
            for (n = 0; n < scalefactors.size(); ++n) {
                if (types[n] == BodyDimensionType::CIRC) {
                    scale_depth += scalefactors[n];
                    scale_width += scalefactors[n];
                }
                else if (types[n] == BodyDimensionType::DEPTH)
                    scale_depth += scalefactors[n];
                else if (types[n] == BodyDimensionType::WIDTH)
                    scale_width += scalefactors[n];
            }
            scale_depth = ((scale_depth == 0.0) ? 1.0 : scale_depth);
            scale_width = ((scale_width == 0.0) ? 1.0 : scale_width);

            m_contourtarget.row(0) = m_contourtarget.row(0).array() * scale_depth;
            m_contourtarget.row(1) = m_contourtarget.row(1).array() * scale_width;
            // define contour in global frame
            m_contourtarget = bodysection.m_sectionentity*m_contourtarget;
            if (globalscalefactor != 1.0)
                m_contourtarget = m_contourtarget  * globalscalefactor;

        }
        updateTargetControlPoints(bodysection, scalefactors, types, globalscalefactor);
    }

    void BodySectionTarget::updateTargetControlPoints(BodySection const& bodysection, std::vector<double> scalefactors, std::vector<BodyDimensionType> types, double const& globalscalefactor) {
        //define target control points
        Eigen::Isometry3d sectionentityInv = bodysection.m_sectionentity.inverse();
        m_controlpointstarget = bodysection.m_controlpoints;
        //
        //
        size_t n = 0;
        double scale_depth = 0;
        double scale_width = 0;
        for (n = 0; n < scalefactors.size(); ++n) {
            if (types[n] == BodyDimensionType::CIRC) {
                scale_depth += scalefactors[n];
                scale_width += scalefactors[n];
            }
            else if (types[n] == BodyDimensionType::DEPTH)
                scale_depth += scalefactors[n];
            else if (types[n] == BodyDimensionType::WIDTH)
                scale_width += scalefactors[n];
        }
        scale_depth = ((scale_depth == 0.0) ? 1.0 : scale_depth);
        scale_width = ((scale_width == 0.0) ? 1.0 : scale_width);
        //
        for (auto & cur : m_controlpointstarget) {
            hbm::Coord curcoord(cur[0], cur[1], cur[2]);
            curcoord = sectionentityInv * curcoord;
            curcoord[0] = curcoord[0] * scale_depth / globalscalefactor;
            curcoord[1] = curcoord[1] * scale_width / globalscalefactor;
            curcoord = bodysection.m_sectionentity * curcoord;
            cur = curcoord * globalscalefactor;
        }
    }

    Eigen::Matrix3Xd const BodySectionTarget::getContour() const {
        return m_contourtarget;
    }

    std::vector<hbm::Coord> const& BodySectionTarget::getControlPoints() const {
        return m_controlpointstarget;
    }

    //double const& BodySectionTarget::getValue(BodyDimensionType const& type) const {
    //    return m_targetvalue.at(type);
    //}

    //bool BodySectionTarget::isTargetDefined() const {
    //    return (m_targetvalue.at(BodyDimensionType::CIRC) != -1.0 ||
    //        m_targetvalue.at(BodyDimensionType::DEPTH) != -1.0 ||
    //        m_targetvalue.at(BodyDimensionType::WIDTH) != -1.0);
    //}

    void BodySectionTarget::reset() {
        m_controlpointstarget.clear();
        m_contourtarget.resize(3, 0);
    }

    std::map<std::string, double> const& BodySection::getBodyDimensions() const {
        return m_dimensions;
    }


    bool BodySectionTarget::isDefined() const {
            return m_contourtarget.cols() > 0;
    }

}
