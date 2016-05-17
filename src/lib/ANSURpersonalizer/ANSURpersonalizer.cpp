#include "ANSURpersonalizer.h"

#include "anatomyDB/query.h"
#include "anatomyDB/FrameFactory.h"

ANSURpersonalizer::ANSURpersonalizer(hbm::HumanBodyModel& hbmref)
	: m_hbm(hbmref)
{
	// get instance of frame factory & fill landmark for frame factory
	anatomydb::FrameFactory & ff = anatomydb::FrameFactory::instance();
	hbm::Metadata::LandmarkCont ldk = m_hbm.metadata().landmarks();
	for (auto const& cur : ldk) {
		std::string refname = cur.first;
		if (anatomydb::exists(cur.first))
			refname = anatomydb::getReferenceName(cur.first);

		if (ff.landmark().find(refname) == ff.landmark().end())
			ff.landmark().add(cur.first, m_hbm.metadata().landmark(cur.first).position(m_hbm.fem()));
	}
}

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
}

void ANSURpersonalizer::check() {

    
    // for each section, check metadata
    for (auto const& curdim : m_ansursection)
		curdim.second.checkmetadata(m_hbm);
}



void ANSURpersonalizer::computeBodySection() {
	// determine points to support dimensions
	for (auto & curdim : m_ansursection)
		curdim.second.defineBodySection(m_hbm);
}

void ANSURpersonalizer::computeControlPoints() {
	// determine points to support dimensions
	for (auto & curdim : m_ansursection)
		curdim.second.defineControlPoints(m_hbm);
}

void ANSURpersonalizer::computeControlPoints(std::string const& sectionname) {
	m_ansursection[sectionname].defineControlPoints(m_hbm);
}

std::vector<std::string const> ANSURpersonalizer::getListANSURSection() const {
    std::vector<std::string const> listANSURsections;
    for (auto const& cur : m_ansursection)
        listANSURsections.push_back(cur.first);
    return listANSURsections;
}

std::vector<std::pair<std::string, ANSUR_Dimension_Type>> ANSURpersonalizer::getListANSURdimension() const {
    std::vector<std::pair<std::string, ANSUR_Dimension_Type>> listANSURdimensions;
    for (auto const& cur : m_ansurdimension) {
        std::pair<std::string, ANSUR_Dimension_Type> curpair(cur.first, cur.second.getType());
        listANSURdimensions.push_back(curpair);
    }
	return listANSURdimensions;
}

std::vector<hbm::Coord> const& ANSURpersonalizer::getBodySectioncontrolpoints(std::string const& namedimension) const {
	ANSUR_sectionCont::const_iterator it = m_ansursection.find(namedimension);
	if (it != m_ansursection.end())
		return it->second.getControlPoints();
}

void ANSURpersonalizer::computeDimensions() {

	for (auto const& cur : m_ansurdimension) {
		std::vector<std::string const>const & list = cur.second.getSectionNames();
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

ANSUR_section& ANSURpersonalizer::getBodySection(std::string const& sectionname) {
	return m_ansursection[sectionname];
}

ANSUR_section const& ANSURpersonalizer::getBodySection(std::string const& sectionname) const {
    if (m_ansursection.find(sectionname) != m_ansursection.end()) {
        return m_ansursection.at(sectionname);
    }
}

ANSUR_dimension& ANSURpersonalizer::getBodyDimension(std::string const& dimname) {
    if (m_ansurdimension.find(dimname) != m_ansurdimension.end()) {
        return m_ansurdimension.at(dimname);
    }
}

ANSUR_dimension const& ANSURpersonalizer::getBodyDimension(std::string const& dimname) const {
    if (m_ansurdimension.find(dimname) != m_ansurdimension.end()) {
        return m_ansurdimension.at(dimname);
    }
}


void ANSURpersonalizer::computeBodySection(std::string const& sectionname) {
	m_ansursection[sectionname].defineBodySection(m_hbm);
}

void ANSURpersonalizer::clear() {
	m_ansursection.clear();
	m_ansurdimension.clear();
}

void ANSURpersonalizer::setModel(hbm::HumanBodyModel& hbmref) {
	m_hbm = hbmref;
}


void ANSURpersonalizer::deleteBodysection(std::string const& name) {
	if (m_ansursection.find(name) != m_ansursection.end()) {
		m_ansursection.erase(name);
	}
	for (auto & cur : m_ansurdimension)
		cur.second.removeBodysection(name);
}

bool ANSURpersonalizer::renameBodysection(std::string const& oldname, std::string const& newname) {
	if (m_ansursection.find(newname) != m_ansursection.end())
		return false;
	if (m_ansursection.find(oldname) == m_ansursection.end())
		return false;
	else {
		addNewBodySection(newname);
		m_ansursection[newname] = m_ansursection[oldname];
		m_ansursection[newname].setName(newname);
		m_ansursection.erase(oldname);
		for (auto & cur : m_ansurdimension) {
			std::vector<std::string const>& cursections = cur.second.getSectionNames();
			std::vector<std::string>::iterator it;
			it = std::find(cursections.begin(), cursections.end(), oldname);
			if (it != cursections.end()) {
				cur.second.removeBodysection(oldname);
				cur.second.setBodysection(newname);
			}
		}
	}
	return true;
}

bool ANSURpersonalizer::addNewBodySection(std::string const& name) {
	if (m_ansursection.find(name) == m_ansursection.end()) {
		m_ansursection[name] = ANSUR_section(name);
		return true;
	}
	else return false;
}

std::vector<std::string const> const& ANSURpersonalizer::getAssociatedBodySection(std::string const& bodydim) const {
	if (m_ansurdimension.find(bodydim) != m_ansurdimension.end())
		return m_ansurdimension.at(bodydim).getSectionNames();
	else {
		std::vector<std::string const> empty;
		return empty;
	}
}

double ANSURpersonalizer::getBodySectionValue(std::string const& sectionname, ANSUR_Dimension_Type type) const {
	if (m_ansursection.find(sectionname) != m_ansursection.end())
		return m_ansursection.at(sectionname).getValue(type);
	else return 0;
}




