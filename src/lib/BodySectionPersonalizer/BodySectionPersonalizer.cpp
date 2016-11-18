#include "BodySectionPersonalizer.h"

#include "anatomyDB/query.h"
#include "anatomyDB/FrameFactory.h"

#include "KrigingPiperInterface.h"

#include "version.h"



using namespace piper::bodypersonalizer;

BodySectionPersonalizer::BodySectionPersonalizer(piper::hbm::HumanBodyModel* hbmref)
    : m_hbm(hbmref),
    m_optionScaleSkeleton(true),
    m_controlpointsid(""),
    m_targetHeight(0.0),
    m_scalefactorHeight(1.0)

{
    init();
}

void BodySectionPersonalizer::serialize(tinyxml2::XMLElement* parentElement) const {
    tinyxml2::XMLElement* xmlBodySection = parentElement->GetDocument()->NewElement("BodySectionDimension");
    parentElement->InsertEndChild(xmlBodySection);
    if (m_bodysegment.size() > 0) {
        for (auto const& cur : m_bodysegment)
            cur.second.serialize(xmlBodySection);
    }
    if (m_bodysection.size() > 0) {
        for (auto const& cur : m_bodysection)
            cur.second.serialize(xmlBodySection);
    }
    if (m_bodydimension.size() > 0) {
        for (auto const& cur : m_bodydimension)
            cur.second.serialize(xmlBodySection);
    }


}

void BodySectionPersonalizer::parseXml(tinyxml2::XMLElement* parentElement) {
    if (parentElement->FirstChildElement("BodySectionDimension") == nullptr)
        return;

    m_bodysegment.clear();
    m_bodysection.clear();
    m_bodydimension.clear();
    m_bodysectiontarget.clear();

    tinyxml2::XMLElement* element;
    // segment definition
    element = parentElement->FirstChildElement("BodySectionDimension")->FirstChildElement("segment");
    while (element != nullptr) {
        BodySegment seg(element);
        std::pair<BodySegmentCont::iterator, bool> ret = m_bodysegment.insert(std::make_pair(seg.name(), seg));
        if (!ret.second)
            std::cerr << "[WARNING] Duplicated Body segment ignored: " << seg.name() << std::endl;
        element = element->NextSiblingElement("segment");
    }

    // section definition
    element = parentElement->FirstChildElement("BodySectionDimension")->FirstChildElement("section");
    while (element != nullptr) {
        BodySection dim(element);
        std::pair<BodySectionCont::iterator, bool> ret = m_bodysection.insert(std::make_pair(dim.name(), dim));
        if (!ret.second)
            std::cerr << "[WARNING] Duplicated Body section ignored: " << dim.name() << std::endl;
        element = element->NextSiblingElement("section");
    }

    // dimensions
    element = parentElement->FirstChildElement("BodySectionDimension")->FirstChildElement("dimension");
    while (element != nullptr) {
        BodySectionDimension dim(element);
        std::pair<BodySectionDimensionCont::iterator, bool> ret = m_bodydimension.insert(std::make_pair(dim.name(), dim));
        if (!ret.second)
            std::cerr << "[WARNING] Duplicated Body section dimension ignored: " << dim.name() << std::endl;
        element = element->NextSiblingElement("dimension");
    }
    if (parentElement->FirstChildElement("BodySectionDimension")->FirstChildElement("controlpoint")!=nullptr)
        m_controlpointsid = parentElement->FirstChildElement("BodySectionDimension")->FirstChildElement("controlpoint")->GetText();
    // check if body dimensions refer to existing body sections
    if (m_bodydimension.size() > 0) {
        std::map<std::string, std::vector<std::string>> errorsection;
        for (auto const& cur : m_bodydimension) {
            std::map<std::string, double> const& sectionweights = cur.second.getSections();
            std::vector<std::string> const sections = cur.second.getSectionNames();
            if (sectionweights.size() > 0) {
                for (auto const& cursection : sectionweights) {
                    if (m_bodysection.find(cursection.first) == m_bodysection.end())
                        errorsection[cur.first].push_back(cursection.first);
                    else
                        m_bodysection.at(cursection.first).setBodyDimension(cur.first, cursection.second);
                }
            }
        }
        if (errorsection.size() > 0) {
            m_bodydimension.clear();
            m_bodysection.clear();
            m_bodysectiontarget.clear();
            std::stringstream ss;
            ss << "Error while importing body sections file: " << std::endl;
            for (auto const& cur : errorsection) {
                for (auto const& cursection : cur.second)
                    ss << "Body Section " << cursection << "in Body Dimension " << cur.first << " is not defined; " << std::endl;
            }
            throw std::runtime_error(ss.str());
        }
    }
}

void BodySectionPersonalizer::exportBodySection(std::string file) {
    // build tinyxml document
    tinyxml2::XMLDocument xmlDocument;

    xmlDocument.InsertEndChild(xmlDocument.NewDeclaration());
    //    model.InsertEndChild(model.NewUnknown("DOCTYPE piper SYSTEM \"target.dtd\""));

    tinyxml2::XMLElement* xmlTarget = xmlDocument.NewElement("piper-bodysection");
    std::ostringstream version;
    version << PIPER_VERSION_MAJOR << "." << PIPER_VERSION_MINOR << "." << PIPER_VERSION_PATCH;
    xmlTarget->SetAttribute("version", version.str().c_str());
    xmlDocument.InsertEndChild(xmlTarget);

    serialize(xmlDocument.RootElement());

    // write tinyxml document
    xmlDocument.SaveFile(file.c_str());
    if (xmlDocument.Error()) {
        std::stringstream ss;
        ss << "Error while saving body sections file: " << file << std::endl;
        if (xmlDocument.ErrorName())    ss << xmlDocument.ErrorName() << std::endl;
        if (xmlDocument.GetErrorStr1()) ss << xmlDocument.GetErrorStr1() << std::endl;
        if (xmlDocument.GetErrorStr2()) ss << xmlDocument.GetErrorStr2() << std::endl;
        throw std::runtime_error(ss.str());
    }
}

void BodySectionPersonalizer::importBodySection(std::string file) {
    m_bodysection.clear();
    m_bodydimension.clear();
    m_bodysectiontarget.clear();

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
    parseXml(model.RootElement());


}

void BodySectionPersonalizer::check() {
    // for each section & segment, check metadata
    for (auto & curdim : m_bodysection)
        curdim.second.checkmetadata(m_hbm);
    for (auto & curdim : m_bodysegment)
        curdim.second.checkmetadata(m_hbm);
        str << "[FAILED] Definition of Body section: " << std::endl;
        str << "Unkow contrl point set " << m_controlpointsid << "in hbm metadata." << endl;
        throw std::runtime_error(str.str().c_str());
        return;
    }

}

bool BodySectionPersonalizer::checkHeightMetadata() {
    if (m_hbm != nullptr) {
        if (m_hbm->metadata().anthropometry().height.value() != 0.0)
            return true;
    }
    return false;
}


void BodySectionPersonalizer::computeBodySection() {
    // determine points to support dimensions
    for (auto & curdim : m_bodysection)
        curdim.second.defineBodySection(m_hbm, m_bodysegment.at(curdim.second.bodySegment()));
}

void BodySectionPersonalizer::computeControlPoints() {
    // determine points to support dimensions
    for (auto & curdim : m_bodysection)
        curdim.second.defineControlPoints();
    updateTargets();
}

void BodySectionPersonalizer::computeControlPoints(std::string const& sectionname) {
    m_bodysection.at(sectionname).defineControlPoints();
    updateTargets(sectionname);
}

bool BodySectionPersonalizer::isDefined() const {
    return (m_bodysection.size() > 0);
}

std::vector<std::string> BodySectionPersonalizer::getListBodySection() const {
    std::vector<std::string> listbodysections;
    for (auto const& cur : m_bodysection)
        listbodysections.push_back(cur.first);
    return listbodysections;
}

std::vector<std::string> BodySectionPersonalizer::getListBodySegment() const {
    std::vector<std::string> list;
    for (auto const& cur : m_bodysegment)
        list.push_back(cur.first);
    return list;
}


std::vector<std::pair<std::string, BodyDimensionType>> BodySectionPersonalizer::getListBodySectionDimension() const {
    std::vector<std::pair<std::string, BodyDimensionType>> listbodydimensions;
    if (m_bodydimension.size() > 0) {
        for (auto const& cur : m_bodydimension) {
            std::pair<std::string, BodyDimensionType> curpair(cur.first, cur.second.getType());
            listbodydimensions.push_back(curpair);
        }
    }
    return listbodydimensions;
}

//void BodySectionPersonalizer::computeDimensions() {
//
//	for (auto const& cur : m_bodydimension) {
//		std::vector<std::string const>const & list = cur.second.getSectionNames();
//		// check if sections are defined
//		for (auto const& section : list) {
//			if (m_bodysection.find(section) != m_bodysection.end()) {
//				double value = cur.second.getValue(m_bodysection.at(section));
//			}
//			else {
//				std::stringstream str;
//				str << "Definition of body section dimension: " << endl;
//				str << "For dimension " << cur.first << ": the section " << section << " is not defined." << endl;
//				throw std::runtime_error(str.str().c_str());
//			}
//		}
//	}
//
//
//
//
//}

BodySection& BodySectionPersonalizer::getBodySection(std::string const& sectionname) {
    if (m_bodysection.find(sectionname) != m_bodysection.end())
        return m_bodysection.at(sectionname);
    else
        throw std::runtime_error("Unknown body section: " + sectionname);
}

BodySection const& BodySectionPersonalizer::getBodySection(std::string const& sectionname) const {
    if (m_bodysection.find(sectionname) != m_bodysection.end())
        return m_bodysection.at(sectionname);
    else
        throw std::runtime_error("Unknown body section: " + sectionname);
}

BodySectionDimension& BodySectionPersonalizer::getBodyDimension(std::string const& dimname) {
    if (m_bodydimension.find(dimname) != m_bodydimension.end())
        return m_bodydimension.at(dimname);
    else
        throw std::runtime_error("Unknown body dimension: " + dimname);
}

BodySectionDimension const& BodySectionPersonalizer::getBodyDimension(std::string const& dimname) const {
    if (m_bodydimension.find(dimname) != m_bodydimension.end()) 
        return m_bodydimension.at(dimname);
    else 
        throw std::runtime_error("Unknown body dimension: " + dimname);
}


void BodySectionPersonalizer::computeBodySection(std::string const& sectionname) {
    if (m_bodysection.at(sectionname).bodySegment().size() > 0) {
        m_bodysection.at(sectionname).defineBodySection(m_hbm, m_bodysegment.at(m_bodysection.at(sectionname).bodySegment()));
        computeControlPoints(sectionname);
    }
}

void BodySectionPersonalizer::BodySection_setAnglerotationaxe(std::string const& sectionname, const double &value) {
    m_bodysection.at(sectionname).setRotationAngleAxial(value);
    computeBodySection(sectionname);
}

void BodySectionPersonalizer::BodySection_setAngletilt(std::string const& sectionname, const double &value) {
    m_bodysection.at(sectionname).setTiltangle(value);
    computeBodySection(sectionname);
}

void BodySectionPersonalizer::BodySection_setOptionAngularPosition(std::string const& sectionname, std::vector<double> const& values) {
    m_bodysection.at(sectionname).setcontrolPointsPosition(values);
    computeControlPoints(sectionname);
}

void BodySectionPersonalizer::BodySection_setOptionCenter(std::string const& sectionname, bool truefalse) {
    m_bodysection.at(sectionname).setControlPointatCenter(truefalse);
    computeControlPoints(sectionname);
}

void BodySectionPersonalizer::BodySection_setOptionMinMaxDepth(std::string const& sectionname, bool truefalse) {
    m_bodysection.at(sectionname).setControlPointatMinMaxDepth(truefalse);
    computeControlPoints(sectionname);
}
void BodySectionPersonalizer::BodySection_setOptionMinMaxWidth(std::string const& sectionname, bool truefalse) {
    m_bodysection.at(sectionname).setControlPointatMinMaxWidth(truefalse);
    computeControlPoints(sectionname);
}

void BodySectionPersonalizer::BodySection_setPosition(std::string const& sectionname, const double &value) {
    m_bodysection.at(sectionname).setPosition(value);
    computeBodySection(sectionname);
}

void BodySectionPersonalizer::BodySection_setSkinRegion(std::string const& sectionname, std::string const& regionname) {
    m_bodysection.at(sectionname).setSkinRegion(regionname);
    computeBodySection(sectionname);
}

void BodySectionPersonalizer::BodySection_setBodySegment(std::string const& sectionname, std::string const& segmentname) {
    m_bodysection.at(sectionname).setBodySegment(segmentname);
    computeBodySection(sectionname);
}


//void BodySectionPersonalizer::BodySection_setRefFrame(std::string const& sectionname, std::string const& framename) {
//    m_bodysection.at(sectionname).setRefFrameName(framename);
//    computeBodySection(sectionname);
//}

void BodySectionPersonalizer::BodySection_removeSkinRegion(std::string const& sectionname, std::string const& regionname) {
    m_bodysection.at(sectionname).removeSkinRegion(regionname);
    computeBodySection(sectionname);
}

void BodySectionPersonalizer::clear() {
    m_bodysegment.clear();
    m_bodysection.clear();
    m_bodydimension.clear();
    m_bodysectiontarget.clear();
    m_optionScaleSkeleton = true;
    m_controlpointsHeight_source.clear();
    m_controlpointsHeight_target.clear();
    m_kriging.clearSystemMatrix();
    m_controlpointsid = "";
}

void BodySectionPersonalizer::setModel(piper::hbm::HumanBodyModel* hbmref) {
    m_hbm = hbmref;
    init();
}


void BodySectionPersonalizer::deleteBodysection(std::string const& name) {
    if (m_bodysection.find(name) != m_bodysection.end()) {
        m_bodysection.erase(name);
        m_bodysectiontarget.erase(name);
    }
    for (auto & cur : m_bodydimension)
        cur.second.removeBodysection(name);
}

bool BodySectionPersonalizer::renameBodysection(std::string const& oldname, std::string const& newname) {
    if (m_bodysection.find(newname) != m_bodysection.end())
        return false;
    if (m_bodysection.find(oldname) == m_bodysection.end())
        return false;
    else {
        // rename body section
        addNewBodySection(newname);
        m_bodysection.at(newname) = m_bodysection.at(oldname);
        m_bodysection.at(newname).setName(newname);
        m_bodysection.erase(oldname);
        // rename body section target
        m_bodysectiontarget.at(newname) = m_bodysectiontarget.at(oldname);
        m_bodysectiontarget.at(newname).setName(newname);
        m_bodysectiontarget.erase(oldname);
        // update body section dim
        for (auto & cur : m_bodydimension) {
            std::vector<std::string> cursections = cur.second.getSectionNames();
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

bool BodySectionPersonalizer::addNewBodySection(std::string const& name) {
    if (m_bodysection.find(name) == m_bodysection.end()) {
        m_bodysection.insert(std::pair<std::string, BodySection>(name, BodySection(name)));
        m_bodysectiontarget.insert(std::pair<std::string, BodySectionTarget>(name, BodySectionTarget(name)));
        return true;
    }
    else return false;
}

std::map<std::string, double> const BodySectionPersonalizer::getAssociatedBodySection(std::string const& bodydim) const {
    std::map<std::string, double> returned;
    if (m_bodydimension.find(bodydim) != m_bodydimension.end())
        returned = m_bodydimension.at(bodydim).getSections();
    return returned;
}

bool BodySectionPersonalizer::addNewBodyDimension(std::string const& name, std::string const& type) {
    if (m_bodydimension.find(name) == m_bodydimension.end()) {
        m_bodydimension[name] = BodySectionDimension(name, type);
        return true;
    }
    else return false;
}

void BodySectionPersonalizer::deleteBodyDimension(std::string const& name) {
    if (m_bodydimension.find(name) != m_bodydimension.end()) {
        std::vector<std::string> const list = m_bodydimension[name].getSectionNames();
        if (list.size() > 0) {
            for (auto const cur : list) {
                m_bodysection.at(cur).removeBodyDimension(name);
                updateTargets(cur);
            }
        }
        m_bodydimension.erase(name);        
    }
}

bool BodySectionPersonalizer::renameBodyDimension(std::string const& oldname, std::string const& newname) {
    if (m_bodydimension.find(newname) != m_bodydimension.end())
        return false;
    if (m_bodydimension.find(oldname) == m_bodydimension.end())
        return false;
    else {
        addNewBodyDimension(newname, BodyDimensionType_str[(unsigned int)m_bodydimension[oldname].getType()]);
        m_bodydimension[newname] = m_bodydimension[oldname];
        m_bodydimension[newname].setName(newname);
        std::map<std::string, double> const& sections = m_bodydimension[newname].getSections();
        for (auto const& cur : sections) {
            m_bodysection.at(cur.first).removeBodyDimension(oldname);
            m_bodysection.at(cur.first).setBodyDimension(newname, cur.second);
        }
        m_bodydimension.erase(oldname);
    }
    return true;
}


double BodySectionPersonalizer::getBodySectionValue(std::string const& sectionname, BodyDimensionType type) const {
    if (m_bodysection.find(sectionname) != m_bodysection.end())
        return m_bodysection.at(sectionname).getValue(type);
    else return 0;
}


//void BodySectionPersonalizer::loadTargets(piper::hbm::TargetList& target) {
//	for (hbm::AnthropometricBodySectiontarget const& bodysectiondimtarget : target.anthropometricBodySection) {
//		if (m_bodydimension.find(bodysectiondimtarget.name) == m_bodydimension.end())
//			pInfo() << WARNING << "No body section dimension defined on HBM for the target " << bodysectiondimtarget.name;
//		std::vector<std::string const> const& listsection = m_bodydimension[bodysectiondimtarget.name].getSectionNames();
//		for (auto const& cur : listsection) {
//			if (m_bodysectiontarget.find(cur) != m_bodysectiontarget.end())
//				pInfo() << WARNING << "Body section  " << cur << " : overlaoad already defined target (" << bodysectiondimtarget.name << ").";
//			BodySectionTarget newtarget(cur);
//			newtarget.setTargetValue(bodysectiondimtarget.value());
//			m_bodysectiontarget[cur] = newtarget;
//		}
//	}
//}

std::vector<std::string> BodySectionPersonalizer::getListTargets() const {
    std::vector<std::string> listarget;
    if (m_bodysectiontarget.size() > 0) {
        for (auto const& cur : m_bodysectiontarget)
            listarget.push_back(cur.first);
    }
    return listarget;
}

void BodySectionPersonalizer::updateTargets(std::string const& bodysection) {
    m_bodysectiontarget[bodysection].reset();
    // compute scale factors associate with each body dim
    std::map<std::string, double> scalingfactors;
    for (auto const& cur : m_bodydimension) {
        if (cur.second.isTargetValueDefined() && cur.second.isBodySectionRefDefined()) {
            double targetvalue = cur.second.getValue();
            double currentvalue = m_bodysection.at(cur.second.getReferenceBodysection()).getValue(cur.second.getType());
            if (targetvalue != -1.0) //a target value is really defined
                scalingfactors[cur.first] = targetvalue / currentvalue;
        }
    }
    std::map<std::string, double> const& bodydimmass = m_bodysection.at(bodysection).getBodyDimensions();
    if (bodydimmass.size() > 0) {
        std::vector<double> scalefactors;
        std::vector<BodyDimensionType> types;
        double weight, currentvalue;
        for (auto const& curdim : bodydimmass) {
            if (m_bodydimension.at(curdim.first).isTargetValueDefined() && m_bodydimension.at(curdim.first).isBodySectionRefDefined()) {
                // get type
                types.push_back(m_bodydimension.at(curdim.first).getType());
                // get weight
                weight = curdim.second;
                // get current value
                currentvalue = m_bodysection.at(bodysection).getValue(m_bodydimension.at(curdim.first).getType());
                // determine scale factors
                if (weight == 1.0)
                    scalefactors.push_back(m_bodydimension.at(curdim.first).getValue() / currentvalue);
                else
                    scalefactors.push_back(scalingfactors.at(curdim.first) * weight);
            }
        }
        // update target definition
        if (scalefactors.size() > 0) {
            if (m_optionScaleSkeleton)
                m_bodysectiontarget[bodysection].updateTargetBodySection(m_bodysection.at(bodysection), scalefactors, types, m_scalefactorHeight);
            else
                m_bodysectiontarget[bodysection].updateTargetBodySection(m_bodysection.at(bodysection), scalefactors, types);
        }
    }
}

void BodySectionPersonalizer::updateTargets() {
    for (auto & cur : m_bodysectiontarget)
        updateTargets(cur.first);
    if (m_optionScaleSkeleton && m_scalefactorHeight != 1.0)
        if (m_controlpointsHeight_target.size() > 0) {
            m_controlpointsHeight_target = m_controlpointsHeight_source;
            for (auto & cur : m_controlpointsHeight_target)
                cur = cur * m_scalefactorHeight;
        }
}

BodySectionTarget const& BodySectionPersonalizer::getBodySectionTarget(std::string const& targetname) const {
    if (m_bodysectiontarget.find(targetname) != m_bodysectiontarget.end())
        return m_bodysectiontarget.at(targetname);
    else
        throw std::runtime_error("Unknown target body section: " + targetname);
}

BodySectionTarget& BodySectionPersonalizer::getBodySectionTarget(std::string const& targetname) {
    if (m_bodysectiontarget.find(targetname) != m_bodysectiontarget.end())
        return m_bodysectiontarget.at(targetname);
    else
        throw std::runtime_error("Unknown target body section: " + targetname);
}

void BodySectionPersonalizer::initTargets() {
    // define a body section target for each body section
    for (auto const& cur : m_bodysection) {
        m_bodysectiontarget[cur.first] = BodySectionTarget(cur.first);
    }
    computeBodySection();
    computeControlPoints();
    updateTargets();

}

void BodySectionPersonalizer::setBodySectionRef(std::string const& nameBodydim, std::string const& nameBodysection) {
    getBodyDimension(nameBodydim).setReferenceBodysection(nameBodysection);
    addBodySectiondim(nameBodydim, nameBodysection);
    updateTargets();
}

void BodySectionPersonalizer::removeBodySectionRef(std::string const& nameBodydim) {
    getBodyDimension(nameBodydim).removeReferenceBodysection();
    // remove all body sections
    if (m_bodysection.size() > 0) {
        for (auto & cur : m_bodysection) {
            cur.second.removeBodyDimension(nameBodydim);
        }
    }
    updateTargets();
}

void BodySectionPersonalizer::addBodySectiondim(std::string const& nameBodydim, std::string const& nameBodysection, double const& weight) {
    if (getBodyDimension(nameBodydim).getSections().find(nameBodysection) == getBodyDimension(nameBodydim).getSections().end()) {
        getBodyDimension(nameBodydim).setBodysection(nameBodysection, weight);
        getBodySection(nameBodysection).setBodyDimension(nameBodydim, weight);
        updateTargets(nameBodysection);
    }
}

void BodySectionPersonalizer::setBodysectiondimWeight(std::string const& nameBodydim, std::string const& nameBodysection, double const& weight) {
    getBodyDimension(nameBodydim).setBodysection(nameBodysection, weight);
    getBodySection(nameBodysection).setBodyDimension(nameBodydim, weight);
    updateTargets(nameBodysection);
}


void BodySectionPersonalizer::removeBodySectiondim(std::string const& nameBodydim, std::string const& nameBodysection) {
    getBodyDimension(nameBodydim).removeBodysection(nameBodysection);
    getBodySection(nameBodysection).removeBodyDimension(nameBodydim);
    updateTargets(nameBodysection);
}

void BodySectionPersonalizer::BodyDimension_setTargetValue(std::string const& nameBodydim, double const& value) {
    //std::vector<std::string> const listsection = m_bodydimension.at(nameBodydim).getSectionNames();
    if (m_bodydimension.find(nameBodydim) == m_bodydimension.end())
        m_bodydimension.at(nameBodydim).setTargetValue(value);
    else // it is a body segment target
        m_bodysegment.at(nameBodydim).setTargetValue(value);
    updateTargets();
}


void BodySectionPersonalizer::applyKriging(piper::hbm::Nodes& outputnodes) {
    KrigingPiperInterface kriging;
    std::vector<Coord> controlPointsSource, controlPointsTarget;
    for (auto const& cur : m_bodysection) {
        if (m_bodysectiontarget.at(cur.first).isDefined()) {
            controlPointsSource.insert(controlPointsSource.end(), cur.second.getControlPoints().begin(), cur.second.getControlPoints().end());
            controlPointsTarget.insert(controlPointsTarget.end(), m_bodysectiontarget.at(cur.first).getControlPoints().begin(), m_bodysectiontarget.at(cur.first).getControlPoints().end());
        }
    }
    if (m_optionScaleSkeleton) {
        controlPointsSource.insert(controlPointsSource.end(), m_controlpointsHeight_source.begin(), m_controlpointsHeight_source.end());
        controlPointsTarget.insert(controlPointsTarget.end(), m_controlpointsHeight_target.begin(), m_controlpointsHeight_target.end());
    }
    else { // get all enveloppe nodes for bone entities
        hbm::Metadata::EntityCont const& entities = m_hbm->metadata().entities();
        if (entities.size() > 0) {
            for (auto const& cur : entities) {
                // check if it is a bone entities
                if (anatomydb::isBone(cur.first)) {
                    VId vid = cur.second.getEnvelopNodes(m_hbm->fem());
                    // add vid as control points source & targets
                    for (VId::const_iterator it = vid.begin(); it != vid.end()-1; ++it) {
                        controlPointsSource.push_back(m_hbm->fem().getNode(*it).get());
                        controlPointsTarget.push_back(m_hbm->fem().getNode(*it).get());
                        ++it;
                    }
                }
            }
        }


    }
    kriging.setControlPoints(controlPointsSource, controlPointsTarget);
    kriging.compute(true, 0.001);
    kriging.applyDeformation(m_hbm->fem().getNodes(), &outputnodes);
}

void BodySectionPersonalizer::init() {
    // get instance of frame factory & fill landmark for frame factory
    anatomydb::FrameFactory & ff = anatomydb::FrameFactory::instance();
    hbm::Metadata::LandmarkCont ldk = m_hbm->metadata().landmarks();
    for (auto const& cur : ldk) {
        std::string refname = cur.first;
        if (anatomydb::exists(cur.first))
            refname = anatomydb::getReferenceName(cur.first);

        if (ff.landmark().find(refname) == ff.landmark().end())
            ff.landmark().add(cur.first, m_hbm->metadata().landmark(cur.first).position(m_hbm->fem()));
    }
    m_targetHeight = m_hbm->metadata().anthropometry().height.value();
    m_scalefactorHeight = 1.0;
    //
    m_optionScaleSkeleton = false;
    defineHeightcontrolPoints();
}

void BodySectionPersonalizer::setOptionScaleSkeleton(bool const& truefalse) {
    m_optionScaleSkeleton = truefalse;
    //check again to see if height metadata is defined
    if (m_optionScaleSkeleton)
        if (!checkHeightMetadata())
            m_optionScaleSkeleton = false;
    updateTargets();
}

bool const& BodySectionPersonalizer::optionScaleSkeleton() const {
    return m_optionScaleSkeleton;
}

bool BodySectionPersonalizer::setHeightcontrolPoints(std::string const& name) {
    if (m_hbm->metadata().hasInteractionControlPoint(name)) 
        m_controlpointsid = name;
    else
        m_controlpointsid = "";
    defineHeightcontrolPoints();
    return true;
}

std::string const& BodySectionPersonalizer::heightcontrolPoints() const {
    return m_controlpointsid;
}

void BodySectionPersonalizer::defineHeightcontrolPoints() {
    m_controlpointsHeight_source.clear();
    if (m_hbm->metadata().hasInteractionControlPoint(m_controlpointsid)) {
        m_hbm->metadata().interactionControlPoint(m_controlpointsid).getCoordControlPoint(m_hbm->fem(), m_controlpointsHeight_source);
        m_controlpointsHeight_target = m_controlpointsHeight_source;
    }
    else {
        m_controlpointsHeight_source.clear();
        m_controlpointsHeight_target.clear();
    }
}


void BodySectionPersonalizer::setTargetHeight(double const& value) {
    if (value == 0) {
        std::stringstream ss;
        ss << "The target hight must > 0 " << std::endl;
        throw std::runtime_error(ss.str());
    }
    m_targetHeight = value;
    m_scalefactorHeight = m_targetHeight / m_hbm->metadata().anthropometry().height.value();
    // update all targets
    updateTargets();
}

void BodySectionPersonalizer::BodyDimension_setType(std::string const& nameBodydim, BodyDimensionType const& dimtype) {
    BodyDimensionType oldtype = getBodyDimension(nameBodydim).getType();
    if (oldtype != dimtype) {
        getBodyDimension(nameBodydim).setType(dimtype);
        // update targets assocatied to this body dimension
        std::vector<std::string> const listsection = getBodyDimension(nameBodydim).getSectionNames();
        for (auto const& cur : listsection) {
            updateTargets(cur);
        }
    }
}

BodyDimensionType const& BodySectionPersonalizer::BodyDimension_getType(std::string const& nameBodydim) const {
    return getBodyDimension(nameBodydim).getType();
}



void BodySectionPersonalizer::getControlPoints(piper::hbm::VCoord& controlPointsSource, piper::hbm::VCoord& controlPointsTarget) {
    controlPointsSource.clear();
    controlPointsTarget.clear();
    for (auto const& cur : m_bodysection) {
        if (m_bodysectiontarget.at(cur.first).isDefined()) {
            controlPointsSource.insert(controlPointsSource.end(), cur.second.getControlPoints().begin(), cur.second.getControlPoints().end());
            controlPointsTarget.insert(controlPointsTarget.end(), m_bodysectiontarget.at(cur.first).getControlPoints().begin(), m_bodysectiontarget.at(cur.first).getControlPoints().end());
        }
    }
    if (m_optionScaleSkeleton) {
        controlPointsSource.insert(controlPointsSource.end(), m_controlpointsHeight_source.begin(), m_controlpointsHeight_source.end());
        controlPointsTarget.insert(controlPointsTarget.end(), m_controlpointsHeight_target.begin(), m_controlpointsHeight_target.end());
    }
    else { // get all enveloppe nodes for bone entities
        hbm::Metadata::EntityCont const& entities = m_hbm->metadata().entities();
        for (auto const& cur : entities) {
            // check if it is a bone entities
            if (anatomydb::isBone(cur.first)) {
                VId vid = cur.second.getEnvelopNodes(m_hbm->fem());
                size_t iter, step;
                size_t max_iter = vid.size();
                if (vid.size() <= 20)
                    step = 2;
                else {
                    step = 20;
                }
                // add vid as control points source & targets
                for (iter = 0; iter < max_iter; iter += step) {
                    controlPointsSource.push_back(m_hbm->fem().getNode(vid[iter]).get());
                    controlPointsTarget.push_back(m_hbm->fem().getNode(vid[iter]).get());
                }
            }
        }
    }
}

void BodySectionPersonalizer::initDeformation() {
    computeControlPoints();
    VCoord coord_source, coord_target;
    getControlPoints(coord_source, coord_target);

    m_kriging.clearSystemMatrix();
    m_kriging.setControlPoints(coord_source, coord_target);
    m_kriging.compute();
}


void BodySectionPersonalizer::applyDeformation(Nodes& srcNodes, Nodes* outputNodes) {
    m_kriging.applyDeformation(srcNodes, outputNodes);

}


BodySegment const& BodySectionPersonalizer::getBodySegment(std::string const& name) const {
    if (m_bodysegment.find(name) != m_bodysegment.end())
        return m_bodysegment.at(name);
    else
        throw std::runtime_error("Unknown body segment: " + name);

}

BodySegment& BodySectionPersonalizer::getBodySegment(std::string const& name) {
    if (m_bodysegment.find(name) != m_bodysegment.end())
        return m_bodysegment.at(name);
    else
        throw std::runtime_error("Unknown body segment: " + name);

}

void BodySectionPersonalizer::deleteBodySegment(std::string const& name) {
    if (m_bodysegment.find(name) != m_bodysegment.end()) {
        m_bodysegment.erase(name);
        // update body section
        for (auto & cur : m_bodysection)
            if (cur.second.bodySegment() == name) {
                cur.second.setBodySegment("");
                computeBodySection(cur.first);
            }
    }
}

bool BodySectionPersonalizer::renameBodySegment(std::string const& oldname, std::string const& newname) {
    if (m_bodysegment.find(newname) != m_bodysegment.end())
        return false;
    if (m_bodysegment.find(oldname) == m_bodysegment.end())
        return false;
    else {
        // rename body section
        addNewBodySegment(newname);
        m_bodysegment.at(newname) = m_bodysegment.at(oldname);
        m_bodysegment.at(newname).setName(newname);
        m_bodysegment.erase(oldname);
        // update body section
        for (auto & cur : m_bodysection)
            if (cur.second.bodySegment() == oldname)
                cur.second.setBodySegment(newname);
    }
    return true;
}

bool BodySectionPersonalizer::addNewBodySegment(std::string const& name) {
    if (m_bodysegment.find(name) == m_bodysegment.end()) {
        m_bodysegment.insert(std::pair<std::string, BodySegment>(name, BodySegment(name)));
        return true;
    }
    else return false;
}

void BodySectionPersonalizer::BodySegment_setProxLandmark(std::string const& segname, std::string const& landname) {
    getBodySegment(segname).addProxLandmarks(landname);
    for (auto & cur : m_bodysection) {
        if (cur.second.bodySegment() == segname)
            computeBodySection(cur.first);
    }
}

void BodySectionPersonalizer::BodySegment_setDistLandmark(std::string const& segname, std::string const& landname) {
    getBodySegment(segname).addDistLandmarks(landname);
    for (auto & cur : m_bodysection) {
        if (cur.second.bodySegment() == segname)
            computeBodySection(cur.first);
    }
}

void BodySectionPersonalizer::BodySegment_removeProxLandmark(std::string const& segname, std::string const& landname) {
    getBodySegment(segname).removeProxLandmarks(landname);
    for (auto & cur : m_bodysection) {
        if (cur.second.bodySegment() == segname)
            computeBodySection(cur.first);
    }
}

void BodySectionPersonalizer::BodySegment_removeDistLandmark(std::string const& segname, std::string const& landname) {
    getBodySegment(segname).removeDistLandmarks(landname);
    for (auto & cur : m_bodysection) {
        if (cur.second.bodySegment() == segname)
            computeBodySection(cur.first);
    }
}

double BodySectionPersonalizer::BodySegment_getValue(std::string const& segname) const {
    return getBodySegment(segname).getValue(m_hbm);
}

bool BodySectionPersonalizer::hasBodySegment(std::string const& name) const {
    return (m_bodysegment.find(name) != m_bodysegment.end());
}

bool BodySectionPersonalizer::hasBodySection(std::string const& name) const {
    return (m_bodysection.find(name) != m_bodysection.end());
}

bool BodySectionPersonalizer::hasBodyDimension(std::string const& name) const {
    return (m_bodydimension.find(name) != m_bodydimension.end());
}

