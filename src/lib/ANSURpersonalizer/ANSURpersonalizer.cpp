#include "ANSURpersonalizer.h"

#include "anatomyDB/query.h"
#include "anatomyDB/FrameFactory.h"

void ANSURpersonalizer::readANSUR_section(std::string file) {
	m_ansurdim.clear();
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

	// GenericMetadata
	m_ansurdim.clear();
	element = model.FirstChildElement("ANSUR_dimension")->FirstChildElement("dimension");
	while (element != nullptr) {
		ANSUR_section dim(element);
		std::pair<ANSUR_sectionCont::iterator, bool> ret = m_ansurdim.insert(std::make_pair(dim.name(), dim));
		if (!ret.second)
			std::cerr << "[WARNING] Duplicated ANSUR dimension ignored: " << dim.name() << std::endl;
		element = element->NextSiblingElement("dimension");
	}
}

void ANSURpersonalizer::check(hbm::HumanBodyModel& hbmref) {

    // get instance of frame factory
    anatomydb::FrameFactory & ff = anatomydb::FrameFactory::instance();
    
    // for each dimension, check metadata
    for (auto const& curdim : m_ansurdim) {
    	std::string curnamedim = curdim.second.name();
    	// landmarks
    	std::vector<std::string> listlandmarks;
    	listlandmarks.insert(listlandmarks.end(), curdim.second.m_dist_axis.begin(), curdim.second.m_dist_axis.end());
    	listlandmarks.insert(listlandmarks.end(), curdim.second.m_prox_axis.begin(), curdim.second.m_prox_axis.end());
    	for (auto const& landmark : listlandmarks) {
            std::vector<std::string> syn;
            if (anatomydb::isLandmark(landmark))
                syn = anatomydb::getSynonymList(landmark);
            else
                syn.push_back(landmark);
    		for (auto const& cur : syn) {
    			if (hbmref.metadata().hasLandmark(cur)) {
    				break;
    			}
                std::stringstream str;
                str << "[FAILED] Definition of ANSUR section: " << endl;
                str << "For dimension " << curnamedim << ": Landmark " << landmark << " or synonym is not defined." << endl;
                throw std::runtime_error(str.str().c_str());
    		}
    	}
    	// generic metadata
    	std::vector<std::string> listgenericmetadata;
    	listgenericmetadata.insert(listgenericmetadata.end(), curdim.second.m_skinpart.begin(), curdim.second.m_skinpart.end());
    	for (auto const& genemetadata : listgenericmetadata) {
            if (!hbmref.metadata().hasGenericmetadata(genemetadata)) {
                std::stringstream str;
                str << "[FAILED] Definition of ANSUR section: " << endl;
                str << "For dimension " << curnamedim << ": Genericmetadata " << genemetadata << " is not defined." << endl;
                throw std::runtime_error(str.str().c_str());
            }
    	}
    	// segment entity
    	std::vector<std::string> listentity;
    	listentity.push_back(curdim.second.m_entitysegment);
    	for (auto const& entity : listentity) {
    		std::vector<std::string> syn = anatomydb::getSynonymList(entity);
    		for (auto const& cur : syn) {
    			if (hbmref.metadata().hasEntity(cur)) {
    				break;
    			}
                std::stringstream str;
                str << "[FAILED] Definition of ANSUR section: " << endl;
                str << "For dimension " << curnamedim << ": Entity " << entity << " or synonym is not defined." << endl;
                throw std::runtime_error(str.str().c_str());
    		}
    	}
    	// frame entity
    	std::vector<std::string> listframeentity;
    	listframeentity.push_back(curdim.second.m_entityframe);
    	for (auto const& cur : listframeentity) {
            if (!ff.isFrameRegistered(cur)) {
                std::stringstream str;
                str << "[FAILED] Definition of ANSUR section: " << endl;
                str << "For dimension " << curnamedim << ": Entity frame " << cur << " is not defined." << endl;
                throw std::runtime_error(str.str().c_str());
            }
    	}
    }


}



void ANSURpersonalizer::apply(hbm::HumanBodyModel& hbmref) {

    // check required metadata
    check(hbmref);

    // get instance of frame factory & fill landmark for frame factory
	anatomydb::FrameFactory & ff = anatomydb::FrameFactory::instance();
	hbm::Metadata::LandmarkCont ldk = hbmref.metadata().landmarks();
	for (auto const& cur : ldk) {
		if (ff.landmark().find(cur.first) == ff.landmark().end())
			ff.landmark().add(cur.first, hbmref.metadata().landmark(cur.first).position(hbmref.fem()));
	}
	// determine points to support dimensions
	for (auto & curdim : m_ansurdim) {
		curdim.second.definePlaneSection(hbmref);
	}

}

std::vector<std::string> ANSURpersonalizer::getListANSURSection() const {
    std::vector<std::string> listANSURsections;
    for (auto const& cur : m_ansurdim)
        listANSURsections.push_back(cur.first);
    return listANSURsections;
}

std::vector<hbm::Coord> const& ANSURpersonalizer::getANSURcontrolpoints(std::string const& namedimension) const {
	ANSUR_sectionCont::const_iterator it = m_ansurdim.find(namedimension);
	if (it != m_ansurdim.end())
		return it->second.getControlPoints();
}
