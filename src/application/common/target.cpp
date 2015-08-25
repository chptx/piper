#include "target.h"

#include <iostream>
#include <exception>

namespace piper {

/*
 * AbstractTarget
 */

AbstractTarget::AbstractTarget(std::string const& name) :
    m_name(name)
{}

/*
 * FrameOrientationTarget
 */

void FrameOrientationTarget::parseXml(tinyxml2::XMLElement* element)
{
    std::stringstream ss(element->FirstChildElement("value")->GetText());
    ss >> m_value.x() >> m_value.y() >> m_value.z() >> m_value.w();

    ss.clear();
    ss.str(element->FirstChildElement("frameA")->GetText());
    ss >> frameA;

    ss.clear();
    ss.str(element->FirstChildElement("frameB")->GetText());
    ss >> frameB;
}

/*
 * TargetList
 */

bool TargetList::empty() const
{
    return frameOrientation.empty();
}

void TargetList::clear()
{
    frameOrientation.clear();
}

FrameOrientationTarget& TargetList::addFrameOrientation(const std::string &name)
{
    std::pair<std::map<std::string, FrameOrientationTarget>::iterator, bool> ret = frameOrientation.insert(std::make_pair(name, FrameOrientationTarget(name)));
    if (!ret.second)
        throw std::runtime_error("Cannot insert target: "+name);
    return ret.first->second;
}

AbstractTarget& TargetList::addTarget(std::string const& type, const std::string &name)
{
    if (0 == type.compare("FrameOrientation"))
        return addFrameOrientation(name);
    else
        throw std::runtime_error("Unknown target type: "+type);
}

void TargetList::read(std::string const& filename)
{
    clear();
    tinyxml2::XMLDocument xmlTargetList;
    xmlTargetList.LoadFile(filename.c_str());
    if (xmlTargetList.Error()) {
        clear();
        std::stringstream str;
        str << "Cannot load target file: " << filename << std::endl;
        if(xmlTargetList.ErrorName())	    str << xmlTargetList.ErrorName() << std::endl;
        if(xmlTargetList.GetErrorStr1())	str << xmlTargetList.GetErrorStr1() << std::endl;
        if(xmlTargetList.GetErrorStr2())	str << xmlTargetList.GetErrorStr2() << std::endl;
        throw std::runtime_error(str.str().c_str());
    }

    tinyxml2::XMLElement* xmlTarget = xmlTargetList.FirstChildElement("targetList")->FirstChildElement("target");
    while(xmlTarget!=nullptr) {

        std::string type = xmlTarget->Attribute("type");
        std::string name = xmlTarget->FirstChildElement("name")->GetText();
        AbstractTarget& target = addTarget(type, name);
        target.parseXml(xmlTarget);

        xmlTarget = xmlTarget->NextSiblingElement("target");
    }
}

} // namespace piper
