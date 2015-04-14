#include "FEModelParameter.h"

#include <sstream>

using namespace std;
namespace piper { 
	namespace hbm {
		void FEModelParameter::setValue( const std::string& valuename, const std::vector<double>& value) {
			m_def[valuename] = value;
		}

		vector<double> FEModelParameter::get( const string& valuename) const {
			return m_def.at(valuename);
		}

		void FEModelParameter::deleteParam( const std::string& valuename) {
			m_def.erase( valuename);
		}

		set<string> FEModelParameter::getListParameterNames() const {
			std::set<std::string> names;
			for (map_parameter::const_iterator it=m_def.begin(); it!=m_def.end(); ++it)
				names.insert( it->first);
			return names;
		}

		void FEModelParameter::serializeXml(tinyxml2::XMLElement* element) const {
			tinyxml2::XMLElement* xmlParamId;
			xmlParamId = element->GetDocument()->NewElement("Id");
			xmlParamId->SetText( m_id);
			element->InsertEndChild(xmlParamId);
			for (map_parameter::const_iterator it=m_def.begin(); it!=m_def.end(); ++it) {
				tinyxml2::XMLElement* xmlParam = element->GetDocument()->NewElement("Parameter");
				element->InsertEndChild(xmlParam);
				tinyxml2::XMLElement* elementparam = element->GetDocument()->NextSiblingElement("Parameter");
				tinyxml2::XMLElement* xmlParamName = xmlParam->GetDocument()->NewElement("name");
				xmlParamName->SetText( it->first.c_str());
				xmlParam->InsertEndChild(xmlParamName);
				tinyxml2::XMLElement* xmlParamValue = xmlParam->GetDocument()->NewElement("values");
				serializeValue( xmlParamValue, it->second);
				xmlParam->InsertEndChild(xmlParamValue);
			}
		}

		void FEModelParameter::parseXml(tinyxml2::XMLElement* element) {
			std::stringstream ids(element->FirstChildElement("Id")->GetText());
			ids >> m_id;
			tinyxml2::XMLElement* elementparam=element->FirstChildElement("Parameter");
			while(elementparam!=nullptr) {
				string name;
				stringstream names(elementparam->FirstChildElement("name")->GetText());
				vector<double> values;
				parseValue(values, elementparam->FirstChildElement("values"));
				if (names >> name)
					m_def[name] = values;
				elementparam=elementparam->NextSiblingElement("Parameter");
			}
		}

	}
}