#include "Metadata.h"


#include "Contour.h"

#include <iostream>
#include <fstream>
#include <sstream>
#include <utility>
#include <set>


#include <tinyxml/tinyxml2.h>

#include "version.h"
#define PI 3.1415926535897932384626433832795
#include "Helper.h"

using namespace std;

namespace piper {
namespace hbm {

Metadata::Metadata() {
    clear();
}

void Metadata::clear()
{
    m_modelPath.clear();
    m_source.clear();
    m_mesh.clear();
    m_rules.clear();
    m_lengthUnit = units::Length::m;
    m_sourceFormat.clear();
    m_nameFormat.clear();
    m_landmarks.clear();
    m_controlPoints.clear();
    m_entities.clear();
    m_joints.clear();
    m_contacts.clear();
	m_hbmparameters.clear();
}

void Metadata::setSource(std::string const& formatrulesFile, std::string const& modelrulesFile, std::string const& sourceModelFile)
{
    clear();
    m_sourceFormat = formatrulesFile;
    m_rules = modelrulesFile;
    m_source = sourceModelFile;
}



std::string const& Metadata::modelPath() const
{
    return m_modelPath;
}

std::string Metadata::sourcePath() const
{
    return absolutePath(m_source);
}



std::string Metadata::rulePath() const
{
    return absolutePath(m_rules);
}

std::string Metadata::sourceFormat() const
{
    return absolutePath(m_sourceFormat);
}

std::string Metadata::meshPath() const
{
    return absolutePath(m_mesh);
}

void Metadata::setLengthUnit(std::string const& unit) {
    auto str_len = units::strToLength.find(unit);
    if (str_len == units::strToLength.end())
        throw std::runtime_error("Invalid unit");
    m_lengthUnit = str_len->second;
}

std::string Metadata::lengthUnitStr() const
{
    return units::lengthToStr.at(m_lengthUnit);
}

bool Metadata::addEntity(Entity const& entity)
{
    std::pair<EntityCont::iterator,bool> ret = m_entities.insert(std::make_pair(entity.name(), entity));
    return ret.second;
}

bool Metadata::hasEntity( const std::string& entityname) const {
	return (m_entities.find( entityname) != m_entities.end());
}

Entity const& Metadata::entity( const std::string& entityname) const {
		return m_entities.at(entityname);
}


EntityContact const& Metadata::contact( const std::string& contactname) const {
	return m_contacts.at(contactname);
}

bool Metadata::hasContact( const std::string& contactname) const {
	return (m_contacts.find( contactname) != m_contacts.end());
}

bool Metadata::addContact(EntityContact const& contact) {
	std::pair<ContactCont::iterator,bool> ret = m_contacts.insert(std::make_pair(contact.name(), contact));
	return ret.second;
}

EntityJoint const& Metadata::joint( const std::string& jointname) const {
	return m_joints.at(jointname);
}

bool Metadata::hasJoint( const std::string& jointname) const {
	return (m_joints.find( jointname) != m_joints.end());
}

bool Metadata::addJoint(EntityJoint const& joint) {
	std::pair<JointCont::iterator,bool> ret = m_joints.insert(std::make_pair(joint.name(), joint));
	return ret.second;
}

AnatomicalJoint const& Metadata::anatomicalJoint( const std::string& jointname) const {
    return m_anatomicalJoints.at(jointname);
}

bool Metadata::hasAnatomicalJoint( const std::string& jointname) const {
    return (m_anatomicalJoints.find( jointname) != m_anatomicalJoints.end());
}

bool Metadata::addAnatomicalJoint(AnatomicalJoint const& joint) {
    std::pair<AnatomicalJointCont::iterator,bool> ret = m_anatomicalJoints.insert(std::make_pair(joint.name(), joint));
    return ret.second;
}

Metadata::GenericMetadataCont const& Metadata::genericmetadatas() const
{
    return m_genmetadatas;
}

GenericMetadata& Metadata::genericmetadata(std::string const& name)
{
    // TODO check existence
    return m_genmetadatas.at(name);
}


Metadata::LandmarkCont const& Metadata::landmarks() const
{
    return m_landmarks;
}

Landmark& Metadata::landmark(std::string const& name)
{
    // TODO check existence
    return m_landmarks.at(name);
}

Metadata::InteractionControlPointCont & Metadata::interactionControlPoints()
{
    return m_controlPoints;
}

InteractionControlPoint& Metadata::getInteractionControlPoint(Id id)
{
    return m_controlPoints[id];
}

bool Metadata::hasInteractionControlPoint(Id id){
    return (m_controlPoints.find(id) != m_controlPoints.end());
}

bool Metadata::addInteractionControlPoint(InteractionControlPoint& ctrlPt){
    Id id;
    if(!ctrlPt.hasId()){
            std::cerr << "[ERROR] ControlPoint without id: " << std::endl; //TODO : generate ids for controlpoint with no ids
            return false;
    }
        else{
            id=ctrlPt.id();
            std::pair<InteractionControlPointCont::iterator,bool> ret = m_controlPoints.insert(std::make_pair(id,ctrlPt));
            if (!ret.second){
                std::cerr << "[WARNING] Duplicated controlPoints ignored: " << id << std::endl;
                return false;
            }
            return true;
        }
}

bool Metadata::hasGenericmetadata(const std::string& name) const {
    return (m_genmetadatas.find(name) != m_genmetadatas.end());
}

bool Metadata::addGenericmetadata(GenericMetadata const& genmetadata)
{
    std::pair<GenericMetadataCont::iterator, bool> ret = m_genmetadatas.insert(std::make_pair(genmetadata.name(), genmetadata));
    return ret.second;
}

bool Metadata::hasLandmark( const std::string& landmarkname) const {
	return (m_landmarks.find( landmarkname) != m_landmarks.end());
}

bool Metadata::addLandmark(Landmark const& landmark)
{
    std::pair<LandmarkCont::iterator,bool> ret = m_landmarks.insert(std::make_pair(landmark.name(), landmark));
    return ret.second;
}

void Metadata::updateModelPath(std::string const& file)
{
    boost::filesystem::path filePath(file);
    m_modelPath = boost::filesystem::absolute(filePath.parent_path()).string();
}

std::string Metadata::absolutePath(std::string const& p) const
{
    if (p.empty())
        return p;
    boost::filesystem::path path(p);
    if (path.is_absolute())
        return p;
    else {
        boost::filesystem::path absolutePath(m_modelPath);
        absolutePath /= path;
        return  absolutePath.string();
    }
}

void Metadata::setNameFormat( const std::string& name) {
	m_nameFormat = name;
}

std::string Metadata::getNameFormat() const {
	return m_nameFormat;
}

void Metadata::read(std::string file)
{
    clear();
    tinyxml2::XMLDocument model;
    model.LoadFile(file.c_str());
	if (model.Error()) {
		clear();
		std::stringstream str;
        str << "Failed to load model file: " << file << std::endl;
		if(model.ErrorName())	    str << model.ErrorName() << std::endl;
		if(model.GetErrorStr1())	str << model.GetErrorStr1() << std::endl;
		if(model.GetErrorStr2())	str << model.GetErrorStr2() << std::endl;
		throw std::runtime_error(str.str().c_str());
	}

    tinyxml2::XMLElement* element;

    // piper app version  which was used to write this file
    std::string version = model.FirstChildElement("piper")->Attribute("version");
    std::vector<std::string> tokens;
    boost::split(tokens, version, boost::is_any_of("."));

    // to be used internally, in parseXml() methods, if necessary
    unsigned int fileVersionMajor, fileVersionMinor;
    std::istringstream(tokens[0]) >> fileVersionMajor;
    std::istringstream(tokens[1]) >> fileVersionMinor;

    updateModelPath(file);

    // source
    element = model.FirstChildElement("piper")->FirstChildElement("source");
    if (element != nullptr && element->GetText()!=NULL)
        m_source = element->GetText();

    // mesh
    element = model.FirstChildElement("piper")->FirstChildElement("mesh");
    if (element != nullptr && element->GetText() != NULL)
        m_mesh = element->GetText();

	//model rules
    element = model.FirstChildElement("piper")->FirstChildElement("model_rules");
    if (element != nullptr && element->GetText() != NULL)
        m_rules = element->GetText();

	//format rules
    element = model.FirstChildElement("piper")->FirstChildElement("format_rules");
    if (element != nullptr){
        m_nameFormat = element->Attribute("format");
        if (element != nullptr && element->GetText() != NULL)
            m_sourceFormat = element->GetText();
    }


	// units
    element = model.FirstChildElement("piper")->FirstChildElement("units");
    setLengthUnit(element->Attribute("length"));

    // GenericMetadata
    m_genmetadatas.clear();
    element = model.FirstChildElement("piper")->FirstChildElement("genericmetadata");
    while (element != nullptr) {
        GenericMetadata g(element);
        std::pair<GenericMetadataCont::iterator, bool> ret = m_genmetadatas.insert(std::make_pair(g.name(), g));
        if (!ret.second)
            std::cerr << "[WARNING] Duplicated genericmetadata ignored: " << g.name() << std::endl;
        element = element->NextSiblingElement("genericmetadata");
    }
    
    // Landmarks
    m_landmarks.clear();
    element = model.FirstChildElement("piper")->FirstChildElement("landmark");
    while(element!=nullptr) {
        Landmark l(element);
        std::pair<LandmarkCont::iterator,bool> ret = m_landmarks.insert(std::make_pair(l.name(),l));
        if (!ret.second)
            std::cerr << "[WARNING] Duplicated landmark ignored: " << l.name() << std::endl;
        element = element->NextSiblingElement("landmark");
    }

    // ControlPoints
    m_controlPoints.clear();
    element = model.FirstChildElement("piper")->FirstChildElement("controlPoint");
    while(element!=nullptr) {
        InteractionControlPoint c;
        c.parseXml(element);
        Id id;
        if(!c.hasId())
            std::cerr << "[ERROR] ControlPoint without id: " << std::endl; //TODO : generate ids for controlpoint with no ids
        else{
            id=c.id();
            std::pair<InteractionControlPointCont::iterator,bool> ret = m_controlPoints.insert(std::make_pair(id,c));
            if (!ret.second)
                std::cerr << "[WARNING] Duplicated controlPoints ignored: " << id << std::endl;
        }
        element = element->NextSiblingElement("controlPoint");

    }

    // Entities
    m_entities.clear();
    element = model.FirstChildElement("piper")->FirstChildElement("entity");
    while(element!=nullptr) {
        Entity e(element);
        if (!addEntity(e))
            std::cerr << "[WARNING] Duplicated entity ignored: " << e.name() << std::endl;
        element = element->NextSiblingElement("entity");
    }

    // joints
    m_joints.clear();
    element = model.FirstChildElement("piper")->FirstChildElement("joint");
    while(element!=nullptr) {
        EntityJoint jt(element);
        if (!addJoint(jt))
            std::cerr << "[WARNING] Duplicated joint ignored: " << jt.name() << std::endl;
        element = element->NextSiblingElement("joint");
    }

    // anatomical joints
    m_anatomicalJoints.clear();
    element = model.FirstChildElement("piper")->FirstChildElement("anatomicalJoint");
    while(element!=nullptr) {
        AnatomicalJoint jt(element);
        if (!addAnatomicalJoint(jt))
            std::cerr << "[WARNING] Duplicated anatomical joint ignored: " << jt.name() << std::endl;
        element = element->NextSiblingElement("anatomicalJoint");
    }

	// contacts
    m_contacts.clear();
    element = model.FirstChildElement("piper")->FirstChildElement("contact");
    while(element!=nullptr) {
        EntityContact ct(element);
        if (!addContact(ct))
            std::cerr << "[WARNING] Duplicated contact ignored: " << ct.name() << std::endl;
        element = element->NextSiblingElement("contact");
    }

    // hbmparameters
	m_hbmparameters.clear();
	element = model.FirstChildElement("piper")->FirstChildElement("hbmParameter");
	while (element != nullptr) {
		HbmParameter param(element);
		if (!addHbmparameter(param))
			std::cerr << "[WARNING] Duplicated parameter ignored: " << param.name() << std::endl;
		element = element->NextSiblingElement("hbmParameter");
	}

}

void Metadata::write(const std::string &file)
{
   // compute new source and mesh, update modelPath
    boost::filesystem::path filePath(file);
    boost::filesystem::path sourcePath(this->sourcePath());
	boost::filesystem::path rulePath(this->rulePath());
	boost::filesystem::path formatrulePath(this->sourceFormat());
    m_mesh = filePath.stem().string()+".vtu";
	m_source = relativePath(sourcePath, filePath.parent_path()).string();
	m_rules = relativePath(rulePath, filePath.parent_path()).string();
	m_sourceFormat = relativePath(formatrulePath, filePath.parent_path()).string();

	updateModelPath(file);
	
	// build tinyxml document
    tinyxml2::XMLDocument model;
    tinyxml2::XMLElement* element;

    model.InsertEndChild(model.NewDeclaration());
    model.InsertEndChild(model.NewUnknown("DOCTYPE piper SYSTEM \"hbm.dtd\""));

    tinyxml2::XMLElement* xmlPiper = model.NewElement("piper");
    std::ostringstream version;
    version << PIPER_VERSION_MAJOR << "." << PIPER_VERSION_MINOR;
    xmlPiper->SetAttribute("version", version.str().c_str());
    model.InsertEndChild(xmlPiper);

    // source
    element = model.NewElement("source");
    //element->SetAttribute("format", FE_FORMAT_str[(size_t)sourceFormat()].c_str());
    element->SetText(m_source.c_str());
    xmlPiper->InsertEndChild(element);

    //mesh
    element = model.NewElement("mesh");
    element->SetText(m_mesh.c_str());
    xmlPiper->InsertEndChild(element);

	//rules
	element = model.NewElement("model_rules");
	element->SetText(m_rules.c_str());
    xmlPiper->InsertEndChild(element);

	//formatrules
	element = model.NewElement("format_rules");
	element->SetText(m_sourceFormat.c_str());
	element->SetAttribute("format",m_nameFormat.c_str());
    xmlPiper->InsertEndChild(element);

    // units
    element = model.NewElement("units");
    element->SetAttribute("length", units::lengthToStr.at(m_lengthUnit).c_str());
    xmlPiper->InsertEndChild(element);

    // entities
    for (EntityCont::const_iterator it = m_entities.begin(); it!=m_entities.end(); ++it) {
        element = model.NewElement("entity");
        it->second.serializeXml(element);
        xmlPiper->InsertEndChild(element);
    }

	//joints
    for (JointCont::const_iterator it = m_joints.begin(); it!=m_joints.end(); ++it) {
        element = model.NewElement("joint");
        it->second.serializeXml(element);
        xmlPiper->InsertEndChild(element);
    }

    // anatomical joints
    for (AnatomicalJointCont::const_iterator it = m_anatomicalJoints.begin(); it!=m_anatomicalJoints.end(); ++it) {
        element = model.NewElement("anatomicalJoint");
        it->second.serializeXml(element);
        xmlPiper->InsertEndChild(element);
    }

	//contacts
	for (ContactCont::const_iterator it = m_contacts.begin(); it!=m_contacts.end(); ++it) {
        element = model.NewElement("contact");
        it->second.serializeXml(element);
        xmlPiper->InsertEndChild(element);
    }
	
	// landmarks
    for (LandmarkCont::const_iterator it = m_landmarks.begin(); it!=m_landmarks.end(); ++it) {
        element = model.NewElement("landmark");
        it->second.serializeXml(element);
        xmlPiper->InsertEndChild(element);
    }

    // controlpoints
    for (InteractionControlPointCont::const_iterator it = m_controlPoints.begin(); it!=m_controlPoints.end(); ++it) {
        element = model.NewElement("controlPoint");
        it->second.serializeXml(element);
        xmlPiper->InsertEndChild(element);
    }

	// hbmparameter
	for (HbmParameterCont::const_iterator it = m_hbmparameters.begin(); it != m_hbmparameters.end(); ++it) {
		element = model.NewElement("hbmParameter");
		it->second.serializeXml(element);
		xmlPiper->InsertEndChild(element);
	}
	
    // generic metadata
    for (GenericMetadataCont::const_iterator it = m_genmetadatas.begin(); it != m_genmetadatas.end(); ++it) {
        element = model.NewElement("genericmetadata");
        it->second.serializeXml(element);
        xmlPiper->InsertEndChild(element);
    }

	// write tinyxml document
    model.SaveFile(file.c_str());
    if (model.Error()) {
        std::cerr << "[FAILED] Save model file: " << file << std::endl;
        if(model.ErrorName())    std::cerr << model.ErrorName() << std::endl;
        if(model.GetErrorStr1()) std::cerr << model.GetErrorStr1() << std::endl;
        if(model.GetErrorStr2()) std::cerr << model.GetErrorStr2() << std::endl;
    }
}


HbmParameter const& Metadata::hbmParameter(const std::string& parametername) const {
	return m_hbmparameters.at(parametername);
}

HbmParameter& Metadata::hbmParameter(const std::string& parametername) {
	return m_hbmparameters.at(parametername);
}

bool Metadata::hasHbmParameter(const std::string& parametername) const {
	return (m_hbmparameters.find(parametername) != m_hbmparameters.end());
}

bool Metadata::addHbmparameter(HbmParameter const& parameter) {
	std::pair<HbmParameterCont::iterator, bool> ret = m_hbmparameters.insert(std::make_pair(parameter.name(), parameter));	
    return ret.second;
	}
	


void Metadata::addLandmark(std::string name, std::vector<Id> elt_adr){

	std::string file = "LandmarksTest.xml";
	int groupNodeId = 1234;

	//WRITING ==============================================

	// build tinyxml document
	tinyxml2::XMLDocument modelr;
	tinyxml2::XMLElement* elementr;

	modelr.InsertEndChild(modelr.NewDeclaration());
	tinyxml2::XMLElement* xmlPiper = modelr.NewElement("piper");
	std::ostringstream version;
	version << "0.1";
	xmlPiper->SetAttribute("version", version.str().c_str());
	modelr.InsertEndChild(xmlPiper);

	tinyxml2::XMLElement* landmarkR = modelr.NewElement("landmark");
	landmarkR->SetAttribute("type", "barycenter");
	xmlPiper->InsertEndChild(landmarkR);

	tinyxml2::XMLElement* nameXML = modelr.NewElement("name");
	nameXML->SetText(name.c_str());
	landmarkR->InsertEndChild(nameXML);

	if (elt_adr.size() > 0){
		tinyxml2::XMLElement* nodeXML = modelr.NewElement("node");
		std::stringstream values;
		int i = 0;
		for (auto it = elt_adr.begin(); it != elt_adr.end(); it++){
			values << elt_adr.at(i) << " ";
			i++;
		}
		nodeXML->SetText(values.str().c_str());
		landmarkR->InsertEndChild(nodeXML);
	}

	// write tinyxml document
	modelr.SaveFile(file.c_str());
	if (modelr.Error()) {
		std::cerr << "[FAILED] Save model file: " << file << std::endl;
		if (modelr.ErrorName())    std::cerr << modelr.ErrorName() << std::endl;
		if (modelr.GetErrorStr1()) std::cerr << modelr.GetErrorStr1() << std::endl;
		if (modelr.GetErrorStr2()) std::cerr << modelr.GetErrorStr2() << std::endl;
	}
	//WRITING ==============================================

	//READING ==============================================

	tinyxml2::XMLDocument model;
	model.LoadFile(file.c_str());
	if (model.Error()) {
		clear();
		std::stringstream str;
		str << "[FAILED] Load model file: " << file << std::endl;
		if (model.ErrorName())	    str << model.ErrorName() << std::endl;
		if (model.GetErrorStr1())	str << model.GetErrorStr1() << std::endl;
		if (model.GetErrorStr2())	str << model.GetErrorStr2() << std::endl;
		throw std::runtime_error(str.str().c_str());
	}
	tinyxml2::XMLElement* element;
	m_landmarks.clear();
	element = model.FirstChildElement("piper")->FirstChildElement("landmark");
	while (element != nullptr) {
		Landmark l(element);
		std::pair<LandmarkCont::iterator, bool> ret = m_landmarks.insert(std::make_pair(l.name(), l));
		if (!ret.second)
			std::cerr << "[WARNING] Duplicated landmark ignored: " << l.name() << std::endl;
		element = element->NextSiblingElement("landmark");
	}
}

}
}
