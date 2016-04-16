#include "ANSUR_section.h"

#include <iostream>
#include <fstream>

#include <tinyxml/tinyxml2.h>

#include "anatomyDB/query.h"
#include "anatomyDB/FrameFactory.h"

ANSUR_section::ANSUR_section() {}
ANSUR_section::~ANSUR_section() {}


ANSUR_section::ANSUR_section(std::string const& name, Type type)
	: m_name(name)
	, m_type(type)
{}

ANSUR_section::ANSUR_section(tinyxml2::XMLElement* element)
{
	parseXml(element);
}

std::string const& ANSUR_section::name() const
{
	return m_name;
}

double const& ANSUR_section::getValue() const
{
	return m_value;
}

std::vector<hbm::Coord> const& ANSUR_section::getControlPoints() const
{
	return m_controlpoints;
}

void ANSUR_section::parseXml(tinyxml2::XMLElement* element)
{
	m_name = element->Attribute("name");
	setType(element->Attribute("type"));
	hbm::parseValueCont(m_prox_axis, element->FirstChildElement("segment")->FirstChildElement("proximalLandmark"));
	hbm::parseValueCont(m_dist_axis, element->FirstChildElement("segment")->FirstChildElement("distalLandmark"));
	m_entitysegment = element->FirstChildElement("segment")->FirstChildElement("entity")->Attribute("name");
	m_entityframe = element->FirstChildElement("segment")->FirstChildElement("frame")->Attribute("name");
	m_axeWidth = getAxisName(element->FirstChildElement("segment")->FirstChildElement("frame")->FirstChildElement("axeWidth")->Attribute("name"));
	m_axeDepth = getAxisName(element->FirstChildElement("segment")->FirstChildElement("frame")->FirstChildElement("axeDepth")->Attribute("name"));
	m_axisSegment = getAxisName(element->FirstChildElement("segment")->FirstChildElement("frame")->FirstChildElement("axisSegment")->Attribute("name"));
	hbm::parseValueCont(m_skinpart, element->FirstChildElement("skinRegion"));
	std::stringstream elemValue(element->FirstChildElement("position")->GetText());
	elemValue >> m_position;
}

void ANSUR_section::setType(const char* type){
	if (!type)
		throw std::runtime_error("Unknown dimensions type");

	std::string typeStr(type);
	std::transform(typeStr.begin(), typeStr.end(), typeStr.begin(), ::tolower);
	if (!typeStr.compare("circ")){
		m_type = Type::CIRC;
		return;
	}

	throw std::runtime_error("Unknown dimensions type");
}

void ANSUR_section::definePlaneSection(piper::hbm::HumanBodyModel& model) {


	// define segment axis from landmarks
	Eigen::Vector3d axis;
	Eigen::Matrix3Xd prox;
	prox.resize(3, m_prox_axis.size());
	Eigen::Matrix3Xd dist;
	dist.resize(3, m_dist_axis.size());
	for (size_t n = 0; n < m_prox_axis.size(); ++n)
		prox.col(n) = model.metadata().landmark(m_prox_axis[n]).position(model.fem());
	for (size_t n = 0; n < m_dist_axis.size(); ++n)
		dist.col(n) = model.metadata().landmark(m_dist_axis[n]).position(model.fem());

	hbm::Coord distcenter = dist.rowwise().sum().array() / m_dist_axis.size();
	hbm::Coord proxcenter = prox.rowwise().sum().array() / m_prox_axis.size();
	axis = distcenter - proxcenter;
	double axisnorm = axis.norm();
	axis.normalize();

	// Define position along axis to define section
	hbm::Coord localcenter = proxcenter + axis * axisnorm * m_position;



	//compute entity frame
	anatomydb::FrameFactory & ff = anatomydb::FrameFactory::instance();
	anatomydb::Frame entityFrame;
	ff.computeFrame(m_entityframe, entityFrame);
	// move entity frame to position on axis
	entityFrame.translation() = hbm::Coord(0, 0, 0);

	// re-orient entityFrame Z with axis 
	size_t indaxeref = getAxisIndex(m_axisSegment);
	Eigen::Vector3d axisref = axis.cross(entityFrame.linear().col(indaxeref));
	axisref.normalize();
	double angle = acos(axis.dot(entityFrame.linear().col(indaxeref)));
	Eigen::AngleAxisd realign(-angle, axisref);
	Eigen::Isometry3d transformation;
	transformation.setIdentity();
	transformation = realign * transformation;
	Eigen::Isometry3d sectionframe = transformation * entityFrame;
	sectionframe.translation() = localcenter;
	Eigen::Isometry3d sectionframeInv = sectionframe.inverse();


	// define egde of elements of the skin segment
	hbm::VId skinnode, skine2d;
	std::vector<hbm::ElemDef> skinelemdef;
	std::vector<hbm::ElemDef> skinedge;
	hbm::VId vid;
	for (auto const& cur : m_skinpart) {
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
			skinedge.push_back(curedge);
		}
	}
	std::sort(skinedge.begin(), skinedge.end(), hbm::OrderElemDef());
	auto last = std::unique(skinedge.begin(), skinedge.end(), hbm::TestEqualElemDef);
	skinedge.erase(last, skinedge.end());

	Eigen::Matrix<double, 8, Eigen::Dynamic> coordnodes; // rows: nid1, nid2, x1, y1, z1, x2, y2, z2
	coordnodes.resize(8, skinedge.size());
	int count = 0;
	for (auto const& cur : skinedge) {
		coordnodes(0, count) = cur[0];
		coordnodes(1, count) = cur[1];
		coordnodes.col(count).segment(2, 3) = sectionframeInv * model.fem().getNode(cur[0]).get();
		coordnodes.col(count).segment(5, 3) = sectionframeInv * model.fem().getNode(cur[1]).get();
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


    std::ofstream myfile;
	std::string root = "D:/Users/Wan/DevCpp/01 - PIPER/TMP/";
	//std::string root = "E:/TMP/";
    std::string axisfile = root + m_name + "_axisfile.txt";
    myfile.open(axisfile);
    myfile << distcenter(0) << "," << distcenter(1) << "," << distcenter(2) << std::endl;
    myfile << proxcenter(0) << "," << proxcenter(1) << "," << proxcenter(2) << std::endl;
    myfile.close();


    std::string sectionframe2 = root + m_name + "_sectionframe.txt";
    myfile.open(sectionframe2);
    myfile << sectionframe.linear()(0, 0) << "," << sectionframe.linear()(0, 1) << "," << sectionframe.linear()(0, 2)
    	<< "," << sectionframe.translation()(0) << std::endl;
    myfile << sectionframe.linear()(1, 0) << "," << sectionframe.linear()(1, 1) << "," << sectionframe.linear()(1, 2)
    	<< "," << sectionframe.translation()(1) << std::endl;
    myfile << sectionframe.linear()(2, 0) << "," << sectionframe.linear()(2, 1) << "," << sectionframe.linear()(2, 2)
    	<< "," << sectionframe.translation()(2) << std::endl;
    myfile << "0,0,0,1" << std::endl;
    myfile.close();
    
    std::string fileskinnode = root + m_name + "_fileskinnode.txt";
    myfile.open(fileskinnode);
    for (size_t n = 0; n < coordnodes.cols(); ++n) {
    	myfile << coordnodes(2, n) << "," << coordnodes(3, n) << "," << coordnodes(4, n) << std::endl;
    	myfile << coordnodes(5, n) << "," << coordnodes(6, n) << "," << coordnodes(7, n) << std::endl;
    }
    myfile.close();


    std::string fileskinedge = root + m_name + "_fileedgenodes.txt";
    myfile.open(fileskinedge);
    for (size_t n = 0; n < I.size(); ++n) {
    	myfile << coordnodes(2, I(n)) << "," << coordnodes(3, I(n)) << "," << coordnodes(4, I(n)) << std::endl;
    	myfile << coordnodes(5, I(n)) << "," << coordnodes(6, I(n)) << "," << coordnodes(7, I(n)) << std::endl;
    }
    myfile.close();


    if (m_type == Type::CIRC) {
		// order Pt_inter
		std::vector<std::pair<size_t, double>> orderpair;
		for (int n = 0; n < I.size(); ++n) {
			std::pair<size_t, double> curpair = std::make_pair(n, std::atan2(Pt_inter.col(n)(1), Pt_inter.col(n)(0)));
			orderpair.push_back(curpair);
		}
		std::sort(orderpair.begin(), orderpair.end(), sort_pred());
		Eigen::Matrix3Xd Pt_inter_order;
		Pt_inter_order.resize(3, I.size());
		int countorder = 0;
		for (auto const& cur : orderpair) {
			Pt_inter_order.col(countorder) = Pt_inter.col(cur.first);
			countorder++;
		}

		//compute circumference value
		m_value = 0;
		for (int n = 0; n < I.size() - 1; ++n) {
			m_value += (Pt_inter_order.col(n) - Pt_inter_order.col(n + 1)).norm();
		}
		std::cout << m_name << " - " << m_value << std::endl;

		// determine the four controls points
		m_controlpoints.clear();
		int index;
		Pt_inter_order.row(0).maxCoeff(&index); // max X
		m_controlpoints.push_back(Pt_inter_order.col(index));
		Pt_inter_order.row(0).minCoeff(&index); // min X
		m_controlpoints.push_back(Pt_inter_order.col(index));
		Pt_inter_order.row(1).maxCoeff(&index); // max Y
		m_controlpoints.push_back(Pt_inter_order.col(index));
		Pt_inter_order.row(1).minCoeff(&index); // min Y
		m_controlpoints.push_back(Pt_inter_order.col(index));
		// add center of section
		m_controlpoints.push_back(hbm::Coord(0.0, 0.0, 0.0));

        std::string controlpoints = root + m_name + "_controlpoints.txt";
        myfile.open(controlpoints);
        for (size_t n = 0; n < m_controlpoints.size(); ++n) {
            myfile << m_controlpoints[n](0) << "," << m_controlpoints[n](1) << "," << m_controlpoints[n](2) << std::endl;
        }
        myfile.close();
        
		// add center of section
		m_controlpoints.clear();
		hbm::Coord center = hbm::Coord(0.0, 0.0, 0.0);
		m_controlpoints.push_back(sectionframe * center);

        Pt_inter_order.row(0).maxCoeff(&index); // max X
		m_controlpoints.push_back(sectionframe*Pt_inter_order.col(index));
		Pt_inter_order.row(0).minCoeff(&index); // min X
		m_controlpoints.push_back(sectionframe*Pt_inter_order.col(index));
		Pt_inter_order.row(1).maxCoeff(&index); // max Y
		m_controlpoints.push_back(sectionframe*Pt_inter_order.col(index));
		Pt_inter_order.row(1).minCoeff(&index); // min Y
		m_controlpoints.push_back(sectionframe*Pt_inter_order.col(index));



        std::string fileskininter = root + m_name + "_fileskininter.txt";
		myfile.open(fileskininter);
		for (size_t n = 0; n < I.size(); ++n) {
			myfile << Pt_inter_order(0, n) << "," << Pt_inter_order(1, n) << "," << Pt_inter_order(2, n) << std::endl;
		}
		myfile.close();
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
