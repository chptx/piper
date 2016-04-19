#include "ANSUR_dimension.h"

#define _USE_MATH_DEFINES
#include <math.h>
 
namespace piper {
	ANSUR_dimension::ANSUR_dimension() {}
	ANSUR_dimension::~ANSUR_dimension() {}


	ANSUR_dimension::ANSUR_dimension(std::string const& name, ANSUR_Dimension_Type type)
		: m_name(name)
		, m_type(type)
	{}

	ANSUR_dimension::ANSUR_dimension(tinyxml2::XMLElement* element)
	{
		parseXml(element);
	}

	std::string const& ANSUR_dimension::name() const
	{
		return m_name;
	}

	double ANSUR_dimension::getValue(ANSUR_section const& section) const
	{
		return section.getValue(m_type);
	}

	void ANSUR_dimension::setType(const char* type){
		if (!type)
			throw std::runtime_error("Unknown dimensions type");

		std::string typeStr(type);
		std::transform(typeStr.begin(), typeStr.end(), typeStr.begin(), ::tolower);
		if (!typeStr.compare("circ")){
			m_type = ANSUR_Dimension_Type::CIRC;
			return;
		}

		throw std::runtime_error("Unknown dimensions type");
	}

	void ANSUR_dimension::parseXml(tinyxml2::XMLElement* element)
	{
		m_name = element->Attribute("name");
		setType(element->Attribute("type"));
		if (element->FirstChildElement("section") != nullptr)
			hbm::parseValueCont(m_sections, element->FirstChildElement("section"));
	}

	ANSUR_section::ANSUR_section()
        : m_isRegionDefined(false)
        , m_minmaxWidth(false)
        , m_minmaxDepth(false)
        , m_center(false)
        , m_isSectionDefined(false)
        , m_rotY(0.0)
        , m_rotaxis(0.0) {}
	ANSUR_section::~ANSUR_section() {}


	ANSUR_section::ANSUR_section(std::string const& name)
		: m_name(name)
		, m_isRegionDefined(false)
		, m_minmaxWidth(false)
		, m_minmaxDepth(false)
		, m_center(false)
        , m_isSectionDefined(false)
        , m_rotY(0.0)
        , m_rotaxis(0.0)
	{}

	ANSUR_section::ANSUR_section(tinyxml2::XMLElement* element)
		: m_isRegionDefined(false)
		, m_minmaxWidth(false)
		, m_minmaxDepth(false)
		, m_center(false)
        , m_isSectionDefined(false)
        , m_rotY(0.0)
        , m_rotaxis(0.0) {
		parseXml(element);
	}

	std::string const& ANSUR_section::name() const
	{
		return m_name;
	}



	std::vector<hbm::Coord> const& ANSUR_section::getControlPoints() const
	{
		return m_controlpoints;
	}

	void ANSUR_section::parseXml(tinyxml2::XMLElement* element)
	{
		m_name = element->Attribute("name");
		if (element->FirstChildElement("frame") != nullptr) {
			m_nameframe = element->FirstChildElement("frame")->Attribute("name");
			m_axeWidth = getAxisName(element->FirstChildElement("frame")->FirstChildElement("axeWidth")->Attribute("name"));
			m_axeDepth = getAxisName(element->FirstChildElement("frame")->FirstChildElement("axeDepth")->Attribute("name"));
			m_axisSegment = getAxisName(element->FirstChildElement("frame")->FirstChildElement("axisSegment")->Attribute("name"));
		}
		else
			m_nameframe = "global";
		if (element->FirstChildElement("segment") != nullptr) {
			hbm::parseValueCont(m_prox_axis, element->FirstChildElement("segment")->FirstChildElement("proximalLandmark"));
			hbm::parseValueCont(m_dist_axis, element->FirstChildElement("segment")->FirstChildElement("distalLandmark"));
			std::stringstream elemValue(element->FirstChildElement("segment")->FirstChildElement("position")->GetText());
			elemValue >> m_position;
		}
		std::vector<std::string> listregions;
		hbm::parseValueCont(listregions, element->FirstChildElement("skinRegion"));
		setSkinRegion(listregions);
        //
        if (element->FirstChildElement("orient") != nullptr) {
            std::stringstream elemValue(element->FirstChildElement("orient")->GetText());
            elemValue >>m_rotY;
            std::cout << "value m_rotY : " << m_rotY << std::endl;
        }
        if (element->FirstChildElement("rotAxis") != nullptr) {
            std::stringstream elemValue(element->FirstChildElement("rotAxis")->GetText());
            elemValue >> m_rotaxis ;
            std::cout << "value m_rotaxis : " << m_rotaxis << std::endl;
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


	void ANSUR_section::definePlaneSection(piper::hbm::HumanBodyModel& model) {

		if (!m_isRegionDefined)
			setSkinRegion(model);

		getFrameSection(model, m_sectionentity);

		size_t indaxeref = getAxisIndex(m_axisSegment);
		Eigen::Isometry3d sectionentityInv = m_sectionentity.inverse();

		Eigen::Matrix<double, 8, Eigen::Dynamic> coordnodes; // rows: nid1, nid2, x1, y1, z1, x2, y2, z2
		coordnodes.resize(8, m_skinedge.size());
		int count = 0;
		for (auto const& cur : m_skinedge) {
			coordnodes(0, count) = cur[0];
			coordnodes(1, count) = cur[1];
			coordnodes.col(count).segment(2, 3) = sectionentityInv * model.fem().getNode(cur[0]).get();
			coordnodes.col(count).segment(5, 3) = sectionentityInv * model.fem().getNode(cur[1]).get();
			count++;
		}

		Eigen::VectorXd signprod = coordnodes.row(2 + indaxeref).array() * coordnodes.row(5 + indaxeref).array();
		Eigen::Matrix<bool, Eigen::Dynamic, 1> criteria = signprod.array() < 0;
		Eigen::VectorXi I = Eigen::VectorXi::LinSpaced(criteria.size(), 0, criteria.size() - 1);
		I.conservativeResize(std::stable_partition(
			I.data(), I.data() + I.size(), [&criteria](int i){return criteria(i); }) - I.data());

		// determine intersection between edge and plane
		Eigen::Matrix3Xd Pt_inter;
		Pt_inter.resize(3, I.size());
		hbm::Coord normalplane(0, 0, 0);
		normalplane(indaxeref) = 1;
		for (int n = 0; n < I.size(); ++n) {
			hbm::Coord D = coordnodes.col(I(n)).segment(5, 3) - coordnodes.col(I(n)).segment(2, 3);
			D.normalize();
			double x = -(normalplane.dot(coordnodes.col(I(n)).segment(2, 3))) / normalplane.dot(D);
			Pt_inter.col(n) = coordnodes.col(I(n)).segment(2, 3) + x * D;
		}

		// order Pt_inter
		std::vector<std::pair<size_t, double>> orderpair;
		for (int n = 0; n < I.size(); ++n) {
			std::pair<size_t, double> curpair = std::make_pair(n, std::atan2(Pt_inter.col(n)(1), Pt_inter.col(n)(0)));
			orderpair.push_back(curpair);
		}
		std::sort(orderpair.begin(), orderpair.end(), sort_pred());
		m_contour.resize(3, I.size());
		int countorder = 0;
		for (auto const& cur : orderpair) {
			m_contour.col(countorder) = Pt_inter.col(cur.first);
			countorder++;
		}

		m_isSectionDefined = true;
	}
	
	void ANSUR_section::defineControlPoints(piper::hbm::HumanBodyModel& model) {
		// add center of section
		m_controlpoints.clear();
		if (m_center) {
			hbm::Coord center = hbm::Coord(0.0, 0.0, 0.0);
			m_controlpoints.push_back(m_sectionentity * center);
		}

		size_t indaxeWidth = getAxisIndex(m_axeWidth);
		size_t indaxeDepth = getAxisIndex(m_axeDepth);

		if (m_minmaxWidth) {
			int index;
			m_contour.row(indaxeWidth).maxCoeff(&index); // max 
			m_controlpoints.push_back(m_sectionentity*m_contour.col(index));
			m_contour.row(indaxeWidth).minCoeff(&index); // min 
			m_controlpoints.push_back(m_sectionentity*m_contour.col(index));
		}

		if (m_minmaxDepth) {
			int index;
			m_contour.row(indaxeDepth).maxCoeff(&index); // max X
			m_controlpoints.push_back(m_sectionentity*m_contour.col(index));
			m_contour.row(indaxeDepth).minCoeff(&index); // min X
			m_controlpoints.push_back(m_sectionentity*m_contour.col(index));
		}

		if (m_pos_controlpoints.size() > 0) {
			Eigen::VectorXd angle;
			angle.resize(m_contour.cols());
			for (int n = 0; n < m_contour.cols(); ++n)
				angle(n) = std::atan2(m_contour.col(n)(indaxeWidth), m_contour.col(n)(indaxeDepth)) * 180 / M_PI;
			for (auto const& cur : m_pos_controlpoints) {
				int index;
				(angle.array() - cur).abs().matrix().minCoeff(&index);
				m_controlpoints.push_back(m_sectionentity*m_contour.col(index));
			}
		}
	}

	ANSUR_section::AxisName ANSUR_section::getAxisName(const std::string& dir) {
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

	size_t ANSUR_section::getAxisIndex(AxisName& axisname) {
		switch (axisname) {
		case AxisName::X: return 0;
		case AxisName::Y: return 1;
		case AxisName::Z: return 2;
		}
	}


	void ANSUR_section::setSkinRegion(piper::hbm::HumanBodyModel& model) {
		// define egde of elements of the skin segment
		hbm::VId skinnode, skine2d;
		std::vector<hbm::ElemDef> skinelemdef;
		hbm::VId vid;
		for (auto const& cur : m_skinregion) {
			hbm::VId vidcur = model.metadata().genericmetadata(cur).get_groupElement2D();
			vid.insert(vid.end(), vidcur.begin(), vidcur.end());
		}

		for (auto const& cur : vid)
			skine2d.insert(skine2d.end(), model.fem().getGroupElements2D(cur).get().begin(), model.fem().getGroupElements2D(cur).get().end());
		for (auto const& cur : skine2d) {
			skinelemdef.push_back(model.fem().getElement2D(cur).get());
		}
		hbm::ElemDef curedge;
		for (auto const& cur : skinelemdef) {
			for (size_t n = 0; n < cur.size() - 1; ++n) {
				curedge.clear();
				curedge.push_back(cur[n]);
				curedge.push_back(cur[n + 1]);
				std::sort(curedge.begin(), curedge.end());
				m_skinedge.push_back(curedge);
			}
		}
		std::sort(m_skinedge.begin(), m_skinedge.end(), hbm::OrderElemDef());
		auto last = std::unique(m_skinedge.begin(), m_skinedge.end(), hbm::TestEqualElemDef);
		m_skinedge.erase(last, m_skinedge.end());

	}

	bool ANSUR_section::setCenterSection(piper::hbm::HumanBodyModel& model) {
		if (m_prox_axis.size() > 0 && m_dist_axis.size() > 0) {
			// define segment axis from landmarks
			Eigen::Matrix3Xd prox;
			prox.resize(3, m_prox_axis.size());
			Eigen::Matrix3Xd dist;
			dist.resize(3, m_dist_axis.size());
			for (size_t n = 0; n < m_prox_axis.size(); ++n)
				prox.col(n) = model.metadata().landmark(m_prox_axis[n]).position(model.fem());
			for (size_t n = 0; n < m_dist_axis.size(); ++n)
				dist.col(n) = model.metadata().landmark(m_dist_axis[n]).position(model.fem());
			//
			hbm::Coord distcenter = dist.rowwise().sum().array() / m_dist_axis.size();
			hbm::Coord proxcenter = prox.rowwise().sum().array() / m_prox_axis.size();
			m_axis = distcenter - proxcenter;
			double axisnorm = m_axis.norm();
			m_axis.normalize();
			// Define position along axis to define section
			m_sectioncenter = proxcenter + m_axis * axisnorm * m_position;
			return true;
		}
		else if ((m_prox_axis.size() == 0 && m_dist_axis.size() > 0) ||
			(m_prox_axis.size() > 0 && m_dist_axis.size() == 0))
			throw std::runtime_error("proximalLandmark and proximalLandmark are inconsistent.");
		else return false;


	}

	void ANSUR_section::getFrameSection(piper::hbm::HumanBodyModel& model, anatomydb::Frame& sectionframe) {
		//anatomydb::Frame sectionFrame;
		sectionframe.setIdentity();
		if (m_nameframe != "global") {
			//compute section frame
			anatomydb::FrameFactory & ff = anatomydb::FrameFactory::instance();
			ff.computeFrame(m_nameframe, sectionframe);
		}

		// position of center and axis of the section
		if (!setCenterSection(model)) {
			m_sectioncenter = sectionframe.translation();
			size_t indaxeref = getAxisIndex(m_axisSegment);
			m_axis = sectionframe.linear().col(indaxeref);

		}
		else {
			// move entity frame to position on axis
			sectionframe.translation() = hbm::Coord(0, 0, 0);
			// re-orient entityFrame Z with axis 
			size_t indaxeref = getAxisIndex(m_axisSegment);
			Eigen::Vector3d axisref = m_axis.cross(sectionframe.linear().col(indaxeref));
			axisref.normalize();
			double angle = acos(m_axis.dot(sectionframe.linear().col(indaxeref)));
			Eigen::AngleAxisd realign(-angle, axisref);
			Eigen::Isometry3d transformation;
			transformation.setIdentity();
			transformation = realign * transformation;
			sectionframe = transformation * sectionframe;
			sectionframe.translation() = m_sectioncenter;
		}

        if (m_rotY != 0.0) {
            std::cout << "perform rotY" << std::endl;
            double m_rotY_rad = m_rotY * M_PI / 180;
            size_t indaxeWidth = getAxisIndex(m_axeWidth);
            Eigen::AngleAxisd rotation(m_rotY_rad, sectionframe.linear().col(indaxeWidth));
            Eigen::Isometry3d transformation;
            transformation.setIdentity();
            transformation = rotation * transformation;
            sectionframe.translation() = hbm::Coord(0, 0, 0);
            sectionframe = transformation * sectionframe;
            sectionframe.translation() = m_sectioncenter;
        }

        if (m_rotaxis != 0.0) {
            std::cout << "perform rotaxis" << std::endl;
            double m_rotaxis_rad = m_rotaxis * M_PI / 180;
            Eigen::AngleAxisd rotation(m_rotaxis_rad, m_axis);
            Eigen::Isometry3d transformation;
            transformation.setIdentity();
            transformation = rotation * transformation;
            sectionframe.translation() = hbm::Coord(0, 0, 0);
            sectionframe = rotation * sectionframe;
            sectionframe.translation() = m_sectioncenter;
        }
	}

	void ANSUR_section::checkmetadata(piper::hbm::HumanBodyModel& model) const {
		// landmarks
		std::vector<std::string> listlandmarks;
		listlandmarks.insert(listlandmarks.end(), m_dist_axis.begin(), m_dist_axis.end());
		listlandmarks.insert(listlandmarks.end(), m_prox_axis.begin(), m_prox_axis.end());
		for (auto const& landmark : listlandmarks) {
			std::vector<std::string> syn;
			if (anatomydb::isLandmark(landmark))
				syn = anatomydb::getSynonymList(landmark);
			else
				syn.push_back(landmark);
			for (auto const& cur : syn) {
				if (model.metadata().hasLandmark(cur)) {
					break;
				}
				std::stringstream str;
				str << "[FAILED] Definition of ANSUR section: " << endl;
				str << "For dimension " << m_name << ": Landmark " << landmark << " or synonym is not defined." << endl;
				throw std::runtime_error(str.str().c_str());
			}
		}
		// generic metadata
		std::vector<std::string> listgenericmetadata;
		listgenericmetadata.insert(listgenericmetadata.end(), m_skinregion.begin(), m_skinregion.end());
		for (auto const& genemetadata : listgenericmetadata) {
			if (!model.metadata().hasGenericmetadata(genemetadata)) {
				std::stringstream str;
				str << "[FAILED] Definition of ANSUR section: " << endl;
				str << "For dimension " << m_name << ": Genericmetadata " << genemetadata << " is not defined." << endl;
				throw std::runtime_error(str.str().c_str());
			}
		}
		// frame entity
		anatomydb::FrameFactory & ff = anatomydb::FrameFactory::instance();
		std::vector<std::string> listframeentity;
		listframeentity.push_back(m_nameframe);
		for (auto const& cur : listframeentity) {
			if (cur != "global") {
				if (!ff.isFrameRegistered(cur)) {
					std::stringstream str;
					str << "[FAILED] Definition of ANSUR section: " << endl;
					str << "For dimension " << m_name << ": Entity frame " << cur << " is not defined." << endl;
					throw std::runtime_error(str.str().c_str());
				}
			}
		}
	}

	void ANSUR_section::setSkinRegion(std::vector<std::string> const& regionnames) {
		m_skinregion = regionnames;
		m_isRegionDefined = false;
	}

	double ANSUR_section::getValue(ANSUR_Dimension_Type const& type) const {
		double value = 0;
		if (m_contour.cols() > 0) {
			if (type == ANSUR_Dimension_Type::CIRC) {
				//compute circumference value
				for (int n = 0; n < m_contour.cols() - 1; ++n)
					value += (m_contour.col(n) - m_contour.col(n + 1)).norm();
			}
		}
		return value;
	}


}
