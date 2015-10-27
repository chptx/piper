#include "target.h"

#include <iostream>
#include <exception>

#include "version.h"

namespace piper {
namespace hbm {

/*
 * AbstractTarget
 */

void AbstractTarget::parseXml(tinyxml2::XMLElement* element)
{
    m_name = element->FirstChildElement("name")->GetText();
}

void AbstractTarget::serializeXml(tinyxml2::XMLElement* element) const
{
    tinyxml2::XMLElement* xmlName = element->GetDocument()->NewElement("name");
    xmlName->SetText(name().c_str());
    element->InsertEndChild(xmlName);
}

/*
 * AnthropometricLengthTarget
 */

void AnthropometricLengthTarget::setValue(double value)
{
    if (value < 0)
        throw std::runtime_error("AnthropometricLengthTarget::setValue: negative value");
    m_value=value;
}

void AnthropometricLengthTarget::parseXml(tinyxml2::XMLElement* element)
{
    AbstractTarget::parseXml(element);


    landmarkA = element->FirstChildElement("landmarkA")->GetText();
    landmarkB = element->FirstChildElement("landmarkB")->GetText();

    double value;
    std::stringstream ss(element->FirstChildElement("value")->GetText());
    ss >> value;
    setValue(value);
}

void AnthropometricLengthTarget::serializeXml(tinyxml2::XMLElement* element) const
{
    AbstractTarget::serializeXml(element);

    tinyxml2::XMLElement* xmlLandmarkA = element->GetDocument()->NewElement("landmarkA");
    xmlLandmarkA->SetText(landmarkA.c_str());
    element->InsertEndChild(xmlLandmarkA);

    tinyxml2::XMLElement* xmlLandmarkB = element->GetDocument()->NewElement("landmarkB");
    xmlLandmarkB->SetText(landmarkB.c_str());
    element->InsertEndChild(xmlLandmarkB);

    tinyxml2::XMLElement* xmlValue = element->GetDocument()->NewElement("value");
    std::stringstream ss;
    ss << value();
    xmlValue->SetText(ss.str().c_str());
    element->InsertEndChild(xmlValue);
}

/*
 * Landmark
 */

void LandmarkTarget::parseXml(tinyxml2::XMLElement* element)
{
    AbstractTarget::parseXml(element);


    landmark = element->FirstChildElement("landmark")->GetText();

    std::stringstream ss(element->FirstChildElement("value")->GetText());
    ss >> m_value[0] >> m_value[1] >> m_value[2];
}

void LandmarkTarget::serializeXml(tinyxml2::XMLElement* element) const
{
    AbstractTarget::serializeXml(element);

    tinyxml2::XMLElement* xmlLandmark = element->GetDocument()->NewElement("landmark");
    xmlLandmark->SetText(landmark.c_str());
    element->InsertEndChild(xmlLandmark);

    tinyxml2::XMLElement* xmlValue = element->GetDocument()->NewElement("value");
    std::stringstream ss;
    ss << m_value[0] << " " << m_value[1] << " " << m_value[2];
    xmlValue->SetText(ss.str().c_str());
    element->InsertEndChild(xmlValue);
}

void ScalingParameterTarget::parseXml(tinyxml2::XMLElement* element)
{
	AbstractTarget::parseXml(element);


	hbmparameter = element->FirstChildElement("hbmparameter")->GetText();

	std::stringstream ss(element->FirstChildElement("value")->GetText());
	ss >> m_value;
}

void ScalingParameterTarget::serializeXml(tinyxml2::XMLElement* element) const
{
	AbstractTarget::serializeXml(element);

	tinyxml2::XMLElement* xmlScalingParameter = element->GetDocument()->NewElement("hbmparameter");
	xmlScalingParameter->SetText(hbmparameter.c_str());
	element->InsertEndChild(xmlScalingParameter);

	tinyxml2::XMLElement* xmlValue = element->GetDocument()->NewElement("value");
	std::stringstream ss;
	ss << m_value;
	xmlValue->SetText(ss.str().c_str());
	element->InsertEndChild(xmlValue);
}
/*
 * TargetList
 */

bool TargetList::empty() const
{
    return  anthropometricLength.empty() &&
            landmark.empty();
}

void TargetList::clear()
{
    anthropometricLength.clear();
    landmark.clear();
}

AbstractTarget& TargetList::addTarget(std::string type)
{
    if (0==type.compare(AnthropometricLengthTarget::type())) {
        anthropometricLength.push_back(AnthropometricLengthTarget());
        return anthropometricLength.back();
    }
    else if (0==type.compare(LandmarkTarget::type())) {
        landmark.push_back(LandmarkTarget());
        return landmark.back();
    }
	else if (0 == type.compare(ScalingParameterTarget::type())) {
		scalingparameter.push_back(ScalingParameterTarget());
		return scalingparameter.back();
	}
	else
        throw std::runtime_error("TargetList::addTarget: unknown target type: "+type);
}

void TargetList::read(std::string const& filename)
{
    clear();
    tinyxml2::XMLDocument xmlTargetList;
    xmlTargetList.LoadFile(filename.c_str());
    if (xmlTargetList.Error()) {
        clear();
        std::stringstream str;
        str << "Error while loading target file: " << filename << std::endl;
        if(xmlTargetList.ErrorName())	    str << xmlTargetList.ErrorName() << std::endl;
        if(xmlTargetList.GetErrorStr1())	str << xmlTargetList.GetErrorStr1() << std::endl;
        if(xmlTargetList.GetErrorStr2())	str << xmlTargetList.GetErrorStr2() << std::endl;
        throw std::runtime_error(str.str().c_str());
    }

    tinyxml2::XMLElement* xmlTarget = xmlTargetList.FirstChildElement("targetList")->FirstChildElement("target");
    while(xmlTarget!=nullptr) {
        std::string type = xmlTarget->Attribute("type");
        AbstractTarget& target = addTarget(type);
        target.parseXml(xmlTarget);
        xmlTarget = xmlTarget->NextSiblingElement("target");
    }
}

void TargetList::write(std::string const& filename) const
{
    // build tinyxml document
    tinyxml2::XMLDocument xmlDocument;

    xmlDocument.InsertEndChild(xmlDocument.NewDeclaration());
//    model.InsertEndChild(model.NewUnknown("DOCTYPE piper SYSTEM \"target.dtd\""));

    tinyxml2::XMLElement* xmlTargetList = xmlDocument.NewElement("targetList");
    std::ostringstream version;
    version << PIPER_VERSION_MAJOR << "." << PIPER_VERSION_MINOR;
    xmlTargetList->SetAttribute("version", version.str().c_str());
    xmlDocument.InsertEndChild(xmlTargetList);

    tinyxml2::XMLElement* xmlTarget;

    // anthropometricLength
    for (AnthropometricLengthTarget const& target : anthropometricLength)
        targetSerializeXml(target, xmlTargetList);
    // landmark
    for (LandmarkTarget const& target : landmark)
        targetSerializeXml(target, xmlTargetList);

    // write tinyxml document
    xmlDocument.SaveFile(filename.c_str());
    if (xmlDocument.Error()) {
        std::stringstream ss;
        ss << "Error while saving target file: " << filename << std::endl;
        if(xmlDocument.ErrorName())    ss << xmlDocument.ErrorName() << std::endl;
        if(xmlDocument.GetErrorStr1()) ss << xmlDocument.GetErrorStr1() << std::endl;
        if(xmlDocument.GetErrorStr2()) ss << xmlDocument.GetErrorStr2() << std::endl;
        throw std::runtime_error(ss.str());
    }

}

} // namespace hbm
} // namespace piper
