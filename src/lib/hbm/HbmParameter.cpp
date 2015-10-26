#include "HbmParameter.h"


#include "xmlTools.h"

namespace piper {
	namespace hbm {

		HbmParameter::HbmParameter(): m_scalefactor(1.0) {}

		HbmParameter::HbmParameter(std::string const& name)
			: m_name(name), m_scalefactor(1.0)
		{}

		HbmParameter::HbmParameter(tinyxml2::XMLElement* element)
		{
			parseXml(element);
		}

		void HbmParameter::setName(const std::string& name)
		{
			m_name = name;
		}

		std::string const& HbmParameter::name() const
		{
			return m_name;
		}

		void HbmParameter::setSource(const std::string& source)
		{
			m_source = source;
		}

		std::string const& HbmParameter::source() const
		{
			return m_source;
		}

		void HbmParameter::setScaleFactor(const double& scale) {
			m_scalefactor = scale;
		}

		double const& HbmParameter::scaleFactor() const {
			return m_scalefactor;
		}

		void HbmParameter::serializeXml(tinyxml2::XMLElement* element) const
		{
			tinyxml2::XMLElement* xmlName = element->GetDocument()->NewElement("name");
			xmlName->SetText(name().c_str());
			element->InsertEndChild(xmlName);
			tinyxml2::XMLElement* xmlSource = element->GetDocument()->NewElement("source");
			xmlSource->SetText(source().c_str());
			element->InsertEndChild(xmlSource);
			tinyxml2::XMLElement* xmlIds;
			tinyxml2::XMLElement* xmlfactor = element->GetDocument()->NewElement("scalefactor");
			std::vector<double> value;
			value.push_back(m_scalefactor);
			serializeValue(xmlfactor, value);
			element->InsertEndChild(xmlfactor);
			xmlIds = element->GetDocument()->NewElement("feparameter");
			if (!this->FEparameters.empty()) {
				serializeIds(xmlIds, this->FEparameters);
				element->InsertEndChild(xmlIds);
			}

		}
		void HbmParameter::parseXml(tinyxml2::XMLElement* element)
		{
			m_name = element->FirstChildElement("name")->GetText();
			m_source = element->FirstChildElement("source")->GetText();
			parseIds(this->FEparameters, element->FirstChildElement("feparameter"));
			std::vector<double> value;
			parseValue(value, element->FirstChildElement("scalefactor"));
			m_scalefactor = value[0];
		}


	}
}