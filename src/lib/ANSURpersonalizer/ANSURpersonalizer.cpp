#include "ANSURpersonalizer.h"

#include "anatomyDB/query.h"
#include "anatomyDB/FrameFactory.h"

void ANSURpersonalizer::readANSUR_section(std::string file) {
	m_ansursection.clear();
	tinyxml2::XMLDocument model;
	model.LoadFile(file.c_str());
	if (model.Error()) {
		std::stringstream str;
		str << "Failed to load model file: " << file << std::endl;
		if (model.ErrorName())	    str << model.ErrorName() << std::endl;
		if (model.GetErrorStr1())	str << model.GetErrorStr1() << std::endl;
		if (model.GetErrorStr2())	str << model.GetErrorStr2() << std::endl;
		throw std::runtime_error(str.str().c_str());
	}

	tinyxml2::XMLElement* element;

	// section definition
	m_ansursection.clear();
	element = model.FirstChildElement("ANSUR_dimension")->FirstChildElement("section");
	while (element != nullptr) {
		std::cout << " i al read section " << std::endl;
		ANSUR_section dim(element);
		std::pair<ANSUR_sectionCont::iterator, bool> ret = m_ansursection.insert(std::make_pair(dim.name(), dim));
		if (!ret.second)
			std::cerr << "[WARNING] Duplicated ANSUR section ignored: " << dim.name() << std::endl;
		element = element->NextSiblingElement("section");
	}
	// dimensions
	element = model.FirstChildElement("ANSUR_dimension")->FirstChildElement("dimension");
	while (element != nullptr) {
		ANSUR_dimension dim(element);
		std::pair<ANSUR_dimensionCont::iterator, bool> ret = m_ansurdimension.insert(std::make_pair(dim.name(), dim));
		if (!ret.second)
			std::cerr << "[WARNING] Duplicated ANSUR section ignored: " << dim.name() << std::endl;
		element = element->NextSiblingElement("dimension");
	}

	//
	std::cout << "antan2 0° : " << std::atan2(0, 1) * 180 / 3.141592653589793238462643 << std::endl;
	std::cout << "antan2 45° : " << std::atan2(1, 1) * 180 / 3.141592653589793238462643 << std::endl;
	std::cout << "antan2 90° : " << std::atan2(1, 0) * 180 / 3.141592653589793238462643 << std::endl;
	std::cout << "antan2 135° : " << std::atan2(1, -1) * 180 / 3.141592653589793238462643 << std::endl;
	std::cout << "antan2 180° : " << std::atan2(0, -1) * 180 / 3.141592653589793238462643 << std::endl;
	std::cout << "antan2 225° : " << std::atan2(-1, -1) * 180 / 3.141592653589793238462643 << std::endl;
	std::cout << "antan2 270° : " << std::atan2(-1, 0) * 180 / 3.141592653589793238462643 << std::endl;
	std::cout << "antan2 315° : " << std::atan2(-1, 1) * 180 / 3.141592653589793238462643 << std::endl;
	std::cout << "antan2 360° : " << std::atan2(0, 1) * 180 / 3.141592653589793238462643 << std::endl;
}

void ANSURpersonalizer::check(hbm::HumanBodyModel& hbmref) {

    // get instance of frame factory
    anatomydb::FrameFactory & ff = anatomydb::FrameFactory::instance();
    
    // for each section, check metadata
    for (auto const& curdim : m_ansursection)
		curdim.second.checkmetadata(hbmref );
}



void ANSURpersonalizer::defineSections(hbm::HumanBodyModel& hbmref) {

    // check required metadata
    check(hbmref);

    // get instance of frame factory & fill landmark for frame factory
	anatomydb::FrameFactory & ff = anatomydb::FrameFactory::instance();
	hbm::Metadata::LandmarkCont ldk = hbmref.metadata().landmarks();
	for (auto const& cur : ldk) {
		std::string refname = cur.first;
		if (anatomydb::exists(cur.first))
			refname = anatomydb::getReferenceName(cur.first);

		if (ff.landmark().find(refname) == ff.landmark().end())
			ff.landmark().add(cur.first, hbmref.metadata().landmark(cur.first).position(hbmref.fem()));
	}
	// determine points to support dimensions
	for (auto & curdim : m_ansursection) {
		curdim.second.definePlaneSection(hbmref);
		curdim.second.defineControlPoints(hbmref);	}

}

std::vector<std::string> ANSURpersonalizer::getListANSURSection() const {
    std::vector<std::string> listANSURsections;
    for (auto const& cur : m_ansursection)
        listANSURsections.push_back(cur.first);
    return listANSURsections;
}

std::vector<std::string> ANSURpersonalizer::getListANSURdimension() const {
	std::vector<std::string> listANSURdimensions;
	for (auto const& cur : m_ansurdimension)
		listANSURdimensions.push_back(cur.first);
	return listANSURdimensions;
}

std::vector<hbm::Coord> const& ANSURpersonalizer::getANSURcontrolpoints(std::string const& namedimension) const {
	ANSUR_sectionCont::const_iterator it = m_ansursection.find(namedimension);
	if (it != m_ansursection.end())
		return it->second.getControlPoints();
}

void ANSURpersonalizer::computeDimensions() {

	for (auto const& cur : m_ansurdimension) {
		std::vector<std::string>const & list = cur.second.getSectionNames();
		// check if sections are defined
		for (auto const& section : list) {
			if (m_ansursection.find(section) != m_ansursection.end()) {
				double value = cur.second.getValue(m_ansursection[section]);
				std::cout << cur.first << " - " << section << " : " << value << std::endl;
			}
			else {
				std::stringstream str;
				str << "Definition of ANSUR dimension: " << endl;
				str << "For dimension " << cur.first << ": the section " << section << " is not defined." << endl;
				throw std::runtime_error(str.str().c_str());
			}
		}
	}

}
