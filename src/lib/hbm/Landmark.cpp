#include "Landmark.h"

namespace piper {
namespace hbm {

GenericControlPoint::GenericControlPoint() {}

void GenericControlPoint::parseXml(tinyxml2::XMLElement* element)
{
    doParseXml(element);
}

void GenericControlPoint::serializeXml(tinyxml2::XMLElement* element) const
{
    /*
    tinyxml2::XMLElement* xmlName = element->GetDocument()->NewElement("name");
    xmlName->SetText(name().c_str());
    element->InsertEndChild(xmlName);
    tinyxml2::XMLElement* xmlIds;
    xmlIds = element->GetDocument()->NewElement("groupElement1D");
    serializeIds(xmlIds, this->groupElement1D);
    element->InsertEndChild(xmlIds);
    xmlIds = element->GetDocument()->NewElement("groupElement2D");
    serializeIds(xmlIds, this->groupElement2D);
    element->InsertEndChild(xmlIds);
    xmlIds = element->GetDocument()->NewElement("groupElement3D");
    serializeIds(xmlIds, this->groupElement3D);
    element->InsertEndChild(xmlIds);
    */
    doSerializeXml(element);
}



Landmark::Landmark() {}

std::string const& Landmark::name() const
{
    return m_name;
}

void Landmark::doParseXml(tinyxml2::XMLElement* element)
{
    m_name = element->FirstChildElement("name")->GetText();
}

void Landmark::doSerializeXml(tinyxml2::XMLElement* element) const
{
    tinyxml2::XMLElement* xmlName = element->GetDocument()->NewElement("name");
    xmlName->SetText(name().c_str());
    element->InsertEndChild(xmlName);/*
    tinyxml2::XMLElement* xmlIds;
    xmlIds = element->GetDocument()->NewElement("groupElement1D");
    serializeIds(xmlIds, this->groupElement1D);
    element->InsertEndChild(xmlIds);
    xmlIds = element->GetDocument()->NewElement("groupElement2D");
    serializeIds(xmlIds, this->groupElement2D);
    element->InsertEndChild(xmlIds);
    xmlIds = element->GetDocument()->NewElement("groupElement3D");
    serializeIds(xmlIds, this->groupElement3D);
    element->InsertEndChild(xmlIds);
    */
}


InteractionControlPoint::InteractionControlPoint() {}

void InteractionControlPoint::doParseXml(tinyxml2::XMLElement* element)
{
  //  m_name = element->FirstChildElement("name")->GetText();
}

void InteractionControlPoint::doSerializeXml(tinyxml2::XMLElement* element) const
{/*
    tinyxml2::XMLElement* xmlName = element->GetDocument()->NewElement("name");
    xmlName->SetText(name().c_str());
    element->InsertEndChild(xmlName);
    tinyxml2::XMLElement* xmlIds;
    xmlIds = element->GetDocument()->NewElement("groupElement1D");
    serializeIds(xmlIds, this->groupElement1D);
    element->InsertEndChild(xmlIds);
    xmlIds = element->GetDocument()->NewElement("groupElement2D");
    serializeIds(xmlIds, this->groupElement2D);
    element->InsertEndChild(xmlIds);
    xmlIds = element->GetDocument()->NewElement("groupElement3D");
    serializeIds(xmlIds, this->groupElement3D);
    element->InsertEndChild(xmlIds);
    */
}

}
}

