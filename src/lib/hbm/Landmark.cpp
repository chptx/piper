#include "Landmark.h"
#include "xmlTools.h"
#include <sstream>

namespace piper {
namespace hbm {

GenericControlPoint::GenericControlPoint() {}

void GenericControlPoint::parseXml(tinyxml2::XMLElement* element)
{
    doParseXml(element);

    if(element && element->Attribute("id")){
        controlPointId.clear();
        controlPointId.insert(atoi(element->Attribute("id")));
    }

    parsePoint3d(this->point3dCont, element->FirstChildElement("point3d"));
    parseIds(this->nodeIdCont, element->FirstChildElement("nodeId"));

    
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
    element->InsertEndChild(xmlIds);*/
    
    doSerializeXml(element);

    if(controlPointId.size()){
        std::stringstream stringStream;
        stringStream << *(controlPointId.begin()); 
        element->SetAttribute("id",stringStream.str().c_str());
    }

    if(this->point3dCont.size()){
        tinyxml2::XMLElement* xmlPoint3d;
        xmlPoint3d = element->GetDocument()->NewElement("point3d");
        serializePoint3d(xmlPoint3d, this->point3dCont);
        element->InsertEndChild(xmlPoint3d);
    }

    if(this->nodeIdCont.size()){
        tinyxml2::XMLElement* xmlNodeIds;
        xmlNodeIds = element->GetDocument()->NewElement("nodeId");
        serializeIds(xmlNodeIds, this->nodeIdCont);
        element->InsertEndChild(xmlNodeIds);
    }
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

