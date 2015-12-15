#include "HbmParameter.h"


#include "xmlTools.h"

namespace piper {
	namespace hbm {

        HbmParameter::HbmParameter() : m_scalefactor(1.0) {}

		HbmParameter::HbmParameter(std::string const& name)
            : m_name(name), m_scalefactor(1.0)
		{}

        HbmParameter::HbmParameter(tinyxml2::XMLElement* element) : m_scalefactor(1.0)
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

		void HbmParameter::serializeXml(tinyxml2::XMLElement* element) const
		{
			tinyxml2::XMLElement* xmlName = element->GetDocument()->NewElement("name");
			xmlName->SetText(name().c_str());
			element->InsertEndChild(xmlName);
			tinyxml2::XMLElement* xmlSource = element->GetDocument()->NewElement("source");
			xmlSource->SetText(source().c_str());
			element->InsertEndChild(xmlSource);
            tinyxml2::XMLElement* xmlScaleFactor = element->GetDocument()->NewElement("scalefactor");
            std::vector<double> tmp;
            tmp.push_back(m_scalefactor);
            serializeValue(xmlScaleFactor, tmp);
            element->InsertEndChild(xmlScaleFactor);
            tinyxml2::XMLElement* xmlIds = element->GetDocument()->NewElement("feparameter");
			if (!this->FEparameters.empty()) {
				serializeIds(xmlIds, this->FEparameters);
				element->InsertEndChild(xmlIds);
			}
		}
		void HbmParameter::parseXml(tinyxml2::XMLElement* element)
		{
			m_name = element->FirstChildElement("name")->GetText();
			m_source = element->FirstChildElement("source")->GetText();
            std::vector<double> tmp;
			parseIds(this->FEparameters, element->FirstChildElement("feparameter"));
            if (element->FirstChildElement("scalefactor")) {
                parseValue(tmp, element->FirstChildElement("scalefactor"));
                m_scalefactor = tmp[0];
            }
            else
                m_scalefactor = 1.0;
        }


	}
}