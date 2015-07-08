#include "Entity.h"

#include "xmlTools.h"
#include "FEModel.h"

namespace piper {
namespace hbm {

Entity::Entity()
{}

Entity::Entity(std::string const& name)
    : m_name(name)
{}

Entity::Entity(tinyxml2::XMLElement* element)
{
    parseXml(element);
}

std::string const& Entity::name() const
{
    return m_name;
}

std::vector<double> Entity::getOneVertex(const FEModel *fem) const
{
    Id idElem2D = *(fem->getGroupElements2D(*(groupElement2D.begin())).get().begin());
    Id idNode = *(fem->getElement2D(idElem2D).get().begin());
    Node const& node = fem->getNode(idNode);
    std::vector<double> vertex;
    vertex.push_back(node.getCoordX());
    vertex.push_back(node.getCoordY());
    vertex.push_back(node.getCoordZ());
    return vertex;
}

void Entity::parseXml(tinyxml2::XMLElement* element)
{
    m_name = element->FirstChildElement("name")->GetText();

    parseIds(this->groupNode, element->FirstChildElement("groupNode"));
    parseIds(this->groupElement1D, element->FirstChildElement("groupElement1D"));
    parseIds(this->groupElement2D, element->FirstChildElement("groupElement2D"));
    parseIds(this->groupElement3D, element->FirstChildElement("groupElement3D"));
    parseIds(this->groupGroup, element->FirstChildElement("groupGroup"));

}

void Entity::serializeXml(tinyxml2::XMLElement* element) const
{
    tinyxml2::XMLElement* xmlName = element->GetDocument()->NewElement("name");
    xmlName->SetText(name().c_str());
    element->InsertEndChild(xmlName);
    tinyxml2::XMLElement* xmlIds;
    if (!this->groupNode.empty()) {
        xmlIds = element->GetDocument()->NewElement("groupNode");
        serializeIds(xmlIds, this->groupNode);
        element->InsertEndChild(xmlIds);
    }
    if (!this->groupElement1D.empty()) {
        xmlIds = element->GetDocument()->NewElement("groupElement1D");
        serializeIds(xmlIds, this->groupElement1D);
        element->InsertEndChild(xmlIds);
    }
    if (!this->groupElement2D.empty()) {
        xmlIds = element->GetDocument()->NewElement("groupElement2D");
        serializeIds(xmlIds, this->groupElement2D);
        element->InsertEndChild(xmlIds);
    }
    if (!this->groupElement3D.empty()) {
        xmlIds = element->GetDocument()->NewElement("groupElement3D");
        serializeIds(xmlIds, this->groupElement3D);
        element->InsertEndChild(xmlIds);
    }
    if (!this->groupGroup.empty()) {
        xmlIds = element->GetDocument()->NewElement("groupGroup");
        serializeIds(xmlIds, this->groupGroup);
        element->InsertEndChild(xmlIds);
    }
}

void Entity::setName( const std::string& name) {
	m_name = name;
}


}
}

